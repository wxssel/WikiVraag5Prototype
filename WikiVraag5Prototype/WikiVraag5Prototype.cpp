// WikiVraag5Prototype.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <unordered_map>
#include <chrono>
#include <thread>
#include <string>

using namespace std;

// ARP-cache simulatie
unordered_map<string, string> arp_cache;

// simuleer een ARP-request en reply
void arp_request(const string& ip, int delay_ms = 2) {
    cout << "[ARP] ARP-request gestuurd voor IP: " << ip << endl;

    // simuleer vertraging van netwerk en reply
    this_thread::sleep_for(chrono::milliseconds(delay_ms));

    // simulatie MAC-adres toevoegen aan cache
    arp_cache[ip] = "FA:KE:MA:CA:DD:RR";
    cout << "[ARP] ARP-reply ontvangen voor IP: " << ip << endl;
}

// stuurt een pakket voor de eerste keer en meet hoelang dit duurt
long send_packet_first_time(const string& ip) {
    auto start = chrono::high_resolution_clock::now();

    // check of MAC adres bekend is in cache 
    if (arp_cache.find(ip) == arp_cache.end()) {
        arp_request(ip); // MAC onbekend betekend ARP nodig
    }

    auto end = chrono::high_resolution_clock::now();

    // meet tijd in microseconden
    long duration_us = chrono::duration_cast<chrono::microseconds>(end - start).count();
    return duration_us;
}

int main() {
    string target_ip = "192.168.1.5";

    cout << " ARP-vertraging meten \n\n";

    // eerste communicatie die een ARP triggert
    long first_time = send_packet_first_time(target_ip);
    cout << "Tijd eerste communicatie: " << first_time << " microseconden\n";

    return 0;
}



// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
