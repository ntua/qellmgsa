from saai.validation import parse_edges, score


def test_parse_edges_accepts_both_arrows_and_separators():
    assert parse_edges("View→Model; Controller->View, ") == {("View", "Model"), ("Controller", "View")}


def test_score_precision_recall_and_verdict_agreement():
    mvc_classes = [{"name": n, "namespace": n.split("::")[0], "abstract": False}
                   for n in ("Model::m", "View::v", "Controller::c")]
    graph = {
        "classes": mvc_classes,
        "namespace_edges": [{"src": "Controller", "dst": "Model", "kinds": ["field"]},
                            {"src": "Controller", "dst": "View", "kinds": ["field"]}],
        "class_edges": [],
    }
    results = {"1": {"row": {"id": "1"}, "graph": graph}}
    sheet = [{"id": "1", "architecture": "mvc", "annotator": "A",
              "annotated_namespace_edges": "Controller→Model; Controller→View; View→Model"}]

    report = score(sheet, results)
    assert report["runs_scored"] == 1
    assert report["precision"] == 1.0
    assert abs(report["recall"] - 2 / 3) < 1e-9
    assert report["exact_match_rate"] == 0.0
    assert report["verdict_agreement_rate"] == 1.0   # View→Model is permitted in classical MVC
    assert report["per_run"][0]["missed"] == ["View→Model"]


def test_unannotated_rows_are_skipped():
    assert score([{"id": "1", "architecture": "mvc", "annotated_namespace_edges": "", "annotator": ""}], {})["runs_scored"] == 0


def test_sheet_without_annotator_column_scores_empty_rows_as_no_dependency():
    classes = [{"name": n, "namespace": n.split("::")[0], "abstract": False} for n in ("Model::m", "View::v")]
    results = {"1": {"row": {"id": "1"}, "graph": {"classes": classes, "namespace_edges": [], "class_edges": []}}}
    report = score([{"id": "1", "architecture": "mvc", "annotated_namespace_edges": ""}], results)
    assert report["runs_scored"] == 1
    assert report["exact_match_rate"] == 1.0


def test_candidate_lines_flags_cross_namespace_mentions_only():
    from saai.validation import candidate_lines

    code = """#include <vector>
namespace Model {
    class Group {};
    class Item { Group g; };            // same namespace: not a candidate
}
namespace View {
    // Model::Group in a comment is ignored
    class Screen {
        void show(const std::vector<Model::Group>& g);
        const char* title = "Model::Group";
    };
}
namespace Controller {
    using namespace Model;
    class Main { Item* item; std::vector<int> ids; };
}
"""
    found = candidate_lines(code)
    assert found["namespaces"] == ["Controller", "Model", "View"]
    by_line = {c["line"]: c for c in found["candidates"]}
    assert set(by_line) == {9, 14, 15}
    assert by_line[9]["block"] == "View" and by_line[9]["mentions"] == ["Model"] and by_line[9]["how"] == ["qualified"]
    assert by_line[14]["how"] == ["using namespace"]
    assert by_line[15]["how"] == ["unqualified name"] and by_line[15]["mentions"] == ["Model"]
