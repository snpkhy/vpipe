find_package(GTest REQUIRED)

add_executable(vpipe_tests
    test_smoke.cpp
    test_bounded_queue.cpp
    test_nms.cpp)

target_link_libraries(vpipe_tests PRIVATE vpipe_core vpipe GTest::gtest_main)
vpipe_enable_sanitizers(vpipe_tests)

include(GoogleTest)
gtest_discover_tests(vpipe_tests DISCOVERY_MODE PRE_TEST)
