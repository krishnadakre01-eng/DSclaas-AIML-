#include <iostream>
using namespace std;

struct Node
{
    string file;
    Node* left;
    Node* right;
};

Node* createNode(string name)
{
    Node* newNode = new Node;
    newNode->file = name;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

Node* insert(Node* root, string name)
{
    if (root == NULL)
        return createNode(name);

    if (name < root->file)
        root->left = insert(root->left, name);
    else
        root->right = insert(root->right, name);

    return root;
}

void inorder(Node* root)
{
    if (root == NULL)
        return;

    inorder(root->left);
    cout << root->file << " ";
    inorder(root->right);
}

bool search(Node* root, string name)
{
    if (root == NULL)
        return false;

    if (root->file == name)
        return true;

    if (name < root->file)
        return search(root->left, name);
    else
        return search(root->right, name);
}

int main()
{
    Node* root = NULL;

    root = insert(root, "Report");
    root = insert(root, "Notes");
    root = insert(root, "Project");
    root = insert(root, "Assignment");
    root = insert(root, "Data");

    cout << "Files in alphabetical order: ";
    inorder(root);

    string name;
    cout << "\nEnter file name to search: ";
    cin >> name;

    if (search(root, name))
        cout << "File found!";
    else
        cout << "File not found!";

    return 0;
}
