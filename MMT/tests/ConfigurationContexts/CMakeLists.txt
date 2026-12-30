memoto_add_tests(ConfigurationContexts)

# Forms which inherit from another one need its source too
target_sources(TestGeneralizationConfiguration PRIVATE ${CMAKE_SOURCE_DIR}/ConfigurationContexts/RouteConfiguration.cpp)
target_sources(TestOwnershipConfiguration PRIVATE ${CMAKE_SOURCE_DIR}/ConfigurationContexts/RouteConfiguration.cpp)
target_sources(TestSaveFileConfiguration PRIVATE ${CMAKE_SOURCE_DIR}/ConfigurationContexts/I_FileDestinationConfiguration.cpp)
target_sources(TestPrintImageConfiguration PRIVATE ${CMAKE_SOURCE_DIR}/ConfigurationContexts/I_FileDestinationConfiguration.cpp)
