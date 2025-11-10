#include <stdio.h>

struct ListNode{
    int val;
    struct ListNode *next;
    struct ListNode *random;
};

#pragma region //Á´±íµ¹Ðò

struct ListNode* reverseList(struct ListNode* head);

int main(){
    struct ListNode arr[2] = {
        {.val = 1,.next = &arr[1]},
        {.val = 2,.next = 0}
    };

    struct ListNode* node = reverseList(arr);
}

struct ListNode* reverseList(struct ListNode* head) {
    if (head == 0|| head->next == 0) return head;
    struct ListNode* temp1 = head->next;
    struct ListNode* temp2 = temp1;
    head->next = 0;
    while(temp1 != 0){
        temp2 = temp2->next; 
        temp1->next = head;
        head = temp1;
        temp1 = temp2;
    }
    return head;
}
#pragma endregion