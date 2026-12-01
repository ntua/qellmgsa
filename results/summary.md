# Results summary

Primary scope: well-formed runs (every cross-namespace parse error recovered to a single namespace edge; cohesion additionally requires a complete class graph) (1256 of 1260 runs). Sensitivity scope: all 1260 runs.

## Well-formed share of runs (model x style)

| model    |   3tier |   client-server |   mvc |   microservices |
|:---------|--------:|----------------:|------:|----------------:|
| claude   |   1.000 |           1.000 | 1.000 |           1.000 |
| deepseek |   1.000 |           1.000 | 1.000 |           1.000 |
| gemini   |   1.000 |           1.000 | 1.000 |           1.000 |
| gpt5.2   |   1.000 |           1.000 | 1.000 |           1.000 |
| grok     |   1.000 |           1.000 | 1.000 |           1.000 |
| mistral  |   1.000 |           1.000 | 1.000 |           1.000 |
| qwen     |   0.983 |           1.000 | 1.000 |           0.950 |

## Conformance, primary scope

| style         |   runs |   pooled |   equal_weight |   models |
|:--------------|-------:|---------:|---------------:|---------:|
| 3tier         |    419 |    0.513 |          0.513 |        7 |
| client-server |    210 |    0.471 |          0.471 |        7 |
| mvc           |    210 |    0.886 |          0.886 |        7 |
| microservices |    417 |    0.420 |          0.422 |        7 |

## Conformance, sensitivity scope (all runs, including malformed ones)

| style         |   runs |   pooled |   equal_weight |   models |
|:--------------|-------:|---------:|---------------:|---------:|
| 3tier         |    420 |    0.512 |          0.512 |        7 |
| client-server |    210 |    0.471 |          0.471 |        7 |
| mvc           |    210 |    0.886 |          0.886 |        7 |
| microservices |    420 |    0.419 |          0.419 |        7 |

## Conformance, sensitivity scope (runs with no cross-namespace parse error, 1202 runs)

| style         |   runs |   pooled |   equal_weight |   models |
|:--------------|-------:|---------:|---------------:|---------:|
| 3tier         |    409 |    0.509 |          0.507 |        7 |
| client-server |    207 |    0.478 |          0.474 |        7 |
| mvc           |    202 |    0.881 |          0.883 |        7 |
| microservices |    384 |    0.406 |          0.413 |        7 |

## Failure modes, primary scope

| style         |   runs |   any_violation |   any_missing |   extra_namespaces | top_violations                                                                                                      | top_missing                                     |
|:--------------|-------:|----------------:|--------------:|-------------------:|:--------------------------------------------------------------------------------------------------------------------|:------------------------------------------------|
| 3tier         |    419 |           0.422 |         0.212 |              0.007 | Presentation→Data 37.2%; Data→Business 4.5%; Business→<global> 0.7%; Data→<global> 0.5%; Presentation→<global> 0.5% | Presentation→Business 21.0%; Business→Data 0.2% |
| client-server |    210 |           0.224 |         0.486 |              0.019 | Server→Client 21.4%; Server→<global> 1.4%; Client→<global> 1.0%; Utils→Server 0.5%                                  | Client→Server 48.6%                             |
| mvc           |    210 |           0.000 |         0.114 |              0.000 |                                                                                                                     | Controller→View 11.0%; Controller→Model 0.5%    |

## Microservices checks, primary scope

|    runs |   conformant |   degenerate |   has_cycle |   internal_access |   median_services |
|--------:|-------------:|-------------:|------------:|------------------:|------------------:|
| 417.000 |        0.420 |        0.012 |       0.101 |             0.559 |             4.000 |

## Conformance by model, primary scope

| model    |   3tier |   client-server |   mvc |   microservices |
|:---------|--------:|----------------:|------:|----------------:|
| claude   |   0.733 |           0.500 | 1.000 |           0.617 |
| deepseek |   0.167 |           0.000 | 0.567 |           0.550 |
| gemini   |   0.700 |           0.500 | 1.000 |           0.267 |
| gpt5.2   |   0.600 |           0.933 | 0.967 |           0.267 |
| grok     |   0.517 |           0.800 | 1.000 |           0.217 |
| mistral  |   0.550 |           0.267 | 1.000 |           0.350 |
| qwen     |   0.322 |           0.300 | 0.667 |           0.684 |

## Namespace role profiles (equal weight per model), primary scope

| style         | namespace    | expected_I   |    Ca |    Ce |     I |     A |     D |     H |   I_undefined |
|:--------------|:-------------|:-------------|------:|------:|------:|------:|------:|------:|--------------:|
| 3tier         | Presentation | High         | 0.000 | 1.167 | 1.000 | 0.086 | 0.069 | 0.304 |         0.062 |
| 3tier         | Business     | Medium       | 0.835 | 1.005 | 0.598 | 0.098 | 0.450 | 0.310 |         0.000 |
| 3tier         | Data         | Low          | 1.370 | 0.050 | 0.025 | 0.095 | 0.881 | 0.416 |         0.002 |
| client-server | Client       | High         | 0.214 | 0.524 | 0.775 | 0.033 | 0.222 | 0.527 |         0.305 |
| client-server | Server       | Low          | 0.521 | 0.230 | 0.237 | 0.037 | 0.752 | 0.444 |         0.305 |
| mvc           | Controller   | High         | 0.433 | 1.886 | 0.853 | 0.048 | 0.192 | 0.613 |         0.000 |
| mvc           | View         | Medium       | 0.890 | 1.305 | 0.583 | 0.208 | 0.398 | 0.433 |         0.000 |
| mvc           | Model        | Low          | 1.867 | 0.000 | 0.000 | 0.047 | 0.953 | 0.599 |         0.000 |

## Microservices: run-level metric means over services (equal weight per model), primary scope

|   mean_I |   mean_A |   mean_D |   mean_H |
|---------:|---------:|---------:|---------:|
|    0.502 |    0.075 |    0.511 |    0.518 |
