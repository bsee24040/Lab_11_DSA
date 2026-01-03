#include<iostream>
using namespace std;
//making struct of node 
struct node {
    int height, data;//for data and height of tree
    node* left;//for right
    node* right;//for left
};
// creating newnode to 
node* newnode(int val) {
    node* Node = new node();//making new node here
    Node->data = val;//for values
    Node->left = nullptr;//for left
    Node->right = nullptr;//data for right
    Node->height = 1;//our height start from 1
    return Node;
}
//making function to get height of node
int getheight(node* root) {
    if (root == nullptr)return 0;//making check if root null return zero
    else { return root->height; }
}
//making function to balance 
int getbalance(node* root) {
    if (root == nullptr)return 0;//making check if root null return zero
    return getheight(root->left) - getheight(root->right);
}
//function to get maximum
int max(int a, int b) {
    if (a > b)return a;
    else return b;
}
//right rotation ll case
node* rightrot(node* y) {
    node* x = y->left;//logic inspired by MA
    node* t = x->right;
    x->right = y;
    y->left = t;
    y->height = max(getheight(y->left), getheight(y->right)) + 1;
    x->height = max(getheight(x->left), getheight(x->right)) + 1;
    return x;
}//left rotation rr case
node* leftrot(node* x) {
    node* y = x->right;//logic inspired by MA
    node* t = y->left;
    y->right = x;
    x->left = t;
    x->height = max(getheight(x->left), getheight(x->right)) + 1;
    y->height = max(getheight(y->left), getheight(y->right)) + 1;
    return y;
}
//insert node
node*insert(node*root,int key){
//insertion here
    if (root == nullptr)return newnode(key);
    if (key < root->data)
       root->left = insert(root->left, key);
    else if (key > root->data)
       root->right = insert(root->right, key);
    else
    {cout << "same value does not allowed\n";
        return root;}
    root->height = 1 + max(getheight(root->left),//update height
        getheight(root->right));
    int balance = getbalance(root);//get balance 
    //llcase 
    if (balance > 1 && key < root->left->data)
        return rightrot(root);
    // RR Case
    if (balance < -1 && key > root->right->data)
        return leftrot(root);
    // LR Case
    if (balance > 1 && key > root->left->data)
    { root->left = leftrot(root->left);
        return rightrot(root); }
    // RL Case
    if (balance < -1 && key < root->right->data)
    {root->right = rightrot(root->right);
        return leftrot(root);
    }return root;}
// inorder travesel
void inorder(node* root) {
    if (root == nullptr)return;
    else {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}
int main()
{
    node* root =nullptr;
    int choice, val;
    do{
        cout << "-----------Menu-----------\n";
        cout << "1. Insert node\n";
        cout << "2. inorder traversal\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice)
        {case 1:
            cout << "Enter value to insert: ";
            cin >> val;
            root = insert(root, val);
            break;

    case 2:
            if (root == nullptr)
                cout << "Tree is empty!\n";
            else
            { cout << "Inorder Traversal: ";
                inorder(root);
                cout << endl; }
            break;

    case 3:cout << "Exiting program...\n";
            break;
         default:
            cout << "Invalid choice\n";
        }
    } while (choice != 3);
    return 0;
}
