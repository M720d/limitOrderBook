#pragma once

#include <string>
#include "Orderbook.h"

// Listens on a TCP port and accepts order commands from any client.
// Protocol is newline-delimited plain text — easy to test with netcat or telnet.
//
// Commands:
//   ADD <GTC|FAK> <BUY|SELL> <price> <qty> <order_id>
//   CANCEL <order_id>
//   MODIFY <order_id> <BUY|SELL> <price> <qty>
//
// Responses:
//   OK
//   TRADE bid=<id>@<price>x<qty> ask=<id>@<price>x<qty>
//   ERR <reason>

class TCPServer
{
public:
    explicit TCPServer(int port = 9001);
    ~TCPServer();

    // Blocks forever, accepting one client at a time.
    void Run();

private:
    int port_;
    int server_fd_{ -1 };

    void HandleClient(int client_fd);
    std::string ProcessCommand(const std::string& line, OrderBook& book);

    OrderType  ParseOrderType(const std::string& s) const;
    Side       ParseSide(const std::string& s) const;
};
