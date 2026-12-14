#include "showcase/core/text.h"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

using namespace showcase::core;

TEST_CASE("ASCII case conversion leaves other bytes alone", "[text]")
{
    CHECK(to_upper_ascii("Slint 1.19") == "SLINT 1.19");
    CHECK(to_lower_ascii("Slint 1.19") == "slint 1.19");
    CHECK(to_upper_ascii("") == "");
    // UTF-8 multi-byte sequences pass through unchanged.
    CHECK(to_upper_ascii("größe") == "GRößE");
}

TEST_CASE("contains_ignore_case", "[text]")
{
    CHECK(contains_ignore_case("Write the business logic", "BUSINESS"));
    CHECK(contains_ignore_case("anything", ""));
    CHECK(contains_ignore_case("", ""));
    CHECK_FALSE(contains_ignore_case("", "x"));
    CHECK_FALSE(contains_ignore_case("short", "much longer needle"));
    CHECK_FALSE(contains_ignore_case("Ship it", "shop"));
}

TEST_CASE("parse_number accepts whole numbers only", "[text]")
{
    CHECK(parse_number("12") == 12.0);
    CHECK(parse_number("  -3.5 ") == -3.5);
    CHECK(parse_number("1e3") == 1000.0);
    CHECK_FALSE(parse_number("").has_value());
    CHECK_FALSE(parse_number("   ").has_value());
    CHECK_FALSE(parse_number("12abc").has_value());
    CHECK_FALSE(parse_number("abc").has_value());
    CHECK_FALSE(parse_number("nan").has_value());
    CHECK_FALSE(parse_number("inf").has_value());
}

TEST_CASE("natural_less compares numbers numerically and text without case", "[text]")
{
    CHECK(natural_less("9", "10"));
    CHECK_FALSE(natural_less("10", "9"));
    CHECK(natural_less("24.7", "4222.6"));
    CHECK(natural_less("earth", "Mars"));
    CHECK_FALSE(natural_less("Mars", "earth"));
    // Equal values are not less than each other (strict weak ordering).
    CHECK_FALSE(natural_less("5", "5.0"));
    CHECK_FALSE(natural_less("Venus", "venus"));
    // Numbers sort before text.
    CHECK(natural_less("7", "seven"));
    CHECK_FALSE(natural_less("seven", "7"));
}

TEST_CASE("format_bytes picks a decimal unit", "[text]")
{
    CHECK(format_bytes(0) == "0 B");
    CHECK(format_bytes(999) == "999 B");
    CHECK(format_bytes(1000) == "1.0 kB");
    CHECK(format_bytes(1'500'000) == "1.5 MB");
    CHECK(format_bytes(2.5e9) == "2.5 GB");
    // Out-of-range input is clamped rather than printed as nonsense.
    CHECK(format_bytes(-5) == "0 B");
    CHECK(format_bytes(1e30).ends_with(" PB"));
}

TEST_CASE("collatz_steps", "[text]")
{
    CHECK(collatz_steps(0) == 0);
    CHECK(collatz_steps(1) == 0);
    CHECK(collatz_steps(2) == 1);
    CHECK(collatz_steps(3) == 7);
    CHECK(collatz_steps(27) == 111);
}
