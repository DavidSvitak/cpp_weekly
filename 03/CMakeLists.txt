add_library(task_lib STATIC
    src/tasks.cpp
)

target_include_directories(task_lib PUBLIC include)
target_compile_features(task_lib PUBLIC cxx_std_20)
target_link_libraries(task_lib PRIVATE cpp_weekly_warnings)

add_executable(task_rank
    src/main.cpp
)

target_link_libraries(task_rank PRIVATE
    task_lib
    cpp_weekly_warnings
)

set_target_properties(task_rank PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)

if(BUILD_TESTING)
    add_subdirectory(test)
endif()