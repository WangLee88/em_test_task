#include <iostream>
#include "include.h"

int main(){
    ListNode* head = deserialization("../../inlet.in");
    serialization("../../outlet.out", head);
    return 0;
}