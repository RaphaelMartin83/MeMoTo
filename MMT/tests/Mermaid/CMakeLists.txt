# Linked to the models only, to be sure that diagrams can be exported and imported without any graphics
file(GLOB MERMAID_SOURCES ${CMAKE_SOURCE_DIR}/Mermaid/*.cpp)
add_library(memoto_mermaid STATIC ${MERMAID_SOURCES})
target_link_libraries(memoto_mermaid PUBLIC memoto_model)

memoto_add_tests(Mermaid)

# The importers and the exporters inherit from each other, and what is exported has to be imported the same way
file(GLOB MERMAID_TESTS "*.h")
foreach(test ${MERMAID_TESTS})
    get_filename_component(test_name ${test} NAME_WE)
    target_link_libraries(${test_name} PRIVATE memoto_mermaid)
endforeach()
