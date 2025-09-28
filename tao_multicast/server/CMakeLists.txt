# Add executable
add_executable(tao_multicast_server server.cpp)

target_include_directories(tao_multicast_server PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR}/../idl ${ACE_ROOT} ${ACE_ROOT}/ace ${TAO_ROOT} ${TAO_ROOT}/orbsvcs)

target_link_libraries(tao_multicast_server PUBLIC ACE::ACE ACE::TAO ACE::TAO_PortableServer ACE::TAO_CosNaming hello_idl_tao_multicast)

# Set compiler flags for better debugging and warnings
target_compile_options(tao_multicast_server PRIVATE
    -Wall
    -Wextra
    -g
)

# Add a custom target to run the example
add_custom_target(run_basic_tao_multicast_server
    COMMAND tao_multicast_server
    DEPENDS tao_multicast_server
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Running tao multicast server"
)