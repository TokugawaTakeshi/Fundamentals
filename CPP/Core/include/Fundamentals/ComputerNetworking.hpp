#pragma once

#include <cstdint>


namespace Fundamentals::ComputerNetworking
{
  
  inline constexpr std::uint8_t NETWORK_PORT_MINIMAL_VALUE = 1;
  inline constexpr std::uint16_t NETWORK_PORT_MAXIMAL_VALUE = 65'535;
  
  inline constexpr std::uint8_t HTTPS_DEFAULT_PORT = 443;
  inline constexpr std::uint8_t HTTP_DEFAULT_PORT = 80;
  
}