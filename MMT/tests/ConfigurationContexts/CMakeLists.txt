memoto_add_tests(ConfigurationContexts)

# Forms which inherit from another one need its source too
foreach(form Association Generalization Ownership Relation)
    target_sources(Test${form}Configuration PRIVATE ${CMAKE_SOURCE_DIR}/ConfigurationContexts/RouteConfiguration.cpp)
endforeach()
foreach(form Association Generalization Ownership)
    target_sources(Test${form}Configuration PRIVATE ${CMAKE_SOURCE_DIR}/ConfigurationContexts/RelationConfiguration.cpp)
endforeach()
target_sources(TestAssociationConfiguration PRIVATE ${CMAKE_SOURCE_DIR}/Model/RelationStyle.cpp)
target_sources(TestSaveFileConfiguration PRIVATE ${CMAKE_SOURCE_DIR}/ConfigurationContexts/I_FileDestinationConfiguration.cpp)
target_sources(TestExportConfiguration PRIVATE ${CMAKE_SOURCE_DIR}/ConfigurationContexts/I_FileDestinationConfiguration.cpp)
target_sources(TestLoadFileConfiguration PRIVATE ${CMAKE_SOURCE_DIR}/ConfigurationContexts/I_FileSourceConfiguration.cpp)
target_sources(TestImportConfiguration PRIVATE ${CMAKE_SOURCE_DIR}/ConfigurationContexts/I_FileSourceConfiguration.cpp)
