# Add executable
add_executable(multicast_listener listener.cpp)

# Link with ACE library
target_link_libraries(multicast_listener 
    ACE::ACE
    pthread  # ACE often requires pthread on Linux
)

# Set compiler flags for better debugging and warnings
target_compile_options(multicast_listener PRIVATE
    -Wall
    -Wextra
    -g
)

# Installation (optional)
install(TARGETS multicast_listener
    RUNTIME DESTINATION bin
    COMPONENT examples
)

# Add a custom target to run the example
add_custom_target(run_basic_multicast_listener
    COMMAND multicast_listener
    DEPENDS multicast_listener
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Running multicast listener"
)