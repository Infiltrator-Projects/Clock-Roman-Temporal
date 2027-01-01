# Ancient Roman Temporal Clock

Roman horae were seasonal divisions of daylight. The long summer day and short winter day each contained twelve. Military and literary timekeeping also used night watches, vigiliae. This model takes the four-watch convention and displays completed unciae, twelfths of the current daylight hour.

The InfiltratorOS clock resource `roman-temporal` implements the rules in the [Ancient Roman Temporal Clock manual](docs/GUIDE.pdf). The PDF includes the historical convention, calculations, numerical limits, worked examples, vocabulary, public interface, reconstruction procedure and tests.

- [History, cultural use and regional variants](docs/HISTORY.md) · also in the [manual](docs/GUIDE.pdf#page=14) from page 14
- [Source history](SOURCE.md)

## Build and verify

Use a native GNU/Linux C++20 toolchain with Make, Bash and binutils. The public declarations are included. No Common source checkout or third-party development library is required for a normal build or test.

```sh
make -j2
make check
make audit-authorities
make sanitise
```

The portable resource is `build/Ancient Roman Temporal Clock.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

Real Roman instruments required adjustment, and locality, terrain and period matter. The mathematical model assumes ideal geometry. A missing crossing reads N/A ROM. There is no fabricated watch through polar day.

## Installed files

The portable and native packages install `/System/Libraries/Clocks/Ancient Roman Temporal.so` and `/System/Resources/Manuals/Clocks/Ancient Roman Temporal.pdf`. The package identifier remains `clock-roman-temporal`.
