# Add executable
add_executable(corba_client client.cpp)

target_include_directories(corba_client PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR}/../idl ${ACE_ROOT} ${ACE_ROOT}/ace ${TAO_ROOT})

target_link_libraries(corba_client PUBLIC ACE::ACE ACE::TAO hello_idl)

# Set compiler flags for better debugging and warnings
target_compile_options(corba_client PRIVATE
    -Wall
    -Wextra
    -g
)

# Add a custom target to run the example
add_custom_target(run_basic_corba_client
    COMMAND corba_client
    DEPENDS corba_client
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Running corba client"
)