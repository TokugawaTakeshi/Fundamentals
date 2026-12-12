from conan import ConanFile
from conan.tools.build import check_min_cppstd
from conan.tools.files import copy
from conan.tools.layout import basic_layout
import os


# Conan 2 recipe for a header-only library.
#
# Usage:
#   conan create .                           → builds the package and puts it in the local Conan cache
#   conan upload fundamentals/0.1.0 -r <remote>  → publishes it to a remote (your own server, or ConanCenter via PR)
#
# A consumer adds `fundamentals/0.1.0` to its own `requires`. In CMake it then calls
# `find_package(Fundamentals REQUIRED)` and links to `Fundamentals::Fundamentals`, the same target name as when the
# library comes from `FetchContent` or a plain CMake install.
class FundamentalsConan(ConanFile):

    # ─── Metadata (the counterpart of package.json / .csproj) ────────────────────────────────────────────────────────
    name = "fundamentals"         # Conan package names must be lowercase
    version = "0.1.0"             # Keep in sync with `project(VERSION …)` in CMakeLists.txt
    description = "Fundamental constants and enumerations"
    license = "MIT"
    author = "Takeshi Tokugawa <tokugawa.takesi@gmail.com>"
    url = "https://github.com/TokugawaTakeshi/Fundamental_constants-ECMAScript"
    homepage = "https://github.com/TokugawaTakeshi/Fundamental_constants-ECMAScript"
    topics = ("constants", "enumerations", "http", "date-time", "header-only")

    # ─── Package kind ─────────────────────────────────────────────────────────────────────────────────────────────────
    # "header-library" tells Conan that consumers need only the include directory: no libraries to link, no binaries.
    package_type = "header-library"

    # The settings are declared so that `validate()` can see the consumer's compiler and C++ standard. `package_id()`
    # clears them, so a single package serves every compiler, OS, and build type.
    settings = "os", "arch", "compiler", "build_type"

    # The files copied into the recipe, i.e. what the package is created from.
    exports_sources = "include/*", "LICENSE"

    # Nothing is compiled, so there is no reason to copy the sources into a separate build directory.
    no_copy_source = True

    MINIMAL_CPP_STANDARD = "17"

    def layout(self):
        basic_layout(self, src_folder=".")

    def package_id(self):
        # Header-only: the package contents do not depend on compiler, OS, architecture, or build type.
        self.info.clear()

    def validate(self):
        # Fails early, with a clear message, if the consumer compiles with C++14 or older.
        check_min_cppstd(self, self.MINIMAL_CPP_STANDARD)

    def package(self):
        copy(
            self,
            pattern="*.hpp",
            src=os.path.join(self.source_folder, "include"),
            dst=os.path.join(self.package_folder, "include")
        )
        copy(
            self,
            pattern="LICENSE",
            src=self.source_folder,
            dst=os.path.join(self.package_folder, "licenses")
        )

    def package_info(self):
        # No compiled libraries and no executables in this package.
        self.cpp_info.bindirs = []
        self.cpp_info.libdirs = []

        # Conan's CMakeDeps generator creates the config file for consumers. These two properties make that file
        # match what our own CMake install produces: `find_package(Fundamentals)` and `Fundamentals::Fundamentals`.
        # Without them the names would be derived from the lowercase package name ("fundamentals::fundamentals").
        self.cpp_info.set_property("cmake_file_name", "Fundamentals")
        self.cpp_info.set_property("cmake_target_name", "Fundamentals::Fundamentals")
