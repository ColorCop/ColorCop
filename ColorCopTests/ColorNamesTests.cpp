// Copyright (c) 2024 Jay Prall
// SPDX-License-Identifier: MIT

#include <catch2/catch_test_macros.hpp>

#include "ColorNames.h"

TEST_CASE("Exact color matches") {
    REQUIRE(FindNearestColorName(RGB(255, 0, 0)) == "Red");
    REQUIRE(FindNearestColorName(RGB(0, 255, 0)) == "Lime");
    REQUIRE(FindNearestColorName(RGB(0, 0, 255)) == "Blue");
    REQUIRE(FindNearestColorName(RGB(255, 255, 255)) == "White");
}

TEST_CASE("Nearby colors map correctly") {
    REQUIRE(FindNearestColorName(RGB(0, 0, 120)) == "Navy");
    REQUIRE(FindNearestColorName(RGB(245, 10, 10)) == "Red");
    REQUIRE(FindNearestColorName(RGB(250, 250, 250)) == "Snow");
    REQUIRE(FindNearestColorName(RGB(5, 5, 5)) == "Black");
}

TEST_CASE("CSS color matches") {
    REQUIRE(
        FindNearestColorName(
            RGB(100, 149, 237)) == "CornflowerBlue");

    REQUIRE(
        FindNearestColorName(
            RGB(70, 130, 180)) == "SteelBlue");

    REQUIRE(
        FindNearestColorName(
            RGB(34, 139, 34)) == "ForestGreen");

    REQUIRE(
        FindNearestColorName(
            RGB(255, 105, 180)) == "HotPink");
}

TEST_CASE("Additional CSS color matches") {
    REQUIRE(
        FindNearestColorName(
            RGB(255, 165, 0)) == "Orange");

    REQUIRE(
        FindNearestColorName(
            RGB(255, 69, 0)) == "OrangeRed");

    REQUIRE(
        FindNearestColorName(
            RGB(165, 42, 42)) == "Brown");

    REQUIRE(
        FindNearestColorName(
            RGB(218, 112, 214)) == "Orchid");
}

TEST_CASE("Exact CSS matches") {
    REQUIRE(
        FindNearestColorName(
            RGB(255, 250, 250)) == "Snow");

    REQUIRE(
        FindNearestColorName(
            RGB(255, 245, 238)) == "SeaShell");

    REQUIRE(
        FindNearestColorName(
            RGB(102, 51, 153)) == "RebeccaPurple");
}

TEST_CASE("ColorTypes RGB helpers") {
    const auto color = RGB(1, 2, 3);

    REQUIRE(GetRValue(color) == 1);
    REQUIRE(GetGValue(color) == 2);
    REQUIRE(GetBValue(color) == 3);
}
