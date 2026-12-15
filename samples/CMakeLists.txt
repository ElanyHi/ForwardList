add_executable(sample_list sample_list.cpp)

target_include_directories(sample_list PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)