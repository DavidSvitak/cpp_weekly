add_library(ttt_lib STATIC src/ttt.cpp src/board.cpp)
target_include_directories(ttt_lib PUBLIC include)
target_compile_features(ttt_lib PUBLIC cxx_std_20)
target_link_libraries(ttt_lib PRIVATE cpp_weekly_warnings)

add_executable(ttt_best_move src/main.cpp)
target_link_libraries(ttt_best_move PRIVATE 
    ttt_lib cpp_weekly_warnings)
set_target_properties(ttt_best_move PROPERTIES 
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

if(BUILD_TESTING)
    add_subdirectory(test)
endif()
