# Add executable
add_executable(corba_naming_client client.cpp)

target_include_directories(corba_naming_client PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR}/../idl ${ACE_ROOT} ${ACE_ROOT}/ace ${TAO_ROOT} ${TAO_ROOT}/orbsvcs)

target_link_libraries(corba_naming_client PUBLIC ACE::ACE ACE::TAO ACE::TAO_CosNaming hello_idl_naming)

# Set compiler flags for better debugging and warnings
target_compile_options(corba_naming_client PRIVATE
    -Wall
    -Wextra
    -g
)

# Add a custom target to run the example
add_custom_target(run_basic_corba_naming_client
    COMMAND corba_naming_client
    DEPENDS corba_naming_client
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Running corba naming client"
)