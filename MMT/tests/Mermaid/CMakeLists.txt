memoto_add_tests(Mermaid)

# Linked to the models only, to be sure that diagrams can be exported without any graphics
file(GLOB MERMAID_TESTS "*.h")
foreach(test ${MERMAID_TESTS})
    get_filename_component(test_name ${test} NAME_WE)
    target_link_libraries(${test_name} PRIVATE memoto_model)
endforeach()
foreach(test_name TestClassMermaidExporter TestStateMermaidExporter)
    target_sources(${test_name} PRIVATE ${CMAKE_SOURCE_DIR}/Mermaid/I_MermaidExporter.cpp)
endforeach()
