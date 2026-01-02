#include<iostream>
#include<queue>
#include<vector>
using namespace std;

//Question NO: Linked List Cycle 2

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode(int x) : val(x), next(NULL) {}
 * };
 */
class Solution {
public:
    // Return the meeting point if cycle exists, otherwise nullptr
    ListNode* hasCycle(ListNode* head) {
        ListNode* slow = head;
        ListNode* fast = head;

        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;

            if (slow == fast)
                return slow;  // Cycle detected
        }

        return nullptr;  // No cycle
    }

    // Count length of the cycle
    int cycleLen(ListNode* meetNode) {
        ListNode* temp = meetNode;
        int count = 1;
        temp = temp->next;

        while (temp != meetNode) {
            count++;
            temp = temp->next;
        }

        return count;
    }

    ListNode* detectCycle(ListNode* head) {
        if (head == nullptr || head->next == nullptr)
            return nullptr;

        ListNode* meetNode = hasCycle(head);

        if (meetNode == nullptr)
            return nullptr;

        int lenCycle = cycleLen(meetNode);

        ListNode* slow = head;
        ListNode* fast = head;

        for (int i = 0; i < lenCycle; i++) {
            fast = fast->next;
        }

        while (slow != fast) {
            slow = slow->next;
            fast = fast->next;
        }

        return slow;
    }
};



// Google Question : Happy Number
//same approach as reversal of linked List;

class Solution {
public:
//GOOGLE QUESTION;
    long long findSquare(int number){
        int ans = 0;
        while(number > 0){
            int rem = number % 10;
            ans += rem * rem;
            number = number / 10;
        }
        return ans;
    }

    bool isHappy(int n) {
        long long slow = n;
        long long fast = n;

        do{
            slow = findSquare(slow);
            fast = findSquare(findSquare(fast));
        } while(slow != fast);


        if(slow == 1) return true;

        return false;
    }
};

//148 : SORT LIST

// Function to find the middle node of the list and split it
    ListNode* getMid(ListNode* head) {
        ListNode* slow = head;
        ListNode* fast = head;
        ListNode* prev = nullptr;

        while (fast != nullptr && fast->next != nullptr) {
            prev = slow;
            slow = slow->next;
            fast = fast->next->next;
        }

        // Cut the list into two halves
        if (prev) prev->next = nullptr;

        return slow;
    }

ListNode* mergeLL(ListNode* l1, ListNode* l2){
    ListNode* dummy = new ListNode();
    ListNode* tail = dummy;

    while(l1 != nullptr && l2 != nullptr){
        if(l1 -> val < l2 -> val){
            tail -> next = l1;
            l1 = l1->next;
            
        } else {
            tail->next = l2;
            l2 = l2->next;

        }
        tail=tail->next;
    }

    if(l1) tail->next = l1;
    if(l2) tail->next = l2;

    return dummy->next;
}

ListNode* mergeSortLL(ListNode* head){
    if(head == nullptr || head->next == nullptr) return head;

    ListNode* mid = getMid(head);

    ListNode* sortLeft = mergeSortLL(head);
    ListNode* sortRight = mergeSortLL(mid);

    return mergeLL(sortLeft, sortRight);
}