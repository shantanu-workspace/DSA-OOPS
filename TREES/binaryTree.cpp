#include <iostream>

using namespace std;

class BinaryTree
{
private: 
    Node* root;  // Changed to pointer

public:
    struct Node{
        int value;
        Node *left;
        Node *right;

        Node(int val) : value(val), left(nullptr), right(nullptr) {}
    };



    // Constructor
    BinaryTree() : root(nullptr) {}
    
    // Destructor to prevent memory leaks
    ~BinaryTree() {
        destroyTree(root);
    }

    // insert elements
    void populate()
    {
        cout << "Enter the root value: ";
        int val;
        cin >> val;

        root = new Node(val);

        populate(root);
    }

    void display() {
        if (root == nullptr) {
            cout << "Tree is empty." << endl;
            return;
        }
        display(root);
        cout << endl;  // Add newline for better formatting
    }

private:
    void display(Node* node){   //this is preorder traversal
        if(node == nullptr) return;

        cout << node->value << " ";
        display(node->left);
        display(node->right);
    }

    //in future implement the inorder and the postorder traversal as well

    void populate(Node *node)  // Added return type void
    {
        if (node == nullptr)
        {
            return;
        }

        cout << "Do you want to have the left child of " << node->value << "? (y/n): ";
        char ch;
        cin >> ch;

        if (ch == 'y' || ch == 'Y')
        {
            cout << "Enter the left child value: ";  // Fixed typo "Ente"
            int val;
            cin >> val;

            node->left = new Node(val);
            populate(node->left);  // Recursively populate left subtree
        }

        cout << "Do you want to have the right child of " << node->value << "? (y/n): ";
        cin >> ch;
        if (ch == 'y' || ch == 'Y')
        {
            cout << "Enter the right child value: ";
            int val;
            cin >> val;

            node->right = new Node(val);
            populate(node->right);  // Recursively populate right subtree
        }
    }
    
    // Helper function to clean up memory
    void destroyTree(Node* node) {
        if (node != nullptr) {
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }
    }
};  // Added missing semicolon

int main()
{
    BinaryTree tree;

    tree.populate();
    cout << "Binary tree populated successfully." << endl;

    cout << "Displaying the binary tree (preorder): ";
    tree.display();

    return 0;

}