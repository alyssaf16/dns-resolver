#include <iostream>
#include <cstdlib>
#include <string>
#include <array>
#include <ldns/ldns.h>
#include <sys/time.h>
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

std::string findMatchRecord(ldns_rr_list *additional, ldns_rdf *ns_name) {
    size_t count = ldns_rr_list_rr_count(additional);
    for (size_t i = 0; i < count; i++) {
        ldns_rr *addRecord = ldns_rr_list_rr(additional, i);
        if (ldns_dname_compare(ldns_rr_owner(addRecord), ns_name) == 0 && (ldns_rr_get_type(addRecord) == LDNS_RR_TYPE_A)) {
            char *ip = ldns_rdf2str(ldns_rr_rdf(addRecord, 0));
            std::string result = ip;
            free(ip);
            return result;
        }
    }
    return "";
}



// helper that sends 1 DNS question to 1 server, returning raw DNS response pkt
ldns_pkt* sendQuery(std::string serverIP, char* domainQuery, char* requestType) {
    ldns_rdf *domain = ldns_dname_new_frm_str(domainQuery);
    if (domain == nullptr) {
        std::cerr << "Error: domain is null" <<std::endl;
        return nullptr;
    }

    ldns_rr_type rrType = ldns_get_rr_type_by_name(requestType);
    ldns_pkt *query = ldns_pkt_query_new(domain, rrType, LDNS_RR_CLASS_IN, 0); // change to be requestType
    if (query == nullptr) {
        ldns_rdf_free(domain);
        std::cerr << "Error: could not create query packet" <<std::endl;
        return nullptr;
    }
    
    uint8_t *result = nullptr;
    ldns_buffer *buf = ldns_buffer_new(512);

    // fill the buffer with query
    ldns_status status = ldns_pkt2buffer_wire(buf, query);
    if (status != LDNS_STATUS_OK) {
        std::cerr << "Error: ldns status is not okay" <<std::endl;
        ldns_pkt_free(query);
        return nullptr;
    }

    ldns_rdf *serverRDF = ldns_rdf_new_frm_str(LDNS_RDF_TYPE_A, serverIP.c_str());
    if (serverRDF == nullptr) {
        std::cerr << "Error: server ip is invalid" <<std::endl;
        free(buf);
        ldns_pkt_free(query);
        return nullptr;
    }

    // ldns_pkt *response = nullptr;
    size_t addrLen = 0;
    size_t answerSize = 0;
    struct timeval tv;
    tv.tv_sec = 2;
    tv.tv_usec = 0;

    // send the query to the server - serialize DNS library
   // struct sockaddr_storage *serverAddr = ldns_rdf2native_sockaddr_storage(serverRDF, 53, &addrLen);
    //ldns_rdf2native_sockaddr_storage(serverRDF, 53, &addrLen); // converts ldns format into a socket
    struct sockaddr_storage *serverAddr = ldns_rdf2native_sockaddr_storage(serverRDF, 53, &addrLen);

    ldns_status send_status = ldns_udp_send(&result, buf, serverAddr, addrLen, tv, &answerSize);

    ldns_buffer_free(buf);
    ldns_rdf_free(serverRDF);
    ldns_pkt_free(query);
    free(serverAddr);
    
    if (send_status != LDNS_STATUS_OK || result == nullptr) {
        
        std::cerr << "Error: couldn't send query" <<std::endl;
        return nullptr;
    }
    // we unpack in the iterativeDNS function
    ldns_pkt *pktResult = nullptr;
    ldns_status resultStatus = ldns_wire2pkt(&pktResult, result, answerSize);
    if (resultStatus != LDNS_STATUS_OK) {
        std::cerr << "Error: converting data to packet did not work" <<std::endl;
        return nullptr;
    }
    return pktResult;
}

// returns an IP address for the domain
ldns_rr_list* iterativeDNS(char* domainQuery, char* requestType) {
    // randomly select a root server to use
    int index = rand() % ROOT_SERVERS.size();
    std::string server = ROOT_SERVERS[index];
    
    while (true) {
        ldns_pkt *response = sendQuery(server, domainQuery, requestType);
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
            // need to free response but answer is owned by it and we need to keep it
            ldns_rr_list *result = ldns_rr_list_clone(answer);
            ldns_pkt_free(response);
            // return the list of possible records
            return result;
        }

        // if authority has ns record
        if (count_auth > 0) {
            std::string nextServer = "";
            // auth and add should be in parallel with each other but not gaurenteed so have this n^2 loop to find match but we can delete
            for (size_t i = 0; i < count_auth; i++) {
                ldns_rr *rr = ldns_rr_list_rr(authority, i);
                ldns_rdf *ns_name = ldns_rr_rdf(rr, 0);
                // get ip address
                nextServer = findMatchRecord(additional, ns_name);
                if (!nextServer.empty()) {
                    break;
                }
            }

            if (nextServer.empty()) {
                for (size_t i = 0; i < count_auth; i++) {
                    ldns_rr *record = ldns_rr_list_rr(authority, i);

                    if (ldns_rr_get_type(record) != LDNS_RR_TYPE_NS) {
                        continue;
                    }

                    ldns_rdf *nsName = ldns_rr_rdf(record, 0);
                    char *nsStr = ldns_rdf2str(nsName);

                    ldns_rr_list *nsAnswer = iterativeDNS(nsStr, (char*)"A");
                    free(nsStr);

                    if (nsAnswer != nullptr && ldns_rr_list_rr_count(nsAnswer) > 0) {
                        ldns_rr *ansRecord = ldns_rr_list_rr(nsAnswer, 0);
                        char *ip = ldns_rdf2str(ldns_rr_rdf(ansRecord, 0));
                        nextServer = ip;
                        free(ip);
                        ldns_rr_list_deep_free(nsAnswer);
                        break;
                    }

                    if (nsAnswer != nullptr) {
                        ldns_rr_list_deep_free(nsAnswer);
                    }
                }
            }

            ldns_pkt_free(response);
            // if we didn't find any match, then return null
            if (nextServer.empty()) {
                return nullptr;
            }
            server = nextServer;
            continue;
        }
        // stop if there isn't any authority
        ldns_pkt_free(response);
        return nullptr;
    }

    // send DNS query aka packet request
    // ldns_rdf *domain = ldns_dname_new_frm_str(domainQuery);
    // ldns_pkt *query = ldns_pkt_query_new(domain, LDNS_RR_TYPE_A, LDNS_RR_CLASS_IN, 0); // change to be requestType
    // //request(domainQuery, requestType)
    // sendQuery(server, ldns_pkt)

            // if additional 
        // if (count_add > 0) {
        //     ldns_rr *add_rr = ldns_rr_list_rr(additional, 0);
        //     if (ldns_rr_get_type(add_rr) == LDNS_RR_TYPE_A) {
        //         ldns_rdf *ipd_rdf = ldns_rr_rdf(add_rr, 0);
        //         char *ip_str = ldns_rdf2str(ip_rdf);
        //         server = std::string(ip_str);
        //         free(ip_str);
        //         continue;
        //     }
        // }

}

// ldns_pkt* serializePacket() {

// }

// void listen() {
//     // create listening socket
//     // listen perpetually
// }

// void handleQuery() {
//     // get the data
//     // get the questions
//     // call iterative DNS on teh first question
//     // build a response packet
//     // send it back
// }