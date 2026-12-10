#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <limits>
using namespace std;

// A tree node represents one directory or folder.
struct Folder
{
    string name;
    vector<Folder*> children;
    Folder(string value) : name(value) {}
};

// A BST node stores a file and its size, ordered by file name.
struct File
{
    string name;
    long long size;
    File *left, *right;
    File(string n, long long s) : name(n), size(s), left(NULL), right(NULL) {}
};

Folder* createFolder(string name)
{
    return new Folder(name);
}

void displayTree(Folder* root, int level = 0)
{
    if(root == NULL) return;
    cout << string(level * 2, ' ') << "|- " << root->name << endl;
    for(Folder* child : root->children) displayTree(child, level + 1);
}

Folder* findFolder(Folder* root, const string& name)
{
    if(root == NULL || root->name == name) return root;
    for(Folder* child : root->children)
    {
        Folder* found = findFolder(child, name);
        if(found != NULL) return found;
    }
    return NULL;
}

void addFolder(Folder* root)
{
    string parent, name;
    cout << "Parent folder: "; cin >> parent;
    Folder* p = findFolder(root, parent);
    if(p == NULL) { cout << "Parent folder not found.\n"; return; }
    cout << "New folder name: "; cin >> name;
    if(findFolder(root, name) != NULL) { cout << "Folder name already exists.\n"; return; }
    p->children.push_back(createFolder(name));
    cout << "Folder created.\n";
}

void deleteFolder(Folder* root)
{
    string parent, name;
    cout << "Parent folder: "; cin >> parent;
    cout << "Folder to delete: "; cin >> name;
    Folder* p = findFolder(root, parent);
    if(p == NULL) { cout << "Parent folder not found.\n"; return; }
    for(size_t i = 0; i < p->children.size(); i++)
    {
        if(p->children[i]->name == name)
        {
            // Remove the complete sub-tree.
            vector<Folder*> pending{p->children[i]};
            while(!pending.empty())
            {
                Folder* current = pending.back(); pending.pop_back();
                for(Folder* child : current->children) pending.push_back(child);
                delete current;
            }
            p->children.erase(p->children.begin() + i);
            cout << "Folder and its contents deleted.\n";
            return;
        }
    }
    cout << "Folder not found under that parent.\n";
}

File* insertFile(File* root, string name, long long size)
{
    if(root == NULL) return new File(name, size);
    if(name < root->name) root->left = insertFile(root->left, name, size);
    else if(name > root->name) root->right = insertFile(root->right, name, size);
    else root->size = size;
    return root;
}

File* searchFile(File* root, const string& name)
{
    if(root == NULL || root->name == name) return root;
    return name < root->name ? searchFile(root->left, name) : searchFile(root->right, name);
}

File* minimum(File* root)
{
    while(root && root->left) root = root->left;
    return root;
}

File* deleteFile(File* root, const string& name)
{
    if(root == NULL) return NULL;
    if(name < root->name) root->left = deleteFile(root->left, name);
    else if(name > root->name) root->right = deleteFile(root->right, name);
    else
    {
        if(root->left == NULL) { File* r = root->right; delete root; return r; }
        if(root->right == NULL) { File* l = root->left; delete root; return l; }
        File* successor = minimum(root->right);
        root->name = successor->name; root->size = successor->size;
        root->right = deleteFile(root->right, successor->name);
    }
    return root;
}

void inorder(File* root)
{
    if(root == NULL) return;
    inorder(root->left);
    cout << root->name << " (" << root->size << " KB)\n";
    inorder(root->right);
}
void preorder(File* root)
{
    if(root == NULL) return;
    cout << root->name << " ";
    preorder(root->left); preorder(root->right);
}
void postorder(File* root)
{
    if(root == NULL) return;
    postorder(root->left); postorder(root->right);
    cout << root->name << " ";
}
void levelOrder(File* root)
{
    if(root == NULL) return;
    queue<File*> q; q.push(root);
    while(!q.empty())
    {
        File* f = q.front(); q.pop(); cout << f->name << " ";
        if(f->left) q.push(f->left);
        if(f->right) q.push(f->right);
    }
}

int main()
{
    Folder* root = createFolder("Root");
    File* files = NULL;
    // Larger priority number means the task should be processed sooner.
    priority_queue<pair<int,string>> tasks;
    int choice;
    do
    {
        cout << "\n--- Smart File and Folder Management ---\n"
             << "1. Create folder  2. Delete folder  3. Display directory tree\n"
             << "4. Add/update file  5. Search file  6. Delete file\n"
             << "7. List files (Inorder)  8. Tree traversals  9. Add priority task\n"
             << "10. Process highest-priority task  0. Exit\nChoice: ";
        cin >> choice;
        if(choice == 1) addFolder(root);
        else if(choice == 2) deleteFolder(root);
        else if(choice == 3) displayTree(root);
        else if(choice == 4)
        {
            string name; long long size;
            cout << "File name: "; cin >> name;
            cout << "Size in KB: "; cin >> size;
            files = insertFile(files, name, size);
        }
        else if(choice == 5)
        {
            string name; cout << "File name: "; cin >> name;
            File* f = searchFile(files, name);
            if(f) cout << f->name << " - " << f->size << " KB\n";
            else cout << "File not found.\n";
        }
        else if(choice == 6)
        {
            string name; cout << "File name: "; cin >> name;
            files = deleteFile(files, name);
        }
        else if(choice == 7) inorder(files);
        else if(choice == 8)
        {
            cout << "Preorder: "; preorder(files);
            cout << "\nInorder: "; inorder(files);
            cout << "Postorder: "; postorder(files);
            cout << "\nLevel-order: "; levelOrder(files); cout << "\n";
        }
        else if(choice == 9)
        {
            int priority; string task;
            cout << "Priority (larger = more urgent): "; cin >> priority;
            cout << "Task name (one word): "; cin >> task;
            tasks.push({priority, task});
        }
        else if(choice == 10)
        {
            if(tasks.empty()) cout << "No pending tasks.\n";
            else { cout << "Processing: " << tasks.top().second << "\n"; tasks.pop(); }
        }
    } while(choice != 0);
    return 0;
}
