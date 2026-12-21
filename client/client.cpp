#include "../common/socket_utils.h"

int main(int argc, char** argv){
    if(!startNetwork()) return 1;
    Socket s = socket(AF_INET, SOCK_STREAM, 0);
    if(s==invalid) return 1;
    auto addr = trackerAddress();
    if(connect(s, reinterpret_cast<sockaddr*>(&addr), sizeof(addr))<0){
        std::cerr << "Start the tracker first.\n";
        closeSocket(s);
        return 1;
    }
    std::string pending, cmd, response;
    if(argc>1) cmd=argv[1];
    int result=0;
    while(argc>1 || std::getline(std::cin, cmd)){
        if(cmd.size()>4096 || cmd.find('\n')!=std::string::npos){
            std::cerr << "Expected one command up to 4096 bytes.\n";
            result=1;
            break;
        }
        if(!sendLine(s, cmd) || !readLine(s, pending, response)){
            std::cerr << "Connection lost.\n";
            result=1;
            break;
        }
        std::cout << "Tracker response: " << response << std::endl;
        if(argc>1 || cmd=="QUIT") break;
    }
    closeSocket(s);
    return result;
}




//That snippet is an interactive command loop for the client: 
//it reads commands you type into the terminal one line at a time, sends each command to the server,
// waits for the server's reply, prints it to the screen, and cleanly closes the connection when you type QUIT,//
// stop giving input (EOF), or hit a network error.