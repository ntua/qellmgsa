# SAAI analyzer

Static analysis of LLM-generated C++ architecture-as-code headers. It computes,
from a single dependency graph, the architectural conformance verdict and the
structural metrics used in the paper.

This is a clean reimplementation. It deliberately does not reproduce the
original pipeline in `fragkiskakim/llm-webapp`, which (a) used two different
dependency models for Martin metrics and for conformance, (b) parsed without
the C++ standard library headers, so dependencies expressed through `std::`
containers and smart pointers were lost, and (c) assigned 0 to undefined metric
values.

## 1. Parsing

Parsing the language is delegated to a compiler front end; what this tool adds
is everything above the syntax tree: the architectural mapping (a namespace is
a component, a class is one of its parts), the definition of what counts as a
dependency, the recovery rules for code that does not compile, and the verdicts
and metrics derived from the resulting graph.

Each header is parsed as one C++17 translation unit with libclang. The system
compiler is queried for its include search path, and those directories are
passed explicitly (`-nostdinc -nostdinc++ -isystem ...`), so `std::vector<T>`,
`std::unique_ptr<T>` and similar types resolve to their real template
arguments.

Common standard headers (`<string>`, `<vector>`, `<memory>`, `<map>`, ...) are
force-included for every file, so a forgotten `#include` does not hide the
dependencies written through those types.

Every run records its parse errors, split into three groups:

- **cross-namespace structural errors**: an unresolved name (for example
  `use of undeclared identifier 'Controller'` or `unknown type name ...`) that
  refers to another namespace of the header, or to a class, enumeration or
  alias declared in another namespace. A namespace dependency can be lost;
- **same-namespace structural errors**: an unresolved name that refers to a
  class, enumeration or alias of the namespace in which the error occurs
  (typically a class used before its own declaration). Namespace dependencies
  are unaffected, but class edges inside that namespace, and therefore
  cohesion, can be incomplete;
- **other errors**: everything else, such as uses of third-party names
  (`sql::Driver`), which do not affect the dependencies between the header's
  own namespaces.

**Missing include files.** A header may include a third-party file that is not
installed on the analysis machine (`#include <mysql_driver.h>`). The compiler
treats this as fatal: it reports no later missing file, and references written
as template arguments (`std::vector<Model::Coordinate>`) are lost. Every include
line whose file is not found is therefore blanked (line numbers are kept) and
the header is parsed again, repeating until every remaining include is found.
The removed files are listed in `missing_includes`.

**Recovering edges from cross-namespace errors.** When the compiler cannot
resolve a name, the dependency written through it is lost. For each
cross-namespace structural error the intended namespace edge is recovered when
it is unambiguous: the source is the top-level namespace in which the error
occurs, and every name in the error points to exactly one other top-level
namespace (a namespace named directly, as in `Controller::C` used before
`Controller` is declared, or the single namespace that declares a type used
without its qualifier). A name declared in several namespaces, or also in the
source namespace, recovers nothing. Recovered edges carry the kind `recovered`,
are listed in `recovered_edges`, and give namespace edges only (no class edge).

A header is **well formed** when every cross-namespace structural error was
recovered, and **strictly well formed** when it has no cross-namespace
structural error at all. Its class graph is **complete** when it has no
structural error of either kind. Conformance and Martin metrics use well-formed
headers (the sensitivity analysis repeats them on strictly well-formed ones);
cohesion additionally requires a complete class graph. See section 6.

## 2. The dependency model (one model, used for everything)

A *reference* is any place in the header where a user-declared entity is named:
a type reference, a template reference, or a reference to a member or function.
Entities declared in system headers (the standard library) are ignored.

For every reference we record:

| Field | Meaning |
|---|---|
| source class | innermost user class whose declaration contains the reference |
| source namespace | namespace of the source class (or the enclosing namespace) |
| target class | the user class that is referenced, or that owns the referenced member |
| target namespace | namespace of the referenced declaration |
| kind | `inherit`, `field`, `signature`, `body`, `nested` or `other` |

Kinds:

- `inherit`: base-class specifier (`class B : public A`).
- `field`: data member of the type, by value, pointer, reference, smart pointer
  or as a template argument (`std::vector<std::shared_ptr<A>>`).
