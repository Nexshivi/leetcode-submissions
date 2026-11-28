
/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* prev;
    Node* next;
    Node* child;
};
*/

class Solution {
public:
    Node* flatten(Node* head) {

        if (head == nullptr) {
            return head;
        }

        Node* curr = head;

        while (curr != nullptr) {

            // If current node has a child
            if (curr->child != nullptr) {

                Node* nextNode = curr->next;

                // Flatten the child list
                Node* childHead = flatten(curr->child);

                // Connect current node to child
                curr->next = childHead;
                childHead->prev = curr;

                // Child pointer is no longer needed
                curr->child = nullptr;

                // Find the last node of child list
                Node* childTail = childHead;

                while (childTail->next != nullptr) {
                    childTail = childTail->next;
                }

                // Connect child tail to original next
                childTail->next = nextNode;

                if (nextNode != nullptr) {
                    nextNode->prev = childTail;
                }
            }

            curr = curr->next;
        }

        return head;
    }
};

