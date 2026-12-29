// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include "format.hpp"
#include "language.hpp"
#include "solar.hpp"

namespace dial {

constexpr bool valid(Input x) noexcept
{
    return x.lat>=-90 && x.lat<=90 && x.lon>=-180 && x.lon<=180;
}
struct Reading {
    int value;
    bool daylight;
    friend constexpr bool operator==(Reading,Reading) = default;
};
inline constexpr Reading missing{-1,false};

// Compare numerical periods directly. Translation and layout cannot
// move an astronomical boundary or affect the next timer.
inline Reading sample(Input x, const sky::Horizon &site) noexcept
{
    const auto utc = sky::split(x.us);
    const auto model = sky::sun(utc.days,static_cast<double>(utc.phase)/day);
    const auto h = site.cosine(model.declination);
    if (h < -1 || h > 1) return missing;
    const auto raw = utc.phase/static_cast<long double>(second)
        + static_cast<long double>(x.lon)*240 + model.equation*60.0L;
    const auto apparent = raw<0 ? raw+86400 : raw>=86400 ? raw-86400 : raw;
    const double half = sky::hour_angle(h)*(43200/sky::pi);
    if (half<=0 || half>=43200) return missing;
    const auto dawn = 43200-half, dusk = 43200+half;
    const bool daylight = apparent>=dawn && apparent<dusk;
    const auto span = daylight ? 2*half : 86400-2*half;
    const auto elapsed = daylight ? apparent-dawn
        : apparent>=dusk ? apparent-dusk : apparent+86400-dusk;
    const int count = daylight ? (x.fine ? 144 : 12) : 4;
    const int part = static_cast<int>(elapsed*count/span);
    const int slot = part<count ? part : count-1;
    return {daylight && !x.fine ? slot*12 : slot,daylight};
}
inline Reading read(Input x) noexcept { return sample(x,sky::Horizon{x.lat}); }

inline std::uint32_t next(Input x) noexcept
{
    const sky::Horizon site{x.lat};
    const auto initial = sample(x,site);
    const bool polar = initial==missing;
    const unsigned horizon = polar ? 60000U : 86400000U;
    const auto limit = x.us > INT64_MAX-Time{1000}*horizon
        ? static_cast<unsigned>((INT64_MAX-x.us)/1000) : horizon;
    if (!limit) return 0;
    auto changed = [&](unsigned ms) {
        auto probe=x;
        probe.us+=ms*Time{1000};
        return sample(probe,site)!=initial;
    };
    // While unavailable, check the whole retry interval for a return.
    // On a transition bracket, find the first visible millisecond.
    unsigned lo=0;
    unsigned hi=polar ? 60000U : 30000U;
    for (;;) {
        if (hi>limit) hi=limit;
        if (changed(hi)) break;
        if (hi==limit) return polar && limit==60000U ? limit : 0;
        lo=hi;
        hi += hi<30000 ? hi : 60000;
    }
    while (hi-lo>1) {
        const auto mid=lo+(hi-lo)/2;
        if (changed(mid)) hi=mid;
        else lo=mid;
    }
    return hi;
}

struct Words { View hour, watch, one, many; };
constexpr Words labels(const char *locale) noexcept
{
    if (!locale) return {"Hora","Vigilia","uncia","unciae"};
    if (language(locale,"de")) return {"Stunde","Wache","Zwölftel","Zwölftel"};
    if (language(locale,"es")) return {"Hora","Vigilia","doceavo","doceavos"};
    if (language(locale,"fr")) return {"Heure","Veille","douzième","douzièmes"};
    if (language(locale,"it")) return {"Ora","Vigilia","dodicesimo","dodicesimi"};
    if (language(locale,"pt")) return {"Hora","Vigília","duodécimo","duodécimos"};
    if (language(locale,"ru")) return {"Час","Стража","двенадцатая","двенадцатых"};
    if (language(locale,"ja")) return {"時","夜番","十二分の一","十二分の一"};
    if (traditional(locale)) return {"時","更","十二分之一時","十二分之一時"};
    if (language(locale,"zh")) return {"时","更","十二分之一时","十二分之一时"};
    return {"Hour","Watch","twelfth","twelfths"};
}
inline void write(Text &out, Reading r, bool vertical, const char *locale) noexcept
{
    using namespace std::literals;
    if (r==missing) { out.append("N/A"); out.suffix("ROM",vertical); return; }
    constexpr View numerals[]{"I","II","III","IV","V","VI","VII","VIII","IX","X","XI","XII"};
    const auto words=labels(locale);
    out.append(r.daylight ? words.hour : words.watch);
    out.suffix(numerals[r.daylight ? r.value/12 : r.value],vertical);
    const int uncia = r.value%12;
    if (r.daylight && uncia) {
        out.append(vertical ? "\n"sv : " · "sv);
        out.append(numerals[uncia-1]);
        out.put(' ');
        out.append(uncia==1 ? words.one : words.many);
    }
}
} // namespace dial
