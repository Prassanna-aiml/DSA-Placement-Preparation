
#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

struct Node {

    string name;

    Node* parent;

    vector<Node*> children;

    bool locked;
    int lockid;

    int lockedDescendants;

    Node(string name) {

        this->name = name;

        parent = nullptr;

        locked = false;
        lockid = -1;

        lockedDescendants = 0;
    }
};


class LockingTree {

private:

    unordered_map<string, Node*> mp;


    bool hasLockedAncestor(Node* node) {

        Node* cur = node->parent;

        while (cur != nullptr) {

            if (cur->locked)
                return true;

            cur = cur->parent;
        }

        return false;
    }


    void updateAncestors(Node* node, int value) {

        Node* cur = node->parent;

        while (cur != nullptr) {

            cur->lockedDescendants += value;

            cur = cur->parent;
        }
    }


    void collectLockedDescendants(
        Node* node,
        int uid,
        vector<Node*>& lockedNodes,
        bool& valid
    ) {

        vector<Node*> stack;

        for (Node* child : node->children) {

            stack.push_back(child);
        }

        while (!stack.empty()) {

            Node* cur = stack.back();

            stack.pop_back();


            if (cur->locked) {

                if (cur->lockid != uid) {

                    valid = false;

                    return;
                }

                lockedNodes.push_back(cur);
            }


            if (cur->lockedDescendants > 0) {

                for (Node* child : cur->children) {

                    stack.push_back(child);
                }
            }
        }
    }


    void clearDescendantCounts(Node* node) {

        vector<Node*> stack;

        stack.push_back(node);

        while (!stack.empty()) {

            Node* cur = stack.back();

            stack.pop_back();

            cur->lockedDescendants = 0;

            for (Node* child : cur->children) {

                stack.push_back(child);
            }
        }
    }


public:

    LockingTree(vector<string>& names) {

        for (string name : names) {

            mp[name] = new Node(name);
        }
    }


    void addEdge(
        string parentName,
        string childName
    ) {

        Node* parent = mp[parentName];

        Node* child = mp[childName];

        child->parent = parent;

        parent->children.push_back(child);
    }


    bool lock(
        string name,
        int uid
    ) {

        Node* node = mp[name];


        if (node->locked)
            return false;


        if (node->lockedDescendants > 0)
            return false;


        if (hasLockedAncestor(node))
            return false;


        node->locked = true;

        node->lockid = uid;


        updateAncestors(node, 1);


        return true;
    }


    bool unlock(
        string name,
        int uid
    ) {

        Node* node = mp[name];


        if (!node->locked)
            return false;


        if (node->lockid != uid)
            return false;


        node->locked = false;

        node->lockid = -1;


        updateAncestors(node, -1);


        return true;
    }


    bool upgrade(
        string name,
        int uid
    ) {

        Node* node = mp[name];


        if (node->locked)
            return false;


        if (node->lockedDescendants == 0)
            return false;


        if (hasLockedAncestor(node))
            return false;


        vector<Node*> lockedNodes;

        bool valid = true;


        collectLockedDescendants(
            node,
            uid,
            lockedNodes,
            valid
        );


        if (!valid)
            return false;


        if (lockedNodes.empty())
            return false;


        int count = lockedNodes.size();


        for (Node* cur : lockedNodes) {

            cur->locked = false;

            cur->lockid = -1;
        }


        clearDescendantCounts(node);


        updateAncestors(node, -count);


        node->locked = true;

        node->lockid = uid;


        updateAncestors(node, 1);


        return true;
    }


    ~LockingTree() {

        for (auto& entry : mp) {

            delete entry.second;
        }
    }
};


int main() {

    ios::sync_with_stdio(false);

    cin.tie(nullptr);


    int n, m, q;

    cin >> n >> m >> q;


    vector<string> names(n);

    for (int i = 0; i < n; i++) {

        cin >> names[i];
    }


    LockingTree tree(names);


    /*
        M-ary tree construction

        Parent of node i:

        (i - 1) / m
    */

    for (int i = 1; i < n; i++) {

        int parentIndex = (i - 1) / m;

        tree.addEdge(
            names[parentIndex],
            names[i]
        );
    }


    while (q--) {

        int op;
        int uid;

        string name;

        cin >> op >> name >> uid;


        bool result;


        if (op == 1) {

            result = tree.lock(
                name,
                uid
            );
        }

        else if (op == 2) {

            result = tree.unlock(
                name,
                uid
            );
        }

        else {

            result = tree.upgrade(
                name,
                uid
            );
        }


        cout
            << (result ? "true" : "false")
            << '\n';
    }


    return 0;
}