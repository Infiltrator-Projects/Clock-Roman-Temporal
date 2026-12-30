> Historical record from an earlier revision. Its test paths, dependencies and results belong to that revision. See the [current reference and test scope](reference/COVERAGE.md).

# Review of 1.0.13

A rejected output leaves the buffer and length untouched. The timer wakes on the first valid millisecond after polar unavailability, including with fine display selected.

The [baseline](https://github.com/Infiltrator-Projects/Clock-Roman-Temporal/tree/cc8ca517d8ece0c76045826136f0dbb102ba40aa) module has SHA-256 `baa1d483cbccca3e69f4f8621f56c7f9387c957456c46ab082e85678c8ae6d9a`. Its portable Debian archive has SHA-256 `327595f3ff558d38f8eb64fffaa9a7854ba466498b230c442b0d032bbcd2754d`.

The [regression suite](../tests/clock-contract.cpp) exercises the provider and the public loader. The reference implementation is separate from the production headers. These tests establish agreement with the stated clock model. They do not measure the accuracy of real-world observations.
