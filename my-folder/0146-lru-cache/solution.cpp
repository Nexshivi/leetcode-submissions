
class LRUCache {
private:

    struct Node {
        int key, value;
        Node* prev;
        Node* next;

        Node(int k, int v) {
            key = k;
            value = v;
            prev = nullptr;
            next = nullptr;
        }
    };

    int capacity;

    unordered_map<int, Node*> mp;

    Node* head;
    Node* tail;

    // Remove a node from the linked list
    void removeNode(Node* node) {
        Node* before = node->prev;
        Node* after = node->next;

        before->next = after;
        after->prev = before;
    }

    // Insert node just after head
    void insertAfterHead(Node* node) {
        Node* first = head->next;

        node->next = first;
        node->prev = head;

        head->next = node;
        first->prev = node;
    }

    // Move node to the front
    void moveToHead(Node* node) {
        removeNode(node);
        insertAfterHead(node);
    }

public:

    LRUCache(int capacity) {
        this->capacity = capacity;

        head = new Node(0, 0);
        tail = new Node(0, 0);

        head->next = tail;
        tail->prev = head;
    }

    int get(int key) {

        if (mp.find(key) == mp.end()) {
            return -1;
        }

        Node* node = mp[key];

        // Mark as recently used
        moveToHead(node);

        return node->value;
    }

    void put(int key, int value) {

        // If key already exists
        if (mp.find(key) != mp.end()) {

            Node* node = mp[key];

            node->value = value;
            moveToHead(node);

            return;
        }

        // Create a new node
        Node* node = new Node(key, value);

        mp[key] = node;
        insertAfterHead(node);

        // Check capacity
        if (mp.size() > capacity) {

            Node* lru = tail->prev;

            removeNode(lru);

            mp.erase(lru->key);

            delete lru;
        }
    }
};

