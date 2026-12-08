add_library(walk_lib STATIC src/walk.cpp src/utils.cpp)
target_include_directories(walk_lib PUBLIC include)
target_compile_features(walk_lib PUBLIC cxx_std_20)
target_link_libraries(walk_lib PRIVATE cpp_weekly_warnings)

add_executable(walk_distribution src/main.cpp src/utils.cpp)
target_link_libraries(walk_distribution PRIVATE
    walk_lib cpp_weekly_warnings)

set_target_properties(walk_distribution PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

if(BUILD_TESTING)
    add_subdirectory(test)
endif()