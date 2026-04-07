#include "TCPServer.h"

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <cstring>
#include <format>

TCPServer::TCPServer(int port) : port_(port)
{
    server_fd_ = ::socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd_ < 0)
        throw std::runtime_error("socket() failed");

    int opt = 1;
    ::setsockopt(server_fd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family      = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port        = htons(port_);

    if (::bind(server_fd_, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0)
        throw std::runtime_error("bind() failed");

    if (::listen(server_fd_, 5) < 0)
        throw std::runtime_error("listen() failed");
}

TCPServer::~TCPServer()
{
    if (server_fd_ >= 0)
        ::close(server_fd_);
}

void TCPServer::Run()
{
    std::cout << "[LOB] TCP server listening on port " << port_ << "\n";
    std::cout << "[LOB] Waiting for client...\n\n";

    while (true)
    {
        sockaddr_in client_addr{};
        socklen_t   client_len = sizeof(client_addr);

        int client_fd = ::accept(server_fd_,
                                 reinterpret_cast<sockaddr*>(&client_addr),
                                 &client_len);
        if (client_fd < 0)
        {
            std::cerr << "[LOB] accept() failed, retrying...\n";
            continue;
        }

        char ip[INET_ADDRSTRLEN];
        ::inet_ntop(AF_INET, &client_addr.sin_addr, ip, sizeof(ip));
        std::cout << "[LOB] Client connected: " << ip << "\n";

        HandleClient(client_fd);

        ::close(client_fd);
        std::cout << "[LOB] Client disconnected.\n\n";
    }
}

void TCPServer::HandleClient(int client_fd)
{
    OrderBook book;

    // Send welcome banner
    const std::string banner =
        "==============================================\n"
        "  Limit Order Book — Electronic Trading Engine\n"
        "==============================================\n"
        "Commands:\n"
        "  ADD <GTC|FAK> <BUY|SELL> <price> <qty> <id>\n"
        "  CANCEL <order_id>\n"
        "  MODIFY <order_id> <BUY|SELL> <price> <qty>\n"
        "  QUIT\n"
        "==============================================\n\n";

    ::send(client_fd, banner.c_str(), banner.size(), 0);

    std::string buffer;

    while (true)
    {
        char chunk[256];
        ssize_t n = ::recv(client_fd, chunk, sizeof(chunk) - 1, 0);

        if (n <= 0)
            break;

        chunk[n] = '\0';
        buffer += chunk;

        // Process all complete lines
        size_t pos;
        while ((pos = buffer.find('\n')) != std::string::npos)
        {
            std::string line = buffer.substr(0, pos);
            buffer.erase(0, pos + 1);

            // Strip carriage return (for telnet/Windows clients)
            if (!line.empty() && line.back() == '\r')
                line.pop_back();

            if (line.empty())
                continue;

            if (line == "QUIT")
            {
                ::send(client_fd, "BYE\n", 4, 0);
                return;
            }

            std::string response = ProcessCommand(line, book);
            response += '\n';
            ::send(client_fd, response.c_str(), response.size(), 0);
        }
    }
}

std::string TCPServer::ProcessCommand(const std::string& line, OrderBook& book)
{
    std::istringstream ss(line);
    std::string cmd;
    ss >> cmd;

    try
    {
        if (cmd == "ADD")
        {
            std::string type_str, side_str;
            Price    price;
            Quantity qty;
            OrderId  id;

            ss >> type_str >> side_str >> price >> qty >> id;
            if (ss.fail())
                return "ERR usage: ADD <GTC|FAK> <BUY|SELL> <price> <qty> <id>";

            auto order = std::make_shared<Order>(
                ParseOrderType(type_str),
                id,
                ParseSide(side_str),
                price,
                qty);

            auto trades = book.AddOrder(order);

            if (trades.empty())
                return "OK order resting in book";

            // Format all resulting trades
            std::string out;
            for (const auto& t : trades)
            {
                const auto& b = t.GetBidsTrade();
                const auto& a = t.GetAsksTrade();
                out += std::format("TRADE bid={}@{}x{} ask={}@{}x{}\n",
                                   b.orderId_, b.price_, b.quantity_,
                                   a.orderId_, a.price_, a.quantity_);
            }
            if (!out.empty() && out.back() == '\n')
                out.pop_back();
            return out;
        }

        if (cmd == "CANCEL")
        {
            OrderId id;
            ss >> id;
            if (ss.fail())
                return "ERR usage: CANCEL <order_id>";

            book.CancelOrder(id);
            return "OK order cancelled";
        }

        if (cmd == "MODIFY")
        {
            OrderId  id;
            std::string side_str;
            Price    price;
            Quantity qty;

            ss >> id >> side_str >> price >> qty;
            if (ss.fail())
                return "ERR usage: MODIFY <order_id> <BUY|SELL> <price> <qty>";

            auto trades = book.ModifyOrder(OrderModify(id, ParseSide(side_str), price, qty));

            if (trades.empty())
                return "OK order modified";

            std::string out;
            for (const auto& t : trades)
            {
                const auto& b = t.GetBidsTrade();
                const auto& a = t.GetAsksTrade();
                out += std::format("TRADE bid={}@{}x{} ask={}@{}x{}\n",
                                   b.orderId_, b.price_, b.quantity_,
                                   a.orderId_, a.price_, a.quantity_);
            }
            if (!out.empty() && out.back() == '\n')
                out.pop_back();
            return out;
        }

        return "ERR unknown command: " + cmd;
    }
    catch (const std::exception& e)
    {
        return std::string("ERR ") + e.what();
    }
}

OrderType TCPServer::ParseOrderType(const std::string& s) const
{
    if (s == "GTC") return OrderType::GoodTillCancel;
    if (s == "FAK") return OrderType::FillAndKill;
    throw std::invalid_argument("unknown order type: " + s);
}

Side TCPServer::ParseSide(const std::string& s) const
{
    if (s == "BUY")  return Side::Buy;
    if (s == "SELL") return Side::Sell;
    throw std::invalid_argument("unknown side: " + s);
}
