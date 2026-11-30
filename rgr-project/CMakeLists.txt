cmake_minimum_required(VERSION 3.20)
project(RGR LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)
file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS include/*.h)

add_executable(rgr ${SOURCES} ${HEADERS})
target_include_directories(rgr PRIVATE include)
target_link_libraries(rgr PRIVATE Qt6::Core Qt6::Widgets)

add_custom_target(run-rgr
    COMMAND ${CMAKE_COMMAND} -E env "QT_QPA_PLATFORM=xcb" $<TARGET_FILE:rgr>
    DEPENDS rgr
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    USES_TERMINAL
)
