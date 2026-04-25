from conan import ConanFile
from conan.tools.cmake import CMakeToolchain, CMake, cmake_layout, CMakeDeps
from conan.tools.build import check_min_cppstd

class packageRecipe(ConanFile):
    name = "FlashAt25u"
    version = "1.0.0"

    license = "Software only for internal use @ noEmbedded"
    author = "Name Surname, name.surname@noembedded.com"
    description = "Package description."
    topics = ("tag0", "tag1")

    package_type = "library"
    settings = "os", "compiler", "build_type", "arch"
    options = {"shared": [False]}
    default_options = {"shared": False}
    generators = "CMakeToolchain", "CMakeDeps"
    exports_sources = "CMakeLists.txt", "src/*", "include/*", "test/*"

    def validate(self):
        check_min_cppstd(self, 14)
    
    def requirements(self):
        if not self.conf.get("tools.build:skip_test", default=False):
            self.test_requires("gtest/1.16.0")
        self.requires("i_flash/[~1]")
        self.requires("i_spi/[~1]")

    def layout(self):
        cmake_layout(self)

    def build(self):
        cmake = CMake(self)
        cmake.configure(variables={"PACKAGE_NAME" : self.name})
        cmake.build()
        if not self.conf.get("tools.build:skip_test", default=False):
            cmake.ctest(cli_args=["--test-dir test"])

    def package(self):
        cmake = CMake(self)
        cmake.install()

    def package_info(self):
        self.cpp_info.libs = [self.name]