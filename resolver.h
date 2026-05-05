#ifndef RESOLVER_H
#define RESOLVER_H
#include <ldns/ldns.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <vector>

// std::string iterativeDNS(std::string domainQuery, std::string requestType);
std::string findMatchRecord(ldns_rr_list *additional, ldns_rdf *ns_name);
ldns_pkt* sendQuery(std::string serverIP, char* domainQuery, char* requestType, bool rd);
ldns_rr_list* iterativeDNS(char* domainQuery, char* requestType);
void vListen();
void handleQuery(int serverSocket, sockaddr_in clientAddr, std::vector<char> buffer, size_t bytesReceived);
#endif
