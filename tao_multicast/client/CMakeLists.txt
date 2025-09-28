# Add executable
add_executable(tao_multicast_client client.cpp)

target_include_directories(tao_multicast_client PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR}/../idl ${ACE_ROOT} ${ACE_ROOT}/ace ${TAO_ROOT} ${TAO_ROOT}/orbsvcs)

target_link_libraries(tao_multicast_client PUBLIC ACE::ACE ACE::TAO ACE::TAO_CosNaming hello_idl_tao_multicast)

# Set compiler flags for better debugging and warnings
target_compile_options(tao_multicast_client PRIVATE
    -Wall
    -Wextra
    -g
)

# Add a custom target to run the example
add_custom_target(run_basic_tao_multicast_client
    COMMAND tao_multicast_client
    DEPENDS tao_multicast_client
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Running tao multicast client"
)