#include "../common/socket_utils.h"
#include <mutex>
#include <thread>

std::mutex countMutex;
int active = 0;

int updateCount(int delta){
    std::lock_guard<std::mutex> lock(countMutex);
    active += delta;
    return active;
}

std::string reply(const std::string& cmd){
    if(cmd=="HELLO") return "WELCOME";
    if(cmd=="PING") return "PONG";
    if(cmd=="STATUS") return "TRACKER ACTIVE";
    if(cmd=="COUNT") return std::to_string(updateCount(0));
    if(cmd=="QUIT") return "BYE";
    return "UNKNOWN COMMAND";
}

void handleClient(Socket peer){
    updateCount(1);
    std::string pending, cmd;
    while(readLine(peer, pending, cmd)){
        if(!sendLine(peer, reply(cmd)) || cmd=="QUIT") break;
    }
    updateCount(-1);
    closeSocket(peer);
}

int main(){
    if(!startNetwork()) return 1;
    Socket listener = socket(AF_INET, SOCK_STREAM, 0);
    if(listener==invalid) return 1;
#ifndef _WIN32
    int yes=1;
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
#endif
    auto addr = trackerAddress();
    if(bind(listener, reinterpret_cast<sockaddr*>(&addr), sizeof(addr))<0 ||
       listen(listener, 32)<0){
        std::cerr << "Cannot listen on 127.0.0.1:5000. Check for another tracker.\n";
        closeSocket(listener);
        return 1;
    }
    std::cout << "Listening on 127.0.0.1:5000" << std::endl;
    while(true){
        Socket peer = accept(listener, nullptr, nullptr);
        if(peer==invalid){
            if(interrupted()) continue;
            std::cerr << "accept failed\n";
            closeSocket(listener);
            return 1;
        }
        try{
            std::thread worker(handleClient, peer);// Pass peer by value so each detached thread owns its own copy before the loop overwrites it.
            worker.detach();
        }catch(const std::system_error& e){
            std::cerr << e.what() << '\n';
            closeSocket(peer);
        }
    }
}
