// Copyright (c) 2026 Jay Prall
// SPDX-License-Identifier: MIT

#include <catch2/catch_test_macros.hpp>

#include "CssHex.h"

TEST_CASE("CSS hex formatting without shorthand") {
    CHECK(CssHex::Format(RGB(255, 255, 255)) == "#FFFFFF");  // NOLINT(readability/check)
    CHECK(CssHex::Format(RGB(0, 0, 0)) == "#000000");        // NOLINT(readability/check)
    CHECK(CssHex::Format(RGB(255, 0, 0)) == "#FF0000");      // NOLINT(readability/check)
    CHECK(CssHex::Format(RGB(0, 102, 204)) == "#0066CC");    // NOLINT(readability/check)
    CHECK(CssHex::Format(RGB(17, 34, 51)) == "#112233");     // NOLINT(readability/check)
    CHECK(CssHex::Format(RGB(15, 16, 17)) == "#0F1011");     // NOLINT(readability/check)
    CHECK(CssHex::Format(RGB(145, 132, 238)) == "#9184EE");  // NOLINT(readability/check)
}

TEST_CASE("CSS hex formatting with shorthand") {
    CHECK(CssHex::Format(RGB(255, 255, 255), true) == "#FFF");  // NOLINT(readability/check)
    CHECK(CssHex::Format(RGB(0, 0, 0), true) == "#000");        // NOLINT(readability/check)
    CHECK(CssHex::Format(RGB(255, 0, 0), true) == "#F00");      // NOLINT(readability/check)
    CHECK(CssHex::Format(RGB(0, 102, 204), true) == "#06C");    // NOLINT(readability/check)
    CHECK(CssHex::Format(RGB(255, 136, 0), true) == "#F80");    // NOLINT(readability/check)
    CHECK(CssHex::Format(RGB(17, 34, 51), true) == "#123");     // NOLINT(readability/check)
    CHECK(CssHex::Format(RGB(170, 187, 204), true) == "#ABC");  // NOLINT(readability/check)
}

TEST_CASE("CSS hex shorthand preserves noneligible colors") {
    CHECK(CssHex::Format(RGB(18, 52, 86), true) == "#123456");     // NOLINT(readability/check)
    CHECK(CssHex::Format(RGB(145, 132, 238), true) == "#9184EE");  // NOLINT(readability/check)
    CHECK(CssHex::Format(RGB(254, 255, 255), true) == "#FEFFFF");  // NOLINT(readability/check)
    CHECK(CssHex::Format(RGB(255, 18, 255), true) == "#FF12FF");   // NOLINT(readability/check)
    CHECK(CssHex::Format(RGB(255, 255, 18), true) == "#FFFF12");   // NOLINT(readability/check)
}
