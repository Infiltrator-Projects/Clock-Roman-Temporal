# Ancient Roman Temporal Clock

This Roman temporal-hours model divides daylight into twelve seasonal hours and darkness into four night watches. The units vary in duration with season and latitude.

For an illustrative 15-hour day, each temporal hour is 75 ordinary minutes. 37.5 minutes into the first hour is Hour I, VI twelfths. The nine-hour night divides into four watches of 135 minutes each.

## Version 1.0.14

A rejected output leaves the buffer and length untouched. The timer wakes on the first valid millisecond after polar unavailability, including with fine display selected.

This freestanding C++20 module implements the existing version 1 clock interface. It has no dynamic imports, startup constructors or runtime library dependencies. The pinned Common checkout supplies the public interface, test loader and packaging helpers. Neither build requires ICU.

## Build and test

Use a Linux checkout with Git, GNU Make, GCC and G++ with C++20 support, binutils, Bash and dpkg.

```sh
git submodule update --init --recursive
make -j4 check
make -j4 audit-authorities
make -j4 sanitise
```

Use `make deb` for portable amd64 and `make native-deb` for a trained native package. The release workflow tests rewrite branches. Publication runs only on main.

[Illustrated guide](docs/GUIDE.pdf) · [Clock model](docs/MODEL.md) · [Benchmarks](docs/COMPARISON.md) · [Verification](docs/VALIDATION.md) · [Packaging](docs/PACKAGING.md) · [Source history](SOURCE.md)
