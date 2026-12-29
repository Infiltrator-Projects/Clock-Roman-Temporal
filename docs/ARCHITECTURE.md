# How the clock works

The [entry points](../src/provider.cpp) expose immutable metadata and two callbacks. The provider validates input before calculating a reading. The [formatter](../src/format.hpp) measures the UTF-8 bytes before committing any output. A buffer needs the entire label plus its final zero byte. Failed calls preserve the previous buffer and length.

[Clock rules](../src/clock.hpp) select the next visible transition from the supplied instant. Timers are positive integral milliseconds. All evaluation state is private to the call. There is no heap, file access, global locale or background polling thread.

Compute apparent solar phase and dawn/dusk from compact solar geometry using a 0.833-degree horizon correction. Select the day or wrapped night span, scale position into twelve or four parts and floor the period index. Fine daylight mode floors the fractional position times twelve, omitting a zero fraction. Labels are localised. Scheduling searches for the next visible change.

[The ABI check](../tools/check-elf.sh) fails the build on unexpected exports, imports, shared libraries or startup hooks. The final Debian payload is extracted and tested again.
