# Why were files downloaded for Profiler if it is already under `dev`? (2027-01-01)

Profiler itself was not downloaded. Two of its third-party Git submodules were not checked out:
`third_party/benchmark` (needed to build `profiler_benchmark`) and `third_party/ittapi`.
`git submodule update --init --recursive` fetched them at the commits Profiler pins.

Other repositories under `dev` (`Memory`, `Parallel`, `Scalars`) already hold Google Benchmark at the same
commit, `fbeb9ce`. Pointing the build at one of those copies would have avoided the benchmark download.

The fetch does not change any tracked file in Profiler.
