class LRUCache {
    struct Node{
        Node* next;
        Node* prev;
        int key;
        int val;
        Node(int key, int val) : key(key), val(val), prev(nullptr), next(nullptr) {};

    };

private:
    unordered_map<int,Node*> key2node;
    Node* head = new Node(-1,-1);
    Node* tail = new Node(-1, -1);
    int count = 0;
    int cap;


    void addToFront(Node* node){
        Node *temp = head->next;
        head->next = node;
        node->prev = head;
        node->next = temp;
        if(temp) temp->prev = node;
    }

    void removeNode(Node* node){
        Node* prev_ = node->prev;
        prev_->next = node->next;
        node->next->prev = prev_;
    }


public:
    LRUCache(int capacity) {
       cap = capacity; 
       head->next = tail; 
       tail->prev = head;
    }
    
    int get(int key) {
        if(!key2node.count(key)) return -1;
        Node *node = key2node[key];
        removeNode(node);
        addToFront(node);
        return node->val;
    }
    
    void put(int key, int value) {
        if(key2node.count(key)){
            Node* node = key2node[key];
            removeNode(node);
            addToFront(node);
            node->val = value;
        }
        else{
            Node* node = new Node(key, value);
            addToFront(node);
            key2node[key] = node;
            count++;
            if(count > cap){
                Node* rm = tail->prev;
                removeNode(rm);
                key2node.erase(rm->key);
                delete rm;
                count--;
            }
        }
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */