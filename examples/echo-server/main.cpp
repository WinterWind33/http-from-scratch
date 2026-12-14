// Copyright (c) 2026 Andrea Ballestrazzi

// C++ STL
#include <iostream>
#include <system_error>

#ifdef _WIN32
#else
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
    int socketDescriptor{-1};
    for (addrinfo* info{outAddr}; info != nullptr; info = info->ai_next) {
        socketDescriptor = socket(info->ai_family, info->ai_socktype, info->ai_protocol);
        if (socketDescriptor == -1) {
            continue;
        }

        if (int result{bind(socketDescriptor, info->ai_addr, info->ai_addrlen)}; result == 1) {
            close(socketDescriptor);
            std::cout << "[ERROR] Could not bind with the selected socket.\n";
            continue;
        }

        break;
    }

    if (socketDescriptor == -1) {
        std::cout << "[FATAL] Could not find a valid addrinfo to work with.\n";
        return 1;
    }

    freeaddrinfo(outAddr);
    outAddr = nullptr;

    if (listen(socketDescriptor, 10) == -1) {
        std::cout << "[FATAL] Could not listen to the given port.\n";
    }

    std::cout << "[INFO] Server is up and running.\n";

    return 0;
}
#endif // _WIN32
