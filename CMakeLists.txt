cmake_minimum_required(VERSION 4.1)
project(${PACKAGE_NAME} CXX)

file(GLOB SRC_FILES "src/*.cpp")
add_library(${PACKAGE_NAME} ${SRC_FILES})
find_package(i_spi REQUIRED)
find_package(i_flash REQUIRED)

target_include_directories(${PACKAGE_NAME} PUBLIC include)
target_link_libraries(${PACKAGE_NAME}
    i_spi::i_spi
    i_flash::i_flash
)

file(GLOB HEADER_FILES "include/ne/*.h")
foreach(HEADER_FILE ${HEADER_FILES})
    file(RELATIVE_PATH HEADER_FILE_RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} ${HEADER_FILE})
    list(APPEND HEADER_FILES_RELATIVE ${HEADER_FILE_RELATIVE})
endforeach()
set_target_properties(${PACKAGE_NAME} PROPERTIES PUBLIC_HEADER "${HEADER_FILES_RELATIVE}")

install(TARGETS ${PACKAGE_NAME} PUBLIC_HEADER DESTINATION "include/ne")

if(NOT BUILD_TESTING STREQUAL OFF)
    add_subdirectory(test)
endif()