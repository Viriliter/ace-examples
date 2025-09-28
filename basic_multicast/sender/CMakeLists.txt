# Add executable
add_executable(multicast_sender sender.cpp)

# Link with ACE library
target_link_libraries(multicast_sender 
    ACE::ACE
    pthread  # ACE often requires pthread on Linux
)

# Set compiler flags for better debugging and warnings
target_compile_options(multicast_sender PRIVATE
    -Wall
    -Wextra
    -g
)

# Installation (optional)
install(TARGETS multicast_sender
    RUNTIME DESTINATION bin
    COMPONENT examples
)

# Add a custom target to run the example
add_custom_target(run_basic_multicast_sender
    COMMAND multicast_sender
    DEPENDS multicast_sender
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Running multicast sender"
)