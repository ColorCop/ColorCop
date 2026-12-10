// Copyright (c) 2026 Jay Prall
// SPDX-License-Identifier: MIT
// CssHex.h : CSS hexadecimal color formatting
//
#pragma once

#include "ColorTypes.h"

#include <string>

namespace CssHex {

[[nodiscard]] constexpr bool CanUseShorthand(COLORREF color) noexcept {
    const auto canShorten = [](unsigned value) {
        return (value >> 4) == (value & 0x0F);
    };

    return canShorten(GetRValue(color)) &&
           canShorten(GetGValue(color)) &&
           canShorten(GetBValue(color));
}

[[nodiscard]] inline std::string Format(
    COLORREF color, bool useShorthand = false) {
    constexpr char digits[] = "0123456789ABCDEF";

    const auto red = GetRValue(color);
    const auto green = GetGValue(color);
    const auto blue = GetBValue(color);

    std::string result = "#";
    result.reserve(7);

    const auto appendHex = [&](unsigned value) {
        result += digits[value >> 4];
        result += digits[value & 0x0F];
    };

    if (useShorthand && CanUseShorthand(color)) {
        result += digits[red >> 4];
        result += digits[green >> 4];
        result += digits[blue >> 4];
    } else {
        appendHex(red);
        appendHex(green);
        appendHex(blue);
    }

    return result;
}

}  // namespace CssHex
