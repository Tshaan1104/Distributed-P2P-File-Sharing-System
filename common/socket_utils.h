#pragma once
#include "network.h"
#include <iostream>
#include <string>
#ifdef _WIN32
#include <winsock2.h>
using Socket = SOCKET;
constexpr Socket invalid = INVALID_SOCKET;
inline bool startNetwork(){ WSADATA w; return WSAStartup(MAKEWORD(2,2), &w)==0; }
inline void closeSocket(Socket s){ closesocket(s); }
inline bool interrupted(){ return WSAGetLastError()==WSAEINTR; }
#else
#include <arpa/inet.h>
#include <unistd.h>
#include <cerrno>
#include <csignal>
using Socket = int;
constexpr Socket invalid = -1;
inline bool startNetwork(){ std::signal(SIGPIPE, SIG_IGN); return true; }
inline void closeSocket(Socket s){ close(s); }
inline bool interrupted(){ return errno==EINTR; }
#endif

inline sockaddr_in trackerAddress(){
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(TRACKER_PORT);
    a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    return a;
}

inline bool sendLine(Socket s, std::string message){
    message += '\n';
    size_t sent = 0;
    while(sent < message.size()){
        int n = send(s, message.data()+sent, int(message.size()-sent), 0);//n is the number of bytes actually accepted by the OS during that send() call (> 0), 0 if nothing was sent, or -1 if an error occurred.
        if(n < 0 && interrupted()) continue;
        if(n <= 0) return false;
        sent += n;
    }
    return true;
}

// Keep one buffer per connection. A read may contain part of a line or several lines.
inline bool readLine(Socket s, std::string& pending, std::string& line){
    char chunk[1024];
    while(true){
        auto end = pending.find('\n');
        if(end != std::string::npos){
            if(end > 4096) return false;
            line = pending.substr(0, end);
            pending.erase(0, end+1);
            if(!line.empty() && line.back()=='\r') line.pop_back();
            return true;
        }
        if(pending.size() > 4096) return false;
        int n = recv(s, chunk, sizeof(chunk), 0);
        if(n < 0 && interrupted()) continue;
        if(n <= 0) return false;
        pending.append(chunk, n);
    }
}
