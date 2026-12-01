/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
   public:
    ListNode* swapNodes(ListNode* head, int k) {
        ListNode* first = head, *last = head;
        int size = 0;

        for(ListNode* i = head ; i ; i = i -> next)
            size++;
        
        for(int i = 0 ; i < k - 1 ; i++){
            first = first -> next;
        }

        size -= k;
        while(size--){
            last = last -> next;
        }
        swap(first -> val, last -> val);
        return head;
    }
};