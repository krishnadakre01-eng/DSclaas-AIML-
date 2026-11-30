#include <iostream>
using namespace std;

struct Node
{
    string folder;
    Node* left;
    Node* right;
};

Node* createFolder(string name)
{
    Node* newNode = new Node;
    newNode->folder = name;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

void preorder(Node* root)
{
    if (root == NULL)
        return;

    cout << root->folder << " ";
    preorder(root->left);
    preorder(root->right);
}

bool search(Node* root, string name)
{
    if (root == NULL)
        return false;

    if (root->folder == name)
        return true;

    return search(root->left, name) ||
           search(root->right, name);
}

int main()
{
    Node* root = createFolder("Main");

    root->left = createFolder("Documents");
    root->right = createFolder("Pictures");

    root->left->left = createFolder("College");
    root->left->right = createFolder("Projects");

    cout << "Folder Structure (Preorder): ";
    preorder(root);

    string name;
    cout << "\nEnter folder to search: ";
    cin >> name;

    if (search(root, name))
        cout << "Folder found!";
    else
        cout << "Folder not found";

    return 0;
}
