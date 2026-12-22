#include <iostream>

struct Node {
    int value;
    Node* left;
    Node* right;
};

class BST {
private:
    Node* root;

    Node* create(int value)
    {
        Node* newNode = new Node();
        newNode->value = value;
        newNode->left = newNode->right = nullptr;
        count++;
        return newNode;
    }

    void add_node(Node* subtreeroot, int value) 
    {
        if (subtreeroot->value != value)
        {
            if (value < subtreeroot->value)
            {
                if (subtreeroot->left != nullptr)
                {
                    add_node(subtreeroot->left, value);
                } else 
                {
                    subtreeroot->left = create(value);
                }
            } 
            else
            {
                if (subtreeroot->right != nullptr) 
                {
                    add_node(subtreeroot->right, value);
                } 
                else
                {
                    subtreeroot->right = create(value);
                }
            }
        }
    }

    Node* find_node(Node* subtreeroot, int value)
    {
        if (subtreeroot == nullptr || subtreeroot->value == value)
        {
            return subtreeroot;
        } 
        else if (value < subtreeroot->value)
        {
            return find_node(subtreeroot->left, value);
        } 
        else
        {
            return find_node(subtreeroot->right, value);
        }
    }

    void destroy_node(Node* node) 
    {
        if (node != nullptr)
        {
            destroy_node(node->left);
            destroy_node(node->right);
            delete node;
            count--;
        }
    }

public:
    int count;
    BST() : count(0), root(nullptr) {}
    ~BST()
    {
        destroy_node(root);
    }

    void add(int item) 
    {
        if (root == nullptr)
        {
            root = create(item);
        } else
        {
            add_node(root, item);
        }
    }

    bool find(int value) {
        return find_node(root, value) != nullptr;
    }

    bool delete_node(int value) 
    {
        Node* temp = root;
        Node* parent = nullptr;
        bool found = false;

        while (!found && temp != nullptr)
        {
            if (value == temp->value)
            {
                found = true;
            } 
            else if (value < temp->value)
            {
                parent = temp;
                temp = temp->left;
            } 
            else
            {
                parent = temp;
                temp = temp->right;
            }
        }

        if (!found) return false;

        if (temp->left == nullptr && temp->right == nullptr)
        {
            if (temp == root)
            {
                root = nullptr;
            }
            else if (temp == parent->left)
            {
                parent->left = nullptr;
            } else
            {
                parent->right = nullptr;
            }
        }
        else if (temp->left == nullptr || temp->right == nullptr)
        {
            Node* subtree = temp->left != nullptr ? temp->left : temp->right;
            if (temp == root)
            {
                root = subtree;
            }
            else if (temp == parent->left)
            {
                parent->left = subtree;
            }
            else
            {
                parent->right = subtree;
            }
        }
        else
        {
            Node* replacement = temp->right;
            Node* replacementParent = temp;

            while (replacement->left != nullptr)
            {
                replacementParent = replacement;
                replacement = replacement->left;
            }

            temp->value = replacement->value;
            temp = replacement;
            if (replacementParent->left == replacement)
            {
                replacementParent->left = replacement->right;
            }
            else
            {
                replacementParent->right = replacement->right;
            }
        }

        delete temp;
        count--;
        return true;
    }

    friend void show(BST& bst);
};

void show_node(Node* subtreeroot)
{
    if (subtreeroot != nullptr)
    {
        show_node(subtreeroot->left);
        std::cout << subtreeroot->value << " ";
        show_node(subtreeroot->right);
    }
}

void show(BST& bst)
{
    show_node(bst.root);
    std::cout << std::endl;
}

int main() {
    BST bst;
    int values[25] = { 23, 117, 45, 19, 7, 13, 17, 40, 9, 11, 93, 49, 35, 8, 3, 10, 22, 77, 16, 6, 51, 57, 55, 90, 31 };

    for (int i = 0; i < 25; ++i)
    {
        bst.add(values[i]);
    }

    show(bst);

    int new_value;
    std::cout << "Enter a new integer value: ";
    std::cin >> new_value;
    bst.add(new_value);
    show(bst);

    std::cout << "Count of nodes: " << bst.count << std::endl;

    int search_value;
    std::cout << "Enter a value to search: ";
    std::cin >> search_value;

    if (bst.find(search_value))
    {
        std::cout << "Value found. Do you want to delete it enter y for yes n for no: ";
        char response;
        std::cin >> response;
        if (response == 'y') {
            if (bst.delete_node(search_value)) {
                std::cout << "Node deleted." << std::endl;
            } else {
                std::cout << "Error deleting node." << std::endl;
            }
        }
    }
    else
    {
        std::cout << "Value not found." << std::endl;
    }

    show(bst);
    std::cout << "Count of nodes: " << bst.count << std::endl;

    return 0;
}


