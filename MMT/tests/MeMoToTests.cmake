set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Gui Widgets LinguistTools Svg Test)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Gui Widgets LinguistTools Network WebSockets Svg Test)

set(MEMOTO_TESTS_QT_LIBRARIES
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Network
    Qt${QT_VERSION_MAJOR}::WebSockets
    Qt${QT_VERSION_MAJOR}::Svg
    Qt${QT_VERSION_MAJOR}::Test
)

# Creates one test executable per Test*.h header found in the calling folder
#
# product_folder: folder of the product sources under test, relative to the root ("." for the root itself)
# WITH_PRODUCT:   tests which cannot reasonably be isolated (the class under test inherits from
#                 several concrete classes). They link with the real product instead of stubs.
#                 A symbol defined by the test itself still replaces the one of the product.
function(memoto_add_tests product_folder)
    cmake_parse_arguments(ARG "" "" "WITH_PRODUCT" ${ARGN})

    file(GLOB headers "*.h")

    foreach(test ${ARG_WITH_PRODUCT})
        if(NOT EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${test}.h)
            message(FATAL_ERROR "${test} is listed in WITH_PRODUCT, but there is no ${test}.h")
        endif()
    endforeach()

    # Automatically search the product source under test and fake sources besides that
    foreach(header ${headers})
        get_filename_component(executable_name "${header}" NAME_WE)

        # Deduces source under test from test file name automatically
        # The test file name shall follow the following template:
        # -> If, for instance one wants to test file.cpp, then the test header shall be named Testfile.h
        string(REGEX REPLACE "^Test" "" source_under_test ${executable_name}.cpp)
        set(absolute_source_under_test ${CMAKE_SOURCE_DIR}/${product_folder}/${source_under_test})

        if(${executable_name} IN_LIST ARG_WITH_PRODUCT)
            # The source under test comes with the product library
            set(absolute_source_under_test "")
            set(product_library memoto_product)
        else()
            set(product_library "")
            if(NOT EXISTS ${absolute_source_under_test})
                # Header only class
                set(absolute_source_under_test "")
            endif()
        endif()

        add_executable(
            ${executable_name}
            ${header} ${executable_name}.cpp ${absolute_source_under_test}
        )
        add_test(${executable_name} ${executable_name})

        target_include_directories(${executable_name} PRIVATE ${CMAKE_SOURCE_DIR})

        target_link_libraries(${executable_name}
          PRIVATE
            ${product_library}
            ${MEMOTO_TESTS_QT_LIBRARIES}
        )

        if(QT_VERSION_MAJOR EQUAL 6)
          qt_finalize_executable(${executable_name})
        endif()

    endforeach()
endfunction()
