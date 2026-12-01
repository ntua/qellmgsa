"""One test per C++ construct the dependency model must handle."""

from saai.extract import extract_source


def ns_edges(graph):
    return {(e["src"], e["dst"]) for e in graph["namespace_edges"]}


def class_edges(graph):
    return {(e["src"], e["dst"]): set(e["kinds"]) for e in graph["class_edges"]}


def test_field_by_value():
    g = extract_source("""
        namespace Model { class Group {}; }
        namespace Controller { class C { Model::Group g; }; }
    """)
    assert g["parse"]["errors"] == 0
    assert ("Controller", "Model") in ns_edges(g)
    assert "field" in class_edges(g)[("Controller::C", "Model::Group")]


def test_pointer_reference_smart_pointer_and_nested_containers():
    g = extract_source("""
        #include <map>
        #include <memory>
        #include <string>
        #include <vector>
        namespace Model { class A {}; class B {}; class C {}; class D {}; }
        namespace View { class V {
            Model::A* a;
            void set(const Model::B& b);
            std::unique_ptr<Model::C> c;
            std::map<std::string, std::vector<std::shared_ptr<Model::D>>> d();
        }; }
    """)
    assert g["parse"]["errors"] == 0, g["parse"]["messages"]
    edges = class_edges(g)
    assert "field" in edges[("View::V", "Model::A")]
    assert "signature" in edges[("View::V", "Model::B")]
    assert "field" in edges[("View::V", "Model::C")]
    assert "signature" in edges[("View::V", "Model::D")]


def test_inheritance_and_abstractness():
    g = extract_source("""
        namespace Business { class IRepo { public: virtual ~IRepo() = default; virtual void save() = 0; }; }
        namespace Data { class SqlRepo : public Business::IRepo { public: void save() override; }; }
    """)
    assert ("Data", "Business") in ns_edges(g)
    assert "inherit" in class_edges(g)[("Data::SqlRepo", "Business::IRepo")]
    abstract = {c["name"]: c["abstract"] for c in g["classes"]}
    assert abstract == {"Business::IRepo": True, "Data::SqlRepo": False}


def test_forward_declaration_resolves_to_definition():
    g = extract_source("""
        namespace Server { class Api; }
        namespace Client { class Ui { Server::Api* api; }; }
        namespace Server { class Api { public: void call(); }; }
    """)
    assert g["parse"]["errors"] == 0
    assert "field" in class_edges(g)[("Client::Ui", "Server::Api")]


def test_nested_class():
    g = extract_source("""
        namespace Model { class Outer { class Inner {}; Inner i; }; }
    """)
    assert {c["name"] for c in g["classes"]} == {"Model::Outer", "Model::Outer::Inner"}
    assert "nested" in class_edges(g)[("Model::Outer", "Model::Outer::Inner")]
    assert ns_edges(g) == set()


def test_enum_gives_namespace_edge_but_no_class_edge():
    g = extract_source("""
        namespace Model { enum class Status { Ok, Failed }; class M {}; }
        namespace View { class V { void show(Model::Status s); }; }
    """)
    assert ("View", "Model") in ns_edges(g)
    assert class_edges(g) == {}


def test_standard_library_only_gives_no_edges():
    g = extract_source("""
        #include <string>
        #include <vector>
        namespace Model { class M { std::vector<std::string> names; }; }
    """)
    assert g["parse"]["errors"] == 0
    assert ns_edges(g) == set() and class_edges(g) == {}


def test_reference_inside_method_body():
    g = extract_source("""
        namespace Model { class Repo { public: int count() const { return 0; } }; }
        namespace Controller { class C { public: int n(Model::Repo& r) { return r.count(); } }; }
    """)
    kinds = class_edges(g)[("Controller::C", "Model::Repo")]
    assert {"signature", "body"} <= kinds


def test_use_before_declaration_is_a_structural_error():
    g = extract_source("""
        namespace View { class V { Controller::C* c; }; }
        namespace Controller { class C {}; }
    """)
    assert g["parse"]["structural_errors"] >= 1
    assert g["parse"]["cross_namespace_errors"] >= 1


def test_class_used_before_declaration_in_its_own_namespace_is_same_namespace_error():
    g = extract_source("""
        namespace Model { class A { B* b; }; class B {}; }
        namespace View { class V { Model::A* a; }; }
    """)
    assert g["parse"]["same_namespace_errors"] >= 1
    assert g["parse"]["cross_namespace_errors"] == 0
    assert ("View", "Model") in ns_edges(g)


def test_unqualified_type_of_another_namespace_used_early_is_cross_namespace_error():
    g = extract_source("""
        namespace View { class V { Group* g; }; }
        namespace Model { class Group {}; }
    """)
    assert g["parse"]["cross_namespace_errors"] >= 1


def test_error_naming_only_the_enclosing_namespace_is_not_cross_namespace():
    g = extract_source("""
        namespace Model { class A { Model::Missing* m; }; }
    """)
    assert g["parse"]["cross_namespace_errors"] == 0


def test_missing_third_party_include_is_not_structural():
    g = extract_source("""
        #include "mysql_driver.h"
        namespace Server { class Db { sql::Driver* driver; }; }
        namespace Client { class Ui { Server::Db* db; }; }
    """)
    assert g["parse"]["errors"] >= 1
    assert g["parse"]["structural_errors"] == 0
    assert g["parse"]["missing_includes"] == ["mysql_driver.h"]
    assert ("Client", "Server") in ns_edges(g)


