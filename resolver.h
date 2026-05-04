#ifndef RESOLVER_H
#define RESOLVER_H
#include <ldns/ldns.h>

// std::string iterativeDNS(std::string domainQuery, std::string requestType);
ldns_rr_list* iterativeDNS(char* domainQuery, char* requestType);
ldns_pkt* sendQuery(std::string serverIP, char* domainQuery, char* requestType);
std::string findMatchRecord(ldns_rr_list *additional, ldns_rdf *ns_name);

#endif
