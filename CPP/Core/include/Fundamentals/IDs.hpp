#pragma once

#include <cstdint>


namespace Fundamentals::IDs {

  /* [ Reference ] https://github.com/ai/nanoid
   * The default length of the Nano ID. */
  inline constexpr std::uint8_t FIXED_CHARACTERS_COUNT_IN_NANO_ID = 21;

  /* [ Reference ] https://www.rfc-editor.org/rfc/rfc9562
   * 32 hexadecimal digits + 4 hyphens, e.g. "f81d4fae-7dec-41d0-a765-00a0c91e6bf6".
   * Unlike the TypeScript and C# versions, the name has a single underscore before "VERSION": in C++, any identifier
   * that contains a double underscore is reserved for the compiler and the standard library. */
  inline constexpr std::uint8_t FIXED_CHARACTERS_COUNT_IN_UNIVERSAL_UNIQUE_ID_VERSION_4 = 36;

}
