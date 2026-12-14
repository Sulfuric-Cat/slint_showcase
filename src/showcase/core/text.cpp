#include "showcase/core/text.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace showcase::core {

namespace {

char upper(char c) noexcept
{
    return c >= 'a' && c <= 'z' ? static_cast<char>(c - 'a' + 'A') : c;
}

char lower(char c) noexcept
{
    return c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c;
}

std::string_view trimmed(std::string_view text) noexcept
{
    const auto is_space = [](char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r'; };
    while (!text.empty() && is_space(text.front()))
        text.remove_prefix(1);
    while (!text.empty() && is_space(text.back()))
        text.remove_suffix(1);
    return text;
}

} // namespace

std::string to_upper_ascii(std::string_view text)
{
    std::string result(text);
    std::transform(result.begin(), result.end(), result.begin(), upper);
    return result;
}

std::string to_lower_ascii(std::string_view text)
{
    std::string result(text);
    std::transform(result.begin(), result.end(), result.begin(), lower);
    return result;
}

bool contains_ignore_case(std::string_view haystack, std::string_view needle)
{
    if (needle.empty())
        return true;
    const auto it = std::search(haystack.begin(), haystack.end(), needle.begin(), needle.end(),
                                [](char a, char b) { return lower(a) == lower(b); });
    return it != haystack.end();
}

std::optional<double> parse_number(std::string_view text)
{
    const std::string copy(trimmed(text));
    if (copy.empty())
        return std::nullopt;
    // strtod instead of std::from_chars: floating point from_chars is still
    // missing from some standard libraries.
    char *end = nullptr;
    const double value = std::strtod(copy.c_str(), &end);
    if (end != copy.c_str() + copy.size() || !std::isfinite(value))
        return std::nullopt;
    return value;
}

bool natural_less(std::string_view a, std::string_view b)
{
    const auto number_a = parse_number(a);
    const auto number_b = parse_number(b);
    if (number_a && number_b)
        return *number_a < *number_b;
    // Numbers sort before text.
    if (number_a.has_value() != number_b.has_value())
        return number_a.has_value();
    return std::lexicographical_compare(a.begin(), a.end(), b.begin(), b.end(),
                                        [](char x, char y) { return lower(x) < lower(y); });
}

std::string format_bytes(double bytes)
{
    static constexpr std::array<const char *, 6> units { "B", "kB", "MB", "GB", "TB", "PB" };
    if (!std::isfinite(bytes) || bytes < 0.0)
        bytes = 0.0;
    std::size_t unit = 0;
    while (bytes >= 1000.0 && unit + 1 < units.size()) {
        bytes /= 1000.0;
        ++unit;
    }
    std::array<char, 48> buffer {};
    if (unit == 0)
        std::snprintf(buffer.data(), buffer.size(), "%.0f %s", bytes, units[unit]);
    else
        std::snprintf(buffer.data(), buffer.size(), "%.1f %s", bytes, units[unit]);
    return buffer.data();
}

int collatz_steps(unsigned long long n) noexcept
{
    int steps = 0;
    while (n > 1) {
        n = (n % 2 == 0) ? n / 2 : 3 * n + 1;
        ++steps;
    }
    return steps;
}

} // namespace showcase::core
