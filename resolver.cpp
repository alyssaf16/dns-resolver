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

std::string iterativeDNS(char* domainQuery, char* requestType) {
    // send a dns packet to a root server
        // use serialize library
    int index = rand() % ROOT_SERVERS.size();
    std::string server = ROOT_SERVERS[index];

    // send DNS query aka packet request
    ldns_rdf *domain = ldns_dname_new_frm_str(domainQuery);
    ldns_pkt *query = ldns_pkt_query_new(domain, LDNS_RR_TYPE_A, LDNS_RR_CLASS_IN, 0) // change to be requestType
    //request(domainQuery, requestType)



}




// helper
void sendQuery(lnds_pkt *query) {

}

// ldns_pkt* serializePacket() {

// }
