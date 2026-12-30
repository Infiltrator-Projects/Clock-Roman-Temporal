# Ancient Roman Temporal Clock · model

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

Roman horae were seasonal divisions of daylight. The long summer day and short winter day each contained twelve. Military and literary timekeeping also used night watches, vigiliae. This model takes the four-watch convention and displays completed unciae, twelfths of the current daylight hour.

Use the instantaneous horizon calculation with altitude −0.833°. Let q be the fraction through the current day or night. In daylight n=floor(144q), hour=1+floor(n/12), unciae=n mod 12. Without fine precision ignore the remainder. At night take 1+floor(4q). Switch to watch I at dusk and to hour I at dawn. Intervals are left-inclusive. The rising or setting convention applies to the model horizon.
