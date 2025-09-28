set(IDL_FILE Hello.idl)

set(GENERATED_SOURCES
    ${CMAKE_CURRENT_BINARY_DIR}/HelloC.cpp
    ${CMAKE_CURRENT_BINARY_DIR}/HelloS.cpp
)
set(GENERATED_HEADERS
    ${CMAKE_CURRENT_BINARY_DIR}/HelloC.h
    ${CMAKE_CURRENT_BINARY_DIR}/HelloS.h
)

# Find tao_idl
find_program(TAO_IDL_EXECUTABLE tao_idl
    HINTS ${ACE_ROOT}/bin ${TAO_ROOT}/bin
)

if(NOT TAO_IDL_EXECUTABLE)
    message(FATAL_ERROR "tao_idl not found. Please ensure ACE_ROOT/TAO_ROOT is set.")
endif()

# Generate stubs & skeletons using tao_idl
add_custom_command(
    OUTPUT HelloC.cpp HelloC.h HelloS.cpp HelloS.h
    COMMAND ${TAO_IDL_EXECUTABLE} -o ${CMAKE_CURRENT_BINARY_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/${IDL_FILE}
    DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/${IDL_FILE}
    COMMENT "Generating stubs/skeletons from ${IDL_FILE}"
    BYPRODUCTS ${GENERATED_SOURCES} ${GENERATED_HEADERS}
)

add_library(hello_idl SHARED ${GENERATED_SOURCES})

target_include_directories(hello_idl PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ${ACE_ROOT} ${ACE_ROOT}/ace ${TAO_ROOT})
target_link_libraries(hello_idl PUBLIC ACE::ACE ACE::TAO ACE::TAO_PortableServer)
