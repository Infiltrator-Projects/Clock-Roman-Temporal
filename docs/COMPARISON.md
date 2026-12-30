> These timings describe a prior release. For the current workload see the [benchmark procedure](reference/REBUILD.md).

# Ancient Roman Temporal Clock on Linux x86-64

The released C 1.0.13 module occupied 22,664 bytes. The stripped C++20 1.0.14 portable module occupies 21,696 bytes, a reduction of 4.3%. The trained native module occupies 21,696 bytes on this host. Both builds have zero dynamic imports and zero required libraries.

## Portable benchmark

| Operation | Original ns | C++20 ns | Old / new |
| --- | ---: | ---: | ---: |
| Format, default | 5716.15 | 271.01 | 21.09× |
| Format, fine request | 8315.79 | 1431.13 | 5.81× |
| Next tick, default | 71192.66 | 20764.95 | 3.43× |
| Next tick, fine request | 33655.10 | 8032.22 | 4.19× |

Each value is the median thread CPU time per call over 15 alternating batches of 1,600 calls. Both modules used the same Common loader, instants and coordinates. Formatting used Australian English and alternated horizontal and vertical layouts. The fine request sets the host precision flag. A clock with fixed units can return the same result for both requests. Ratios greater than one favour the rewrite. Batch times varied on this shared build host. Small differences can be noise. [The raw data](../VALIDATION-RESULTS.json) includes the measured ranges.

## Reproduction

Extract the original module from the [1.0.13 release](https://github.com/Infiltrator-Projects/Clock-Roman-Temporal/releases/tag/v1.0.13) and check its digest against the [review](FORENSIC-AUDIT.md). Run `make -s benchmark BASELINE="/absolute/path/to/Ancient Roman Temporal Clock.so"` in this checkout. The [correctness tests](VALIDATION.md) run separately from the benchmark.
