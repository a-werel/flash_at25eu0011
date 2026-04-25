cmake_minimum_required(VERSION 4.1)
project(test CXX)

enable_testing()
include(GoogleTest)

find_package(GTest REQUIRED CONFIG)
find_package(i_spi REQUIRED)
find_package(i_flash REQUIRED)

file(GLOB SRC_FILES "src/*.cpp")
add_executable(test ${SRC_FILES})
target_link_libraries(test GTest::gtest GTest::gtest_main ${PACKAGE_NAME})
target_link_libraries(${PACKAGE_NAME}
    i_spi::i_spi
    i_flash::i_flash
)
gtest_discover_tests(test)