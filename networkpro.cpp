#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>

using namespace std;

int main() {
    int raw_socket = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (raw_socket < 0) {
        cerr << "Error: Cannot create socket. Run with root privileges.\n";
        return 1;
    }

    unsigned char buffer[65536];
    cout << "Listening for TCP packets...\n";

    while (true) {
        int data_size = recvfrom(raw_socket, buffer, 65536, 0, NULL, NULL);
        if (data_size < 0) {
            cerr << "Error receiving packet.\n";
            return 1;
        }
        cout << "Packet captured! Size: " << data_size << " bytes.\n";
    }

    close(raw_socket);
    return 0;
}