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
    
    while (true) {
        // send DNS query aka packet request
        // ldns_rdf *domain = ldns_dname_new_frm_str(domainQuery);
        // ldns_pkt *query = ldns_pkt_query_new(domain, LDNS_RR_TYPE_A, LDNS_RR_CLASS_IN, 0); // change to be requestType
        ldns_pkt *response = sendQuery(server, domainQuery)
        // if response does not has final answer
        if (response == nullptr) {
            std::cerr << "Error: ldns status is not okay" <<std::endl;
            return nullptr;
        }
        // unpack response
        ldns_rr_list *answer = ldns_pkt_answer(response);
        ldns_rr_list *authority = ldns_pkt_authority(response);
        ldns_rr_list *additional = ldns_pkt_additional(response);

        size_t count_ans = ldns_rr_list_rr_count(answer);
        size_t count_auth = ldns_rr_list_rr_count(authority);
        size_t count_add = ldns_rr_list_rr_count(additional);
        // if answer has final A record
        if (count_ans > 0) {
            return ldns_rr_list_rr(answer, 0);
        }
        // if additoinal 
        if (count_add > 0) {
            ldns_rr *add_rr = ldns_rr_list_rr(additional, 0);
            if (ldns_rr_get_type(add_rr) == LDNS_RR_TYPE_A) {
                ldns_rdf *ipd_rdf = ldns_rr_rdf(add_rr, 0);
                char *ip_str = ldns_rdf2str(ip_rdf);
                server = std::string(ip_str);
                free(ip_str);
                continue;
            }
        }
        // if authority has ns record
        if (count_auth > 0) {
            // must loop through all until we reach one that doesnt' fail - idk?
            index = rand() % count_auth;
            ldns_rr *rr = ldns_rr_list_rr(authority, index);
            ldns_rdf *ns_name = ldns_rr_rdf(rr, 0);
            char *ns_str = ldns_rdf2str(ns_name);
            server = iterativeDNS(ns_str);
            free(ns_str)
            continue;
        }
        return nullptr;
    }

    // send DNS query aka packet request
    // ldns_rdf *domain = ldns_dname_new_frm_str(domainQuery);
    // ldns_pkt *query = ldns_pkt_query_new(domain, LDNS_RR_TYPE_A, LDNS_RR_CLASS_IN, 0); // change to be requestType
    // //request(domainQuery, requestType)
    // sendQuery(server, ldns_pkt)

}




// helper that sends 1 DNS question to 1 server, returning raw DNS response pkt
ldns_pkt* sendQuery(std::string serverIP, std::string domainQuery) {
    uint8_t *buffer = nullptr_t;
    size_t size = 0;
    ldns_rdf *domain = ldns_dname_new_frm_str(domainQuery);
    ldns_pkt *query = ldns_pkt_query_new(domain, LDNS_RR_TYPE_A, LDNS_RR_CLASS_IN, 0); // change to be requestType
    // fill the buffer with query
    ldns_status status = ldns_pkt2wire(&buffer, query, &wire_size);
    if (status != LDNS_STATUS_OK) {
        std::cerr << "Error: ldns status is not okay" <<std::endl;
        return NULL;
    }
    uint32_t timeout = 3000;
    ldns_pkt *response = nullptr;
    struct sockaddr_storage serverAddr;
    size_t addrLen = sizeof(serverAddr);
    // send the query to the server - serialize DNS library
    ldns_rdf *serverRDF = ldns_rdf_new_frm_str(LDNS_RDF_TYPE_A, serverIP.c_str());
    ldns_rdf2native_sockaddr_storage(serverRDF, 53, &serverAddr, &addrLen);
    ldns_udp_send(&response, query, &serverAddr, addrLen, timeout);
    free(buffer);
    // we unpack in the iterativeDNS function
    return response;
    // unpack the repsonse
    // ldns_rr_list *answer = ldns_pkt_answer(response);
    // ldns_rr_list *authority = ldns_pkt_authority(response);
    // ldns_rr_list *additional = ldns_pkt_additional(response);

    // size_t count_ans = ldns_rr_list_rr_count(answer);
    // size_t count_auth = ldns_rr_list_rr_count(authority);
    // size_t count_add = ldns_rr_list_rr_count(additional);

    // if (count_ans > 0) {
    //     return ldns_rr_list_rr(answer, 0);
    // }
    // if (count_auth > 0) {
    //     // must loop through all until we reach one that doesnt' fail - idk?
    //     // for (int i = 0; i < count_auth; i++) {

    //         // if (count_auth[i]) {
    //         //     return 
    //         // }
    //     // }
    //     int index = rand() % count_add;
    //     std::string server = ldns_rr_list_rr(additional, index)
    //     sendQuery(server, )

    // }

}

// ldns_pkt* serializePacket() {

// }
