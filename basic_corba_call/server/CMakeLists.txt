# Add executable
add_executable(corba_server server.cpp)

target_include_directories(corba_server PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR}/../idl ${ACE_ROOT} ${ACE_ROOT}/ace ${TAO_ROOT})

target_link_libraries(corba_server PUBLIC ACE::ACE ACE::TAO ACE::TAO_PortableServer hello_idl)

# Set compiler flags for better debugging and warnings
target_compile_options(corba_server PRIVATE
    -Wall
    -Wextra
    -g
)

# Add a custom target to run the example
add_custom_target(run_basic_corba_server
    COMMAND corba_server
    DEPENDS corba_server
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Running corba server"
)