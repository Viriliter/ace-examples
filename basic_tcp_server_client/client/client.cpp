#include "ace/SOCK_Connector.h"
#include "ace/SOCK_Stream.h"
#include "ace/INET_Addr.h"
#include <iostream>

int main() {
    ACE_INET_Addr addr(12345, "127.0.0.1");
    ACE_SOCK_Connector connector;
    ACE_SOCK_Stream stream;

    if (connector.connect(stream, addr) == -1) {
        std::cerr << "Connection failed\n";
        return 1;
    }

    const char* msg = "Hello ACE!";
    stream.send(msg, strlen(msg));
    std::cout << "Sent message: " << msg << std::endl;

    stream.close();
    return 0;
}
