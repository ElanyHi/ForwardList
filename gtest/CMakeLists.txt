add_library(gtest STATIC gtest-all.cc gtest.h)

target_compile_definitions(gtest PUBLIC
    GTEST_USE_OWN_TR1_TUPLE=1
)

target_include_directories(gtest PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}
)