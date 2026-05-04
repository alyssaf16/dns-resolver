#include <iostream>
#include <string>
#include <ldns/ldns.h>
#include "resolver.h"

using namespace std;

// int main(int argc, char* argv[]) {
int main() {
    // start a thread to call commandline
    // ./main domainq 
    // if (argc != 3) {
    //     std::cerr << "Error: Must be in format ./main <globalDomain> <query>" <<std::endl;
    //     return 1;
    // }
    // std::string globalDomain = argv[1];
    // std::string requestType = argv[2];
    // std::string answer = iterativeDNS(globalDomain, requestType);

    // move this to handle query and just call listen
    // ldns_rr_list* answers = iterativeDNS(argv[1], argv[2]);
    // ldns_rr *ans = ldns_rr_list_rr(answers, 0);
    // char *ansStr = ldns_rr2str(ans);
    // std::cout << ansStr <<std::endl;
    
    // std::thread listener(vListen);
    // std::cout << "Press enter to stop...\n";
    // std::cin.get(); // waits
    // listener.join();
    vListen();
    std::cout << "Server stopped.\n";
    return 0;
}

// void commandLine(int argc, char* argv[]) {
//     // resolve dns queries from cli

// }
