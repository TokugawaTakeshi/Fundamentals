#pragma once

#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <ostream>
#include <string_view>

/* `<version>` defines the library feature-test macros such as `__cpp_lib_format`. It is a C++20 header, but every
 * major standard library also provides it in C++17 mode. `__has_include` keeps this safe either way. */
#if __has_include(<version>)
  #include <version>
#endif

#if defined(__cpp_lib_format)
  #include <format>
#endif


namespace Fundamentals::DateTime {

  /* ━━━ Days of Week Names ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
   * The C++ counterpart of a TypeScript string enum has three parts:
   *   1. `enum class`: the type itself. 1 byte, no implicit conversion from integers or strings, usable in `switch`.
   *   2. A `constexpr` table of entries: the keys and string values, and the way to iterate.
   *   3. Functions: `toString`, `tryParse…`, `operator<<`, and `std::formatter`.
   *
   * Use this enum as the reference when you write the other enums. */

  /* `: std::uint8_t` fixes the size at 1 byte. Without it, the underlying type would be `int` (4 bytes). */
  enum class DaysOfWeekNames : std::uint8_t {
    sunday,
    monday,
    tuesday,
    wednesday,
    thursday,
    friday,
    saturday
  };


  struct DaysOfWeekNamesEntry {
    DaysOfWeekNames enumerator;
    std::string_view key;
    std::string_view value;
  };

  /* Stored in the read-only data of the binary: no constructor runs at startup and nothing is allocated.
   * Iterate as:
   *   for (const auto& [ enumerator, key, value ] : DAYS_OF_WEEK_NAMES_ENTRIES) { … }
   *
   * The double braces: the outer pair belongs to `std::array`, the inner pair to the C array inside it. */
  inline constexpr std::array<DaysOfWeekNamesEntry, 7> DAYS_OF_WEEK_NAMES_ENTRIES {{
    { DaysOfWeekNames::sunday,    "sunday",    "SUNDAY"    },
    { DaysOfWeekNames::monday,    "monday",    "MONDAY"    },
    { DaysOfWeekNames::tuesday,   "tuesday",   "TUESDAY"   },
    { DaysOfWeekNames::wednesday, "wednesday", "WEDNESDAY" },
    { DaysOfWeekNames::thursday,  "thursday",  "THURSDAY"  },
    { DaysOfWeekNames::friday,    "friday",    "FRIDAY"    },
    { DaysOfWeekNames::saturday,  "saturday",  "SATURDAY"  }
  }};

  /* `toString` finds an entry by using the enumerator's numeric value as the array index. This check stops the
   * compilation if someone reorders the enumerators or the table so that they no longer match. */
  static_assert(
    [] {
      for (std::size_t index = 0; index < DAYS_OF_WEEK_NAMES_ENTRIES.size(); ++index) {
        if (DAYS_OF_WEEK_NAMES_ENTRIES[index].enumerator != static_cast<DaysOfWeekNames>(index)) {
          return false;
        }
      }
      return true;
    }(),
    "The order of DAYS_OF_WEEK_NAMES_ENTRIES must match the order of the DaysOfWeekNames enumerators."
  );


  /* Precondition: `dayOfWeekName` is one of the enumerators. A value forced in with
   * `static_cast<DaysOfWeekNames>(42)` would read past the end of the array. The `assert` catches that in Debug builds
   * and costs nothing in Release builds (where `NDEBUG` is defined). */
  [[nodiscard]] constexpr std::string_view toString(DaysOfWeekNames dayOfWeekName) noexcept {
    const auto index = static_cast<std::size_t>(dayOfWeekName);
    assert(index < DAYS_OF_WEEK_NAMES_ENTRIES.size());
    return DAYS_OF_WEEK_NAMES_ENTRIES[index].value;
  }

  /* The counterpart of C# `TryParse`: compares exactly (case-sensitive) with the values, e.g. "SUNDAY". Returns an
   * empty `std::optional` if nothing matches.
   *   if (const auto dayOfWeekName = tryParseDaysOfWeekNames(input)) { use(*dayOfWeekName); }
   *
   * The enum's name is part of the function name because C++ cannot overload on return type alone, and every enum
   * will need its own parser. */
  [[nodiscard]] constexpr std::optional<DaysOfWeekNames> tryParseDaysOfWeekNames(std::string_view value) noexcept {
    for (const auto& entry : DAYS_OF_WEEK_NAMES_ENTRIES) {
      if (entry.value == value) {
        return entry.enumerator;
      }
    }
    return std::nullopt;
  }

  /* Makes `std::cout << DaysOfWeekNames::sunday` print "SUNDAY". Without this overload, that line does not compile.
   * It must be declared in the same namespace as the enum: the compiler finds it there by argument-dependent lookup
   * (ADL), so users do not need any `using` declaration. */
  inline std::ostream& operator<<(std::ostream& stream, DaysOfWeekNames dayOfWeekName) {
    return stream << toString(dayOfWeekName);
  }

}


/* Makes `std::format("{}", DaysOfWeekNames::sunday)` and `std::println(…)` (C++23) produce "SUNDAY". This is only
 * compiled where `<format>` exists (C++20 and later). Inheriting from the `std::string_view` formatter also brings
 * its format specifiers, e.g. `std::format("{:>10}", …)` for right alignment. */
#if defined(__cpp_lib_format)

  template <>
  struct std::formatter<Fundamentals::DateTime::DaysOfWeekNames> : std::formatter<std::string_view> {

    auto format(Fundamentals::DateTime::DaysOfWeekNames dayOfWeekName, std::format_context& context) const {
      return std::formatter<std::string_view>::format(Fundamentals::DateTime::toString(dayOfWeekName), context);
    }

  };

#endif
