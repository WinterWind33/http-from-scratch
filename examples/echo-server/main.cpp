// Copyright (c) 2026 Andrea Ballestrazzi

// C++ STL
#include <cerrno>
#include <iostream>
#include <string_view>
#include <system_error>
#include <vector>

#ifdef _WIN32
#else
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#endif // _WIN32

#ifdef _WIN32
int main() {
    return 0;
}
#else

namespace {
void* get_in_addr(sockaddr_storage* const sa) {
    if (sa->ss_family == AF_INET) {
        return &(((struct sockaddr_in*)sa)->sin_addr);
    }
    return &(((struct sockaddr_in6*)sa)->sin6_addr);
}

void echo_client(const int clientSocket) {
    std::vector<std::byte> bytesIn{};
    bytesIn.resize(1500);

    for (auto bytesReceived{recv(clientSocket, bytesIn.data(), 1500, 0)}; bytesReceived > 0;
         bytesReceived = recv(clientSocket, bytesIn.data(), 1500, 0)) {
        for (ssize_t sentBytes{}; sentBytes < bytesReceived;) {
            const auto sr =
                send(clientSocket, bytesIn.data() + sentBytes, bytesReceived - sentBytes, 0);
            if (sr == -1) {
                break;
            }
            sentBytes += sr;
        }
    }

    close(clientSocket);
}

constexpr std::string_view TEST_HTML{
    "<html><title>Hello, world!</title><body>Polar bear</body></html>"};

} // namespace

int main() {
    constexpr addrinfo hints{
        .ai_flags = AI_PASSIVE,
        .ai_family = AF_UNSPEC,
        .ai_socktype = SOCK_STREAM,
    };
    addrinfo* outAddr{};

    if (const auto result{::getaddrinfo("127.0.0.1", "6789", &hints, &outAddr)}; result != 0) {
        throw std::system_error{result, std::system_category()};
    }

    // After getting the address info, we can bind to the first address
    int serverSocket{-1};
    for (addrinfo* info{outAddr}; info != nullptr; info = info->ai_next) {
        serverSocket = socket(info->ai_family, info->ai_socktype, info->ai_protocol);
        if (serverSocket == -1) {
            continue;
        }

        if (int result{bind(serverSocket, info->ai_addr, info->ai_addrlen)}; result == -1) {
            close(serverSocket);
            std::cout << "[ERROR] Could not bind with the selected socket.\n";
            std::cout << "\terror: " << std::system_error{errno, std::system_category()}.what();
            serverSocket = -1;
            continue;
        }

        break;
    }

    if (serverSocket == -1) {
        std::cout << "[FATAL] Could not find a valid addrinfo to work with.\n";
        return 1;
    }

    freeaddrinfo(outAddr);
    outAddr = nullptr;

    if (listen(serverSocket, 10) == -1) {
        std::cout << "[FATAL] Could not listen to the given port.\n";
        return 1;
    }

    std::cout << "[INFO] Server is up and running.\n";
    std::string ipv6Str{};
    ipv6Str.resize(INET6_ADDRSTRLEN, 0);

    sockaddr_storage clientAddr{};
    socklen_t sockLength{sizeof(clientAddr)};
    int clientSocket{accept(serverSocket, reinterpret_cast<sockaddr*>(&clientAddr), &sockLength)};
    if (clientSocket == -1) {
        std::cout << "[ERROR] Failed to accept a client.\n";
        return 1;
    }

    inet_ntop(clientAddr.ss_family, get_in_addr(&clientAddr), ipv6Str.data(), INET6_ADDRSTRLEN);
    std::cout << "[INFO] Got connection from " << ipv6Str << '\n';

    echo_client(clientSocket);

    close(serverSocket);

    return 0;
}
#endif // _WIN32
