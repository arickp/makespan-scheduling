# Makespan Scheduling

A C++ experiment comparing scheduling algorithms for jobs whose processing times depend on the machine. The goal is to minimize the maximum machine load (makespan).

Includes an exhaustive exact solver, two implementations of Ibarra-Kim scheduling heuristics, and Eric Popelka's experimental search heuristic. It illustrates the tradeoff between solution quality and computation time.

[Project summary (PDF)](docs/makespan-scheduling-summary.pdf) · [Archived write-up draft (PDF)](docs/historical-report-draft.pdf)

The archived PDF is a five-page draft that ends mid-proof. The summary describes the restored project; the more extensive historical LaTeX source remains available under `docs/`.

## Build, test, and run

Requires a C++11 compiler, Make, and Python 3 for the test runner.

```sh
./scripts/build.sh
./scripts/test.sh
./makespan --help
./makespan 3 2 n
./makespan 4 3 y y 42
./scripts/run_examples.sh
```

Arguments are `num_jobs num_machines random?(y/n) [run_opt?(y/n)] [seed]`. Dimensions must be positive. `n` generates the historical structured processing-time matrix; `y` generates processing times from 1 to 100. The optional seed makes randomized trials repeatable on the same C library; `rand()` sequences can differ between platforms. The exact solver runs by default. Pass `n` as the fourth argument to skip it.

Results include average makespans, elapsed times, and empirical ratios against the exact solver when enabled. These measured ratios are not proofs of worst-case approximation guarantees. Default builds run one trial; for several trials use `make clean && make CPPFLAGS=-DNUM_TRIALS=5`.

**Use small instances:** the exact solver enumerates m^n schedules, and the experimental heuristic also enumerates candidate schedules. Skipping the exact solver does not make the remaining experiment suitable for arbitrarily large inputs.

## Tests and reviewer guide

`make check` checks 240 schedules across fixed-seed matrices. An independent recursive oracle verifies the exact solver; every algorithm must assign each job exactly once, report consistent machine loads, and produce a makespan no smaller than the oracle optimum. Additional CLI checks cover valid examples and invalid dimensions.

- `opt.cpp`: exhaustive enumeration baseline.
- `ibarra_kim_1.cpp`, `ibarra_kim_2.cpp`: historical heuristic implementations.
- `popelka.cpp`: experimental candidate-reduction heuristic; no new approximation guarantee is claimed.
- `util.cpp/.h`: jobs, machines, schedules, and measurement helpers.
- `main.cpp`: trial generation and summary output.

Restoration adds a portable Makefile, positive-dimension validation, optional seed, help, makespan reporting, and an independent test harness. The historical algorithm implementations are retained.

## Historical report

[Report source](docs/historical-report.tex) and [references](docs/references.bib) explain the original investigation. The report's empirical results belong to the historical experiment; they have not been remeasured on current hardware. Optional LaTeX compilation from `docs/` requires the packages listed in the source, including the external `pseudocode` package (not vendored or relicensed here) and is separate from the code build. The algorithm names identify implementations studied in the report rather than independently verified reproductions of every theoretical guarantee.

## License

[MIT License](LICENSE), copyright Eric Popelka. Algorithm and literature references are retained in the report bibliography.
