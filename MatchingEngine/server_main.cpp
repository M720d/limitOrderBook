#include <iostream>
#include "TCPServer.h"

int main(int argc, char* argv[])
{
    int port = 9001;
    if (argc > 1)
        port = std::stoi(argv[1]);

    try
    {
        TCPServer server(port);
        server.Run();
    }
    catch (const std::exception& e)
    {
        std::cerr << "[LOB] Fatal: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
