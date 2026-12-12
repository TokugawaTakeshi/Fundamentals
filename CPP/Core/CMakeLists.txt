# ━━━ Project ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
# 3.23 is required for `FILE_SET HEADERS`, which gives one place to list the headers. The include directory for
# consumers, the header installation, and the IDE file list are all derived from it.
cmake_minimum_required(VERSION 3.23)

project(
  Fundamentals
  # Keep in sync with `version` in conanfile.py.
  VERSION 0.1.0
  DESCRIPTION "Fundamental constants and enumerations"
  HOMEPAGE_URL "https://github.com/TokugawaTakeshi/Fundamental_constants-ECMAScript"
  LANGUAGES CXX
)

# Defaults to ON only when this is the main project. When someone pulls the library in via `FetchContent` or
# `add_subdirectory`, nothing is installed unless they ask for it.
option(FUNDAMENTALS_INSTALL "Generate the install target" ${PROJECT_IS_TOP_LEVEL})


# ━━━ Library ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
# INTERFACE = header-only. Nothing is compiled here; the target only carries usage requirements (include directory,
# minimal C++ standard) to whoever links it.
add_library(Fundamentals INTERFACE)

# The namespaced alias lets consumers write `Fundamentals::Fundamentals` everywhere. This name is the same whether
# the library comes from `FetchContent`, `find_package`, or Conan. A typo in it is a configure error rather than
# being silently treated as a linker flag.
add_library(Fundamentals::Fundamentals ALIAS Fundamentals)

target_sources(
  Fundamentals
  INTERFACE
    FILE_SET HEADERS
    BASE_DIRS include
    FILES
      include/Fundamentals/Fundamentals.hpp
      include/Fundamentals/ComputerNetworking.hpp
      include/Fundamentals/DataTypes.hpp
      include/Fundamentals/DateTime.hpp
      include/Fundamentals/EmailAddress.hpp
      include/Fundamentals/IDs.hpp
)

# Consumers get at least C++17 (`inline` variables, `std::string_view`, nested namespaces). If they already use a
# newer standard, it is kept.
target_compile_features(Fundamentals INTERFACE cxx_std_17)


# ━━━ Installation ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
# After `cmake --install`, other projects can use `find_package(Fundamentals 0.1 REQUIRED)` and then
# `target_link_libraries(App PRIVATE Fundamentals::Fundamentals)`.
if(FUNDAMENTALS_INSTALL)

  include(GNUInstallDirs)            # standard directory names: include/, share/, …
  include(CMakePackageConfigHelpers)

  # The headers in the file set go to <prefix>/include/Fundamentals/…, and the installed target gets <prefix>/include
  # as its include directory.
  install(TARGETS Fundamentals EXPORT FundamentalsTargets FILE_SET HEADERS)

  # A header-only library has nothing architecture-specific, so its CMake files go to share/ rather than lib/.
  set(FUNDAMENTALS_CMAKE_INSTALL_DIRECTORY "${CMAKE_INSTALL_DATADIR}/cmake/Fundamentals")

  # The library has no dependencies, so the exported targets file can serve directly as the package config file.
  # Once a dependency appears, this has to become a FundamentalsConfig.cmake.in that calls `find_dependency`.
  install(
    EXPORT FundamentalsTargets
    FILE FundamentalsConfig.cmake
    NAMESPACE Fundamentals::
    DESTINATION "${FUNDAMENTALS_CMAKE_INSTALL_DIRECTORY}"
  )

  # Lets `find_package(Fundamentals 0.1)` reject incompatible versions. SameMajorVersion follows semantic
  # versioning. ARCH_INDEPENDENT means a 64-bit consumer can use a package installed from a 32-bit configuration.
  write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/FundamentalsConfigVersion.cmake"
    COMPATIBILITY SameMajorVersion
    ARCH_INDEPENDENT
  )

  install(
    FILES "${CMAKE_CURRENT_BINARY_DIR}/FundamentalsConfigVersion.cmake"
    DESTINATION "${FUNDAMENTALS_CMAKE_INSTALL_DIRECTORY}"
  )

  install(FILES LICENSE DESTINATION "${CMAKE_INSTALL_DATADIR}/licenses/Fundamentals")

endif()
