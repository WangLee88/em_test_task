#include <iostream>
#include <fstream>
#include<sstream>
#include <string>
#include <map>
#include <cstring>

struct ListNode { // ListNode модифицировать нельзя
    ListNode* prev = nullptr; // указатель на предыдущий элемент или nullptr
    ListNode* next = nullptr;
    ListNode* rand = nullptr; // указатель на произвольный элемент данного списка, либо `nullptr` 
    std::string data; // произвольные пользовательские данные 
};

int main(){
    std::ifstream inFile;
    std::map<int, ListNode*> addrs;
    std::map<int, int> links;
    std::string line;
    std::stringstream buffer;
    inFile.open("../../inlet.in");
    ListNode* list;
    ListNode* prevNode = nullptr;
    int count;
    if (inFile.is_open()) {
        for (count = 0; count < 1000000 && !inFile.eof(); count++) {
            std::getline(inFile, line);
            if (!line.empty()) {
                list = new ListNode;
                buffer = std::stringstream(line.c_str());
                std::getline(buffer, list->data, ';');
                list->prev = prevNode;
                prevNode = list;
                if (list->prev != nullptr) list->prev->next = list;
                std::getline(buffer, line);
                int num = std::stoi(line);
                std::cout << num << std::endl;
                addrs[count] = list;
                links[count] = num;
                std::cout << list->data << std::endl;
            }
            else count--;
        }
        list->next = nullptr;
        inFile.close();
    }
    std::cout << "Count: " << count << std::endl;

    for (int i = 0; i < count; i++) {
        if (links[i] > 0) addrs[i]->rand = addrs[links[i]];
    }

    ListNode* start = addrs[0];
    while(start != nullptr) {
        std::cout << "Previous: ";

        if (start->prev != nullptr) std::cout  << start->prev->data;
        else  std::cout <<"nullptr";

        std::cout << ",\t current: " << start->data << ",\t next: ";

        if (start->next != nullptr) std::cout  << start->next->data;
        else  std::cout <<"nullptr";
        
        std::cout << ",\t rand: " ;
        if (start->rand != nullptr) std::cout << start->rand->data << std::endl;
        else  std::cout <<"nullptr" << std::endl;

        start = start->next;
    }
    return 0;
}