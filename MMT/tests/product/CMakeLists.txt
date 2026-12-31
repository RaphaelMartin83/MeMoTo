# The whole product but its main, for the tests declared WITH_PRODUCT
set(PRODUCT_SOURCES ${PROJECT_SOURCES})
list(REMOVE_ITEM PRODUCT_SOURCES main.cpp ${TS_FILES})
list(TRANSFORM PRODUCT_SOURCES PREPEND ${CMAKE_SOURCE_DIR}/ REGEX "^[^/]+$")

add_library(memoto_product STATIC ${PRODUCT_SOURCES})

target_compile_definitions(memoto_product PRIVATE MEMOTO_VERSION_FULL="${MEMOTO_VERSION_FULL}")

target_include_directories(memoto_product PUBLIC ${CMAKE_SOURCE_DIR})

target_link_libraries(memoto_product PUBLIC ${MEMOTO_TESTS_QT_LIBRARIES})
