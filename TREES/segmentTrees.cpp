#include <iostream> 
#include <vector>
using namespace std;
class segmentTree
{
private:
    struct Node
    {
        int data;
        int startIndex;
        int endIndex;
        Node *left;
        Node *right;
    };

    Node *root;

    Node *construct(vector<int> &arr, int start, int end)
    {
        if (start > end)
        {
            return nullptr;
        }

        Node *node = new Node();

        node->startIndex = start;
        node->endIndex = end;

        if (start == end)
        {
            node->data = arr[start];
            node->left = nullptr;
            node->right = nullptr;
        }
        else
        {
            int mid = start + (end - start) / 2;
            node->left = construct(arr, start, mid);
            node->right = construct(arr, mid + 1, end);

            // Combine the results from the left and right children
            int leftSum = node -> left ? node->left->data : 0;
            int rightSum = node -> right ? node->right->data : 0;
            node -> data = leftSum + rightSum;
        }

        return node;
    }

public:
    segmentTree() : root(nullptr) {}

    Node* getRoot(){
        return root;
    }

    // Destructor to prevent memory leaks
    ~segmentTree()
    {
        destroyTree(root);
    }

    void destroyTree(Node *node)
    {
        if (node == nullptr)
            return;

        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

    void buildTree(vector<int> &arr)
    {
        root = construct(arr, 0, arr.size() - 1);
    }

    int addQuery(int start, int end, Node* root){
        if(root == nullptr || root -> endIndex < start || root -> startIndex > end){
            return 0;
        }

        if(root -> startIndex >= start && root -> endIndex <= end){
            return root -> data;
        } 

        int leftSum = addQuery(start, end, root -> left);
        int rightSum = addQuery(start, end, root -> right);

        return leftSum + rightSum;
    }
};

int main(){
    segmentTree st;
    vector<int> arr = {3,8,7,4,2,-3};
    
    st.buildTree(arr);
    cout << "Tree Built Successfully!" << endl;

    cout << "Sum of elements of index [2] : " << st.addQuery(2,2,st.getRoot()) << endl;

    //this approach takes O(n) time to build the tree and O(log n) time to query the sum of elements in a given range.
    //questions having pattern "sum of elements in a given range" can be solved using segment trees. 
}