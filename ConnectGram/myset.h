#ifndef MYSET_H
#define MYSET_H

using namespace std;

template<typename T>
class MySet {
    struct Node {
        T value;
        Node* left;
        Node* right;
        Node* parent;

        Node(T value, Node* parent = nullptr)
            : value(value), left(nullptr), right(nullptr), parent(parent) {}
    };

    Node* root;
    int _size;

    Node* find_node(const T& value) const {
        Node* current = root;
        while (current) {
            if (value == current->value) {
                return current;
            } else if (value < current->value) {
                current = current->left;
            } else {
                current = current->right;
            }
        }
        return nullptr;
    }

    Node* minimum(Node* node) const {
        while (node && node->left) {
            node = node->left;
        }
        return node;
    }

    Node* successor(Node* n) const {
        if (n->right) return minimum(n->right);
        Node* p = n->parent;
        while (p && n == p->right) {
            n = p;
            p = p->parent;
        }
        return p;
    }

    void clear_tree(Node* node) {
        if (node) {
            clear_tree(node->left);
            clear_tree(node->right);
            delete node;
        }
    }

    Node* copy_tree(Node* node, Node* parent) {
        if (!node) return nullptr;

        Node* new_node = new Node(node->value, parent);
        new_node->left = copy_tree(node->left, new_node);
        new_node->right = copy_tree(node->right, new_node);
        return new_node;
    }

    void transplant(Node* u, Node* v) {
        if (!u->parent) {root = v;}
        else if (u == u->parent->left) {u->parent->left = v;}
        else {u->parent->right = v;}

        if (v) {v->parent = u->parent;}
    }


public:
    class Iterator {
        Node* current;
        const MySet* pointer;

    public:
        Iterator(Node* root, const MySet* ptr) : current(root), pointer(ptr) {}

        const T& operator*() const { return current->value; }

        Iterator& operator++() {
            if (!current) return *this;
            current = pointer->successor(current);
            return *this;
        }

        bool operator!=(const Iterator& other) const {return current != other.current;}
        bool operator==(const Iterator& other) const {return current == other.current;}
    };

    Iterator begin() const {return Iterator(minimum(root), this);}
    Iterator end() const {return Iterator(nullptr, this);}
    Iterator find(const T& value) const {
        Node* n = find_node(value);
        if (n) return Iterator(n, this);
        else return end();
    }

    MySet() : root(nullptr), _size(0) {}

    MySet(initializer_list<T> init) : root(nullptr), _size(0) {
        for (const T& value : init) {
            insert(value);
        }
    }

    MySet(const MySet& other) : root(nullptr), _size(0) {
        root = copy_tree(other.root, nullptr);
        _size = other._size;
    }

    MySet& operator=(const MySet& other) {
        if (this != &other) {
            clear();
            root = copy_tree(other.root, nullptr);
            _size = other._size;
        }
        return *this;
    }

    ~MySet() {clear();}

    pair<Iterator, bool> insert(const T& value) {
        if (!root) {
            root = new Node(value);
            _size++;
            return {Iterator(root, this), true};
        }

        Node *curr = root, *prev = nullptr;
        while (curr) {
            prev = curr;
            if (value == curr->value) return {Iterator(curr, this), false};
            if (value < curr->value) curr = curr->left;
            else curr = curr->right;
        }

        Node* newNode = new Node(value, prev);
        if (value < prev->value) prev->left = newNode;
        else prev->right = newNode;
        _size++;
        return {Iterator(newNode, this), true};
    }

    bool erase(const T& value) {
        Node* z = find_node(value);
        if (!z) return false;

        if (!z->left) transplant(z, z->right);
        else if (!z->right) transplant(z, z->left);
        else {
            Node* y = minimum(z->right);
            if (y->parent != z) {
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }
            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
        }
        delete z;
        _size--;
        return true;
    }

    void clear() {
        clear_tree(root);
        root = nullptr;
        _size = 0;
    }

    T& top() const {
        if (!root) return nullptr;
        return minimum(root)->value;
    }

    int size() const { return _size; }
    bool empty() const { return _size == 0; }
    bool contains(const T& value) const {return find_node(value) != nullptr;}
};

#endif //MYSET_H