def test_several_missing_includes_do_not_hide_template_argument_dependencies():
    g = extract_source("""
        #include <mysql_driver.h>
        #include <mysql_connection.h>
        #include <cppconn/statement.h>
        namespace Model { class Coordinate {}; }
        namespace View { class V { void show(const std::vector<Model::Coordinate>& items); }; }
        namespace Controller { class C { std::vector<Model::Coordinate> search(); }; }
    """)
    assert g["parse"]["missing_includes"] == ["cppconn/statement.h", "mysql_connection.h", "mysql_driver.h"]
    assert ns_edges(g) == {("Controller", "Model"), ("View", "Model")}


def test_forgotten_standard_include_does_not_hide_dependencies():
    g = extract_source("""
        namespace Model { class G {}; }
        namespace View { class V { std::vector<std::shared_ptr<Model::G>> items; std::string name; }; }
    """)
    assert g["parse"]["errors"] == 0, g["parse"]["messages"]
    assert "field" in class_edges(g)[("View::V", "Model::G")]


def test_misplaced_forward_declaration_namespace_is_read_as_the_top_level_one():
    g = extract_source("""
        namespace Model { class M {}; }
        namespace View { class V {}; }
        namespace Controller {
            namespace Model { class M; }
            namespace View { class V; }
            class C { Model::M* m; View::V* v; };
        }
    """)
    assert ns_edges(g) == {("Controller", "Model"), ("Controller", "View")}
    assert g["namespace_aliases"] == {"Controller::Model": "Model", "Controller::View": "View"}
    assert "Controller::Model" not in g["namespaces"]


def test_nested_namespace_with_a_definition_is_not_an_alias():
    g = extract_source("""
        namespace Model { class M {}; }
        namespace Controller {
            namespace Model { class Local {}; }
            class C { Model::Local* l; };
        }
    """)
    assert g["namespace_aliases"] == {}
    assert ("Controller", "Model") not in ns_edges(g)          # the local Model is part of Controller
    assert g["nested_namespaces"] == ["Controller::Model"]


def test_nested_forward_namespace_without_a_top_level_match_is_not_an_alias():
    g = extract_source("""
        namespace Controller {
            namespace Storage { class Repo; }
            class C { Storage::Repo* r; };
        }
        namespace Model { class M {}; }
    """)
    assert g["namespace_aliases"] == {}
    assert ns_edges(g) == set()                                  # Controller::Storage counts as Controller


def test_nested_namespaces_count_as_their_top_level_namespace():
    g = extract_source("""
        namespace Auth { class User {}; }
        namespace ServiceLayer {
            namespace Login { void signIn(const Auth::User& u); }
            namespace Inner { class Session { Auth::User* user; }; }
        }
    """)
    assert ns_edges(g) == {("ServiceLayer", "Auth")}
    assert "ServiceLayer::Login" not in g["namespaces"]
    assert {c["name"]: c["namespace"] for c in g["classes"]}["ServiceLayer::Inner::Session"] == "ServiceLayer"
    assert g["nested_namespaces"] == ["ServiceLayer::Inner", "ServiceLayer::Login"]


def test_unqualified_type_of_exactly_one_other_namespace_is_recovered():
    g = extract_source("""
        namespace storage { struct ChartMetadata {}; }
        namespace history { class Store { void add(const ChartMetadata& m); }; }
    """)
    assert g["parse"]["cross_namespace_errors"] >= 1
    assert g["parse"]["unrecovered_cross_namespace_errors"] == 0
    assert g["parse"]["recovered_edges"] == ["history→storage"]
    assert "recovered" in {e["dst"]: e for e in g["namespace_edges"]}["storage"]["kinds"]


def test_namespace_used_before_its_declaration_is_recovered():
    g = extract_source("""
        namespace View { class V { Controller::C* c; }; }
        namespace Controller { class C {}; }
    """)
    assert g["parse"]["recovered_edges"] == ["View→Controller"]
    assert ("View", "Controller") in ns_edges(g)


def test_errors_beyond_the_default_error_limit_are_still_recovered():
    unrelated = "\n".join(f"class Broken{i} {{ Unknown{i}* x; }};" for i in range(25))
    g = extract_source(f"""
        namespace View {{
            {unrelated}
            class V {{ Model::M* m; }};
        }}
        namespace Model {{ class M {{}}; }}
    """)
    assert g["parse"]["errors"] >= 26
    assert g["parse"]["recovered_edges"] == ["View→Model"]


def test_ambiguous_unresolved_name_is_not_recovered():
    g = extract_source("""
        namespace A { struct Item {}; }
        namespace B { struct Item {}; }
        namespace C { class X { Item* item; }; }
    """)
    assert g["parse"]["recovered_edges"] == []
    assert g["parse"]["unrecovered_cross_namespace_errors"] >= 1


def test_class_outside_any_namespace():
    g = extract_source("""
        class Loose {};
        namespace Model { class M { Loose* l; }; }
    """)
    namespaces = {c["name"]: c["namespace"] for c in g["classes"]}
    assert namespaces["Loose"] == "<global>"
    assert ("Model", "<global>") in ns_edges(g)
