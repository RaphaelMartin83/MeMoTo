# Linked to Qt Core only, to be sure that diagrams can be handled without any graphics
file(GLOB MODEL_SOURCES ${CMAKE_SOURCE_DIR}/Model/*.cpp)
add_library(memoto_model STATIC ${MODEL_SOURCES})
target_include_directories(memoto_model PUBLIC ${CMAKE_SOURCE_DIR})
target_link_libraries(memoto_model PUBLIC Qt${QT_VERSION_MAJOR}::Core)

memoto_add_tests(Model)

# The models inherit from each other
file(GLOB MODEL_TESTS "*.h")
foreach(test ${MODEL_TESTS})
    get_filename_component(test_name ${test} NAME_WE)
    target_link_libraries(${test_name} PRIVATE memoto_model)
endforeach()
