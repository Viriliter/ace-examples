# Add executable
add_executable(tcp_server server.cpp)

# Link with ACE library
target_link_libraries(tcp_server 
    ACE::ACE
    pthread  # ACE often requires pthread on Linux
)

# Set compiler flags for better debugging and warnings
target_compile_options(tcp_server PRIVATE
    -Wall
    -Wextra
    -g
)

# Installation (optional)
install(TARGETS tcp_server
    RUNTIME DESTINATION bin
    COMPONENT examples
)

# Add a custom target to run the example
add_custom_target(run_basic_tcp_server
    COMMAND tcp_server
    DEPENDS tcp_server
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Running tcp server"
)