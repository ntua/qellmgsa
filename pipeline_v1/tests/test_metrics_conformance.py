from saai.conformance import check
from saai.metrics import namespace_metrics


def graph(classes, ns_edges=(), class_edges=()):
    return {
        "classes": [{"name": n, "namespace": ns, "abstract": ab} for n, ns, ab in classes],
        "namespaces": sorted({ns for _, ns, _ in classes}),
        "namespace_edges": [{"src": s, "dst": d, "kinds": ["signature"]} for s, d in ns_edges],
        "class_edges": [{"src": s, "dst": d, "kinds": list(k)} for s, d, k in class_edges],
    }


def test_three_tier_chain_metrics():
    g = graph(
        [("P::a", "Presentation", False), ("B::b", "Business", False), ("D::c", "Data", True)],
        ns_edges=[("Presentation", "Business"), ("Business", "Data")],
    )
    m = namespace_metrics(g)
    assert (m["Presentation"]["I"], m["Business"]["I"], m["Data"]["I"]) == (1.0, 0.5, 0.0)
    assert m["Data"]["A"] == 1.0 and m["Data"]["D"] == 0.0
    assert m["Presentation"]["H"] is None  # a single class: cohesion undefined


def test_isolated_namespace_has_undefined_instability_and_distance():
    m = namespace_metrics(graph([("X::a", "X", False)]))
    assert m["X"]["I"] is None and m["X"]["D"] is None and m["X"]["A"] == 0.0


def test_cohesion_counts_unordered_pairs():
    g = graph(
        [("N::a", "N", False), ("N::b", "N", False), ("N::c", "N", False)],
        class_edges=[("N::a", "N::b", ["field"]), ("N::b", "N::a", ["field"]), ("N::a", "N::c", ["signature"])],
    )
    assert abs(namespace_metrics(g)["N"]["H"] - 2 / 3) < 1e-9


MVC_CLASSES = [("M::m", "Model", False), ("V::v", "View", False), ("C::c", "Controller", False)]
ACTIVE_CONTROLLER = [("Controller", "Model"), ("Controller", "View"), ("View", "Model")]


def test_mvc_active_controller_conforms():
    g = graph(MVC_CLASSES, ns_edges=ACTIVE_CONTROLLER)
    verdict = check(g, "mvc")
    assert verdict["conformant"] is True
    assert verdict["violations"] == [] and verdict["missing"] == []


def test_mvc_without_controller_to_view_is_missing_a_required_edge():
    g = graph(MVC_CLASSES, ns_edges=[("Controller", "Model"), ("View", "Model"), ("View", "Controller")])
    verdict = check(g, "mvc")
    assert verdict["conformant"] is False
    assert verdict["missing"] == ["Controller→View"]


def test_mvc_edge_out_of_model_is_a_violation():
    g = graph(MVC_CLASSES, ns_edges=ACTIVE_CONTROLLER + [("Model", "View")])
    assert "Model→View" in check(g, "mvc")["violations"]


def test_three_tier_skip_layer_and_missing_edge():
    classes = [("P::a", "Presentation", False), ("B::b", "Business", False), ("D::c", "Data", False)]
    skip = check(graph(classes, ns_edges=[("Presentation", "Business"), ("Business", "Data"), ("Presentation", "Data")]), "3tier")
    assert skip["violations"] == ["Presentation→Data"] and not skip["conformant"]
    missing = check(graph(classes, ns_edges=[("Business", "Data")]), "3tier")
    assert missing["missing"] == ["Presentation→Business"] and not missing["conformant"]


def test_client_server_reverse_dependency():
    r = check(graph([("C::a", "Client", False), ("S::b", "Server", False)], ns_edges=[("Server", "Client")]), "client-server")
    assert r["violations"] == ["Server→Client"] and r["missing"] == ["Client→Server"]


def test_extra_namespace_breaks_conformance_unless_allowed():
    classes = [("C::a", "Client", False), ("S::b", "Server", False), ("U::u", "Utils", False)]
    g = graph(classes, ns_edges=[("Client", "Server")])
    assert check(g, "client-server")["conformant"] is False
    assert check(g, "client-server", allow_extra_namespaces=True)["conformant"] is True


def test_microservices_checks():
    two = [("A::x", "A", False), ("B::y", "B", False)]
    clean = graph(two, ns_edges=[("A", "B")], class_edges=[("A::x", "B::y", ["signature"])])
    assert check(clean, "microservices")["conformant"] is True

    cyclic = graph(two, ns_edges=[("A", "B"), ("B", "A")])
    assert check(cyclic, "microservices")["cycles"] == [["A", "B"]]

    holds_concrete = graph(two, ns_edges=[("A", "B")], class_edges=[("A::x", "B::y", ["field"])])
    assert check(holds_concrete, "microservices")["internal_access"] == ["A::x→B::y"]

    holds_interface = graph([("A::x", "A", False), ("B::y", "B", True)], ns_edges=[("A", "B")],
                            class_edges=[("A::x", "B::y", ["field"])])
    assert check(holds_interface, "microservices")["conformant"] is True

    single = graph([("A::x", "A", False)])
    assert check(single, "microservices")["degenerate"] is True
