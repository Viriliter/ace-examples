# Add executable
add_executable(tcp_client client.cpp)

# Link with ACE library
target_link_libraries(tcp_client 
    ACE::ACE
    pthread  # ACE often requires pthread on Linux
)

# Set compiler flags for better debugging and warnings
target_compile_options(tcp_client PRIVATE
    -Wall
    -Wextra
    -g
)

# Installation (optional)
install(TARGETS tcp_client
    RUNTIME DESTINATION bin
    COMPONENT examples
)

# Add a custom target to run the example
add_custom_target(run_basic_tcp_client
    COMMAND tcp_client
    DEPENDS tcp_client
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Running tcp client"
)