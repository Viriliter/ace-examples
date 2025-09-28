#include "ace/INET_Addr.h"
#include "ace/SOCK_Dgram_Mcast.h"
#include <iostream>

int main() {
    // Multicast group and port
    const char* multicast_addr = "239.255.0.1";  // IPv4 multicast range
    u_short port = 30007;

    // Set up multicast socket
    ACE_INET_Addr listen_addr(port, multicast_addr);
    ACE_SOCK_Dgram_Mcast dgram;
    std::cout << "addr:" << multicast_addr << " port:" << port << std::endl;

    if (dgram.join(listen_addr, 1, "eth0") == -1) {
        std::cerr << "Failed to join multicast group\n";
        return 1;
    }

    std::cout << "Listening for multicast on " 
              << multicast_addr << ":" << port << "...\n";

    char buffer[1024];
    ACE_INET_Addr from_addr;

    while (true) {
        ssize_t recv_cnt = dgram.recv(buffer, sizeof(buffer), from_addr);
        if (recv_cnt > 0) {
            buffer[recv_cnt] = '\0';
            std::cout << "Received from " 
                      << from_addr.get_host_addr() << ": "
                      << buffer << std::endl;
        }
    }

    dgram.leave(listen_addr, multicast_addr);
    dgram.close();
    return 0;
}