- `signature`: parameter or return type of a method, constructor or function.
- `body`: reference inside a function body (the prompt asks for no bodies, but
  some outputs contain them).
- `nested`: a class defined inside another class.
- `other`: anything else (for example a type alias at namespace scope).

From the same list of references we derive:

- **class edges** `(A, B)`: both endpoints are user classes defined in the
  header and `A != B`;
- **namespace edges** `(P, Q)`: source and target namespaces differ.

Enumerations and aliases produce namespace edges but no class edges. A class
that is only forward-declared produces namespace edges but is not a node.

**Misplaced forward declarations.** Models often write
`namespace Controller { namespace Model { class X; } }`, intending to
forward-declare `Model::X` but, in C++, creating a new nested namespace
`Controller::Model`. A nested namespace is read as the top-level namespace of
the same name when (a) it contains nothing but forward declarations of classes
or enumerations and (b) that top-level namespace exists in the header with at
least one definition. Edges, class names and the namespace list are rewritten
accordingly, and every such mapping is reported in `namespace_aliases`.

**Nested namespaces.** After that mapping, every remaining nested namespace
(for example `ServiceLayer::AuthenticationService`) is counted as its top-level
namespace, because the prompt prescribes one namespace per tier or service and
the top-level namespace is the unit of analysis. Edges and class memberships
use the top-level name; the original nested paths are reported in
`nested_namespaces`.

## 3. Structural metrics

Per namespace (package), with `N_c` classes and `N_abstract` abstract classes
(a class is abstract when it declares at least one pure virtual method):

| Metric | Definition | Undefined when |
|---|---|---|
| `Ca` | distinct namespaces with an edge into this one | never |
| `Ce` | distinct namespaces this one has an edge to | never |
| `I` | `Ce / (Ca + Ce)` | `Ca + Ce = 0` |
| `A` | `N_abstract / N_c` | `N_c = 0` |
| `D` | `abs(A + I - 1)`, Martin's normalized distance from the main sequence (his `D_n`) | `A` or `I` undefined |
| `H` | unique undirected internal class pairs / `N_c (N_c - 1) / 2` | `N_c < 2` |

Undefined values are reported as `null` and excluded from averages. They are
never replaced by 0 or 1.

## 4. Conformance for styles with prescribed namespaces

A run **conforms** if and only if every required namespace edge is present,
no forbidden namespace edge is present, and (by default) the header uses
exactly the prescribed namespaces. Any namespace edge that is neither required
nor permitted is forbidden, including every edge that touches a namespace
outside the prescribed set.

| Style | Prescribed | Required | Permitted |
|---|---|---|---|
| three-tier | Presentation, Business, Data | Presentation→Business, Business→Data | none |
| client-server | Client, Server | Client→Server | none |
| MVC (classical formulation, Krasner and Pope 1988) | Model, View, Controller | Controller→Model, Controller→View | View→Model, View→Controller |

Violations, missing edges, extra namespaces and absent prescribed namespaces
are all reported separately, so each failure mode can be analysed on its own.

## 5. Conformance for microservices

The style prescribes no namespace names, so the check is structural. A run
conforms if and only if:

1. it defines at least two service namespaces (classes in the global namespace
   are reported and not counted as a service);
2. the service dependency graph has no cycle;
3. no service holds or inherits a **concrete** class of another service
   (cross-service `field` or `inherit` edges must target abstract classes).
   Using another service's types in method signatures is allowed, since that is
   how services communicate through their interfaces.

## 6. Switches (methodology decisions)

| Switch | Default | Alternative |
|---|---|---|
| `--allow-extra-namespaces` | off: extra namespaces make a run non-conformant | on: judged on edges only |
| microservices check | on | skip |
| well-formedness | primary analysis uses well-formed headers (cohesion: complete class graph only) | sensitivity analyses: strictly well-formed headers; all headers |

## Usage

```bash
python -m saai.cli path/to/header.hpp --style mvc
python -m saai.manifest ../dataset/runs.csv.gz work
python -m saai.batch work/manifest.csv work/results
python -m pytest tests
```
