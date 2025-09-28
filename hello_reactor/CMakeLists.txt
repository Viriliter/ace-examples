# Hello Reactor Example
project(hello_reactor_example)

# Add executable
add_executable(hello_reactor main.cpp)

# Link with ACE library
target_link_libraries(hello_reactor 
    ACE::ACE
    pthread  # ACE often requires pthread on Linux
)

# Set compiler flags for better debugging and warnings
target_compile_options(hello_reactor PRIVATE
    -Wall
    -Wextra
    -g
)

# Installation (optional)
install(TARGETS hello_reactor
    RUNTIME DESTINATION bin
    COMPONENT examples
)

# Add a custom target to run the example
add_custom_target(run_hello_reactor
    COMMAND hello_reactor
    DEPENDS hello_reactor
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Running hello_reactor example"
)