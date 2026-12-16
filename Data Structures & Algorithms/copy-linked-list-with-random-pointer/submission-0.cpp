/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* next;
    Node* random;
    
    Node(int _val) {
        val = _val;
        next = NULL;
        random = NULL;
    }
};
*/

class Solution {
public:
    unordered_map<Node*, Node*>deepCopy;
    Node* copyRandomList(Node* head) {
        if(!head) return nullptr;
        if(deepCopy[head]) return deepCopy[head];

        Node* nodeCopy = new Node(head -> val);
        deepCopy[head] = nodeCopy;
        nodeCopy -> next = copyRandomList(head -> next);
        nodeCopy -> random = copyRandomList(head -> random);

        return nodeCopy;
    }
};
