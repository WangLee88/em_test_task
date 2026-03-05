#pragma once
#include <fstream>
#include <string>
#include <map>
#include "include.h"

ListNode* deserialization(std::string file){
    std::ifstream inFile;
    std::map<int, ListNode*> addrs;
    std::map<int, int> links;
    std::string line;
    inFile.open(file);
    ListNode* list;
    ListNode* prevNode = nullptr;
    int count;
    if (inFile.is_open()) {
        for (count = 0; count < 1000000 && !inFile.eof(); count++) {
            std::getline(inFile, line);
            if (!line.empty()) {
                int num, newStrSize;
                for (newStrSize = line.length() - 1; line[newStrSize] != ';'; newStrSize--) {}
                num = std::stoi(line.substr(newStrSize + 1));
                if (newStrSize > 1000) line.resize(1000);
                else line.resize(newStrSize);
                list = new ListNode;
                list->data = line;
                list->prev = prevNode;
                prevNode = list;
                if (list->prev != nullptr) list->prev->next = list;
                addrs[count] = list;
                links[count] = num;
            }
            else count--;
        }
        list->next = nullptr;
        inFile.close();
    }

    for (int i = 0; i < count; i++) {
        if (links[i] >= 0) addrs[i]->rand = addrs[links[i]];
    }    
    return addrs[0];
}

void serialization(std::string file, ListNode* start) {
    std::ofstream outFile;
    outFile.open(file, std::ios::binary);
    while(start != nullptr) {
        if (outFile.is_open()) {
            int ListNodeSize = sizeof(ListNode*);
            outFile.write((char*) &ListNodeSize, sizeof(int));
            outFile.write((char*) &start, sizeof(ListNode*));
            outFile.write((char*) &ListNodeSize, sizeof(int));
            if (start->rand == nullptr) {
                ListNode* zero = 0;
                outFile.write((char*) &zero, sizeof(ListNode*));
            }
            else outFile.write((char*) &start->rand, ListNodeSize);
            int strLengh = start->data.length();
            outFile.write((char*) &strLengh, sizeof(int));
            outFile.write((char*) start->data.c_str(), start->data.length());
            start = start->next;
        }
    }
    outFile.close();    
}