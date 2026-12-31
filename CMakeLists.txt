cmake_minimum_required(VERSION 3.30)
project(Lab1_3sem LANGUAGES CXX)

find_package(Qt6 6.11 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(Lab1_3sem
    WIN32 MACOSX_BUNDLE
    main.cpp
    include/BinaryTree.h
    include/UnqPtr.h
    include/ISet.h
    include/MutableSet.h
    mainwindow.h
    mainwindow.ui
    mainwindow.cpp
)

target_link_libraries(Lab1_3sem
    PRIVATE
        Qt::Core
        Qt::Widgets
)

enable_testing()

find_package(Qt6 6.11 REQUIRED COMPONENTS Test)

qt_add_executable(testBinaryTree
    tests/TestBinaryTree.cpp
)

target_link_libraries(testBinaryTree
    PRIVATE
        Qt6::Core
        Qt6::Test
)

add_test(NAME testBinaryTree COMMAND testBinaryTree)

qt_add_executable(testMutableSet
    tests/TestMutableSet.cpp
)

target_link_libraries(testMutableSet
    PRIVATE
        Qt6::Core
        Qt6::Test
)

add_test(NAME testMutableSet COMMAND testMutableSet)

qt_add_executable(testBenchmark
    tests/Benchmark.cpp
)

target_link_libraries(testBenchmark
    PRIVATE
        Qt6::Core
        Qt6::Test
)

add_test(NAME testBenchmark COMMAND testBenchmark)

install(TARGETS Lab1_3sem
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Lab1_3sem
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
