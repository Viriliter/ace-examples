#include "ace/INET_Addr.h"
#include "ace/SOCK_Dgram.h"
#include <iostream>

int main() {
    const char* multicast_addr = "239.255.0.1";
    u_short port = 30007;

    ACE_INET_Addr dest_addr(port, multicast_addr);

    ACE_INET_Addr local_addr((u_short)0);
    ACE_SOCK_Dgram dgram(local_addr);

    const char* message = "Hello from ACE multicast!";
    ssize_t sent = dgram.send(message, strlen(message), dest_addr);

    if (sent == -1)
        std::cerr << "Failed to send message\n";
    else
        std::cout << "Sent multicast message: " << message << std::endl;

    dgram.close();
    return 0;
}
