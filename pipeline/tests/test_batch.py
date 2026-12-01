import csv

from saai.batch import run_batch

MVC_ACTIVE_CONTROLLER = """
#include <memory>
#include <vector>
namespace Model { class Group {}; }
namespace View { class Screen { public: void show(const std::vector<Model::Group>& g); }; }
namespace Controller { class Main {
    std::unique_ptr<View::Screen> screen;
    std::vector<std::shared_ptr<Model::Group>> groups();
}; }
"""

THREE_TIER_SKIP = """
namespace Data { class Repo {}; }
namespace Business { class Service { Data::Repo* repo; }; }
namespace Presentation { class Page { Business::Service* s; Data::Repo* shortcut; }; }
"""


def test_batch_writes_one_row_per_run(tmp_path):
    headers = {"mvc.hpp": MVC_ACTIVE_CONTROLLER, "tier.hpp": THREE_TIER_SKIP}
    for name, code in headers.items():
        (tmp_path / name).write_text(code)

    manifest = tmp_path / "manifest.csv"
    with manifest.open("w", newline="") as fh:
        writer = csv.DictWriter(fh, fieldnames=["id", "architecture", "model", "header_path"])
        writer.writeheader()
        writer.writerow({"id": "1", "architecture": "mvc", "model": "m1", "header_path": str(tmp_path / "mvc.hpp")})
        writer.writerow({"id": "2", "architecture": "3tier", "model": "m2", "header_path": str(tmp_path / "tier.hpp")})

    out = tmp_path / "results"
    assert run_batch(str(manifest), str(out), workers=2) == 2

    rows = {r["id"]: r for r in csv.DictReader((tmp_path / "results.csv").open())}

    mvc = rows["1"]
    assert mvc["well_formed"] == "True"
    assert mvc["conformant"] == "True"            # classical MVC
    assert "conformant_mvc_strict" not in mvc
    assert mvc["model"] == "m1"                   # manifest columns carried through

    tier = rows["2"]
    assert tier["conformant"] == "False"
    assert tier["violations"] == "Presentation→Data"
    assert tier["Presentation_I"] == "1.0" and tier["Data_I"] == "0.0"
