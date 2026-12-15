add_executable(tests test_main.cpp test_forward_list.cpp)

target_include_directories(tests PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/gtest
    ${CMAKE_SOURCE_DIR}
)

target_link_libraries(tests PRIVATE gtest)