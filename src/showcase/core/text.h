#pragma once

#include <optional>
#include <string>
#include <string_view>

namespace showcase::core {

/// ASCII upper-case copy; bytes of multi-byte UTF-8 sequences are left alone.
[[nodiscard]] std::string to_upper_ascii(std::string_view text);

/// ASCII lower-case copy; bytes of multi-byte UTF-8 sequences are left alone.
[[nodiscard]] std::string to_lower_ascii(std::string_view text);

/// Case-insensitive (ASCII) substring test. An empty needle matches everything.
[[nodiscard]] bool contains_ignore_case(std::string_view haystack, std::string_view needle);

/// Parses the whole string as a number: "12", "-3.5", "1e3". Surrounding
/// spaces are allowed, anything else makes it `nullopt`.
[[nodiscard]] std::optional<double> parse_number(std::string_view text);

/// Orders two table cells: numerically when both are numbers, otherwise as
/// case-insensitive text. Returns true when `a` sorts before `b`.
[[nodiscard]] bool natural_less(std::string_view a, std::string_view b);

/// "1.5 kB", "20.0 MB", ... with decimal (1000-based) units.
[[nodiscard]] std::string format_bytes(double bytes);

/// Number of steps the Collatz sequence starting at `n` takes to reach 1.
[[nodiscard]] int collatz_steps(unsigned long long n) noexcept;

} // namespace showcase::core
