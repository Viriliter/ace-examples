set(IDL_FILE Hello.idl)

set(GENERATED_SOURCES
    ${CMAKE_CURRENT_BINARY_DIR}/HelloC.cpp
    ${CMAKE_CURRENT_BINARY_DIR}/HelloS.cpp
)
set(GENERATED_HEADERS
    ${CMAKE_CURRENT_BINARY_DIR}/HelloC.h
    ${CMAKE_CURRENT_BINARY_DIR}/HelloS.h
)

# Generate stubs & skeletons using tao_idl
add_custom_command(
    OUTPUT ${GENERATED_SOURCES} ${GENERATED_HEADERS}
    COMMAND ${TAO_IDL_EXECUTABLE} -o ${CMAKE_CURRENT_BINARY_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/${IDL_FILE}
    DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/${IDL_FILE}
    COMMENT "Generating stubs/skeletons from ${IDL_FILE}"
    BYPRODUCTS ${GENERATED_SOURCES} ${GENERATED_HEADERS}
)

add_library(hello_idl_tao_multicast SHARED ${GENERATED_SOURCES})

target_include_directories(hello_idl_tao_multicast PUBLIC ${CMAKE_CURRENT_BINARY_DIR} ${ACE_ROOT} ${ACE_ROOT}/ace ${TAO_ROOT})
target_link_libraries(hello_idl_tao_multicast PUBLIC ACE::ACE ACE::TAO ACE::TAO_PortableServer)
