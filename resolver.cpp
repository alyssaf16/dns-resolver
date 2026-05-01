#include <iostream>
#include <cstdlib>
#include <string>
#include <array>
#include <ldns/ldns.h>
#include "resolver.h"

const std::array<std::string, 13> ROOT_SERVERS = {
    "198.41.0.4",    // a.root-servers.net
    "199.9.14.201",  // b.root-servers.net
    "192.33.4.12",   // c.root-servers.net
    "199.7.91.13",   // d.root-servers.net
    "192.203.230.10",// e.root-servers.net
    "192.5.5.241",   // f.root-servers.net
    "192.112.36.4",  // g.root-servers.net
    "198.97.190.53", // h.root-servers.net
    "192.36.148.17", // i.root-servers.net
    "192.58.128.30", // j.root-servers.net
    "193.0.14.129",  // k.root-servers.net
    "199.7.83.42",   // l.root-servers.net
    "202.12.27.33"   // m.root-servers.net
};

// std::string iterativeDNS(std::string domainQuery, std::string requestType) {
std::string iterativeDNS(char* domainQuery, char* requestType) {
    // send a dns packet to a root server
        // use serialize library
    int index = rand() % ROOT_SERVERS.size();
    std::string server = ROOT_SERVERS[index];

    // send DNS query aka packet request
    ldns_rdf *domain = ldns_dname_new_frm_str(domainQuery);
    ldns_pkt *query = ldns_pkt_query_new(domain, LDNS_RR_TYPE_A, LDNS_RR_CLASS_IN, 0); // change to be requestType
    //request(domainQuery, requestType)


    while () {
        // 
    }

}




// helper
void sendQuery(std::string serverIP, lnds_pkt *query) {
    uint8_t *buffer = nullptr_t;
    ldns_status status = ldns_pkt2wire(&wire_buf, query, &wire_size);
    if (status != LDNS_STATUS_OK) {
        std::cerr << "Error: ldns status is not okay" <<std::endl;
        return;
    }
    uint32_t timeout = 3000;
    ldns_pkt *response = nullptr;
    struct sockaddr_storage serverAddr;
    size_t addrLen = sizeof(serverAddr);
    ldns_rdf *serverRDF = ldns_rdf_new_frm_str(LDNS_RDF_TYPE_A, serverIP.c_str())
    ldns_rdf2native_sockaddr_storage(serverRDF, 53, &serverAddr, &addrLen);
    ldns_udp_send(&response, query, &serverAddr, addrLen, timeout);
    free(wire_buf);

}

// ldns_pkt* serializePacket() {

// }
