#include "ace/SOCK_Acceptor.h"
#include "ace/SOCK_Stream.h"
#include "ace/INET_Addr.h"
#include <iostream>

int main() {
    ACE_INET_Addr addr(12345); // listen on port 12345
    ACE_SOCK_Acceptor acceptor(addr);
    ACE_SOCK_Stream stream;

    std::cout << "Server waiting for client...\n";
    acceptor.accept(stream);
    std::cout << "Client connected!\n";

    char buf[64];
    ssize_t recv_cnt = stream.recv(buf, sizeof(buf));
    buf[recv_cnt] = '\0';
    std::cout << "Received: " << buf << std::endl;

    stream.close();
    acceptor.close();
    return 0;
}
