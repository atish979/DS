#include <iostream>
#include <string>
#include <queue>
using namespace std;

// Product records are stored in a BST using Product ID.
struct Product
{
    int id, quantity;
    string name;
    Product *left, *right;
    Product(int i, string n, int q) : id(i), quantity(q), name(n), left(NULL), right(NULL) {}
};

Product* insertProduct(Product* root, int id, string name, int quantity)
{
    if(root == NULL) return new Product(id, name, quantity);
    if(id < root->id) root->left = insertProduct(root->left, id, name, quantity);
    else if(id > root->id) root->right = insertProduct(root->right, id, name, quantity);
    else { root->name = name; root->quantity = quantity; cout << "Existing product updated.\n"; }
    return root;
}
Product* searchProduct(Product* root, int id)
{
    if(!root || root->id == id) return root;
    return id < root->id ? searchProduct(root->left, id) : searchProduct(root->right, id);
}
void inorder(Product* root)
{
    if(!root) return;
    inorder(root->left);
    cout << root->id << " | " << root->name << " | Stock: " << root->quantity << "\n";
    inorder(root->right);
}
void preorder(Product* root)
{
    if(!root) return;
    cout << root->id << " ";
    preorder(root->left); preorder(root->right);
}
void postorder(Product* root)
{
    if(!root) return;
    postorder(root->left); postorder(root->right);
    cout << root->id << " ";
}
void levelOrder(Product* root)
{
    if(!root) return;
    queue<Product*> q; q.push(root);
    while(!q.empty())
    {
        Product* p = q.front(); q.pop(); cout << p->id << " ";
        if(p->left) q.push(p->left);
        if(p->right) q.push(p->right);
    }
}

int main()
{
    Product* root = NULL;
    // Smaller quantity means a more urgent restocking request.
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> restock;
    int choice;
    do
    {
        cout << "\n--- Smart Warehouse Inventory ---\n"
             << "1. Add/update product  2. Search product  3. Display inventory\n"
             << "4. Show tree traversals  5. Add restocking request\n"
             << "6. Process most urgent restocking request  0. Exit\nChoice: ";
        cin >> choice;
        if(choice == 1)
        {
            int id, quantity; string name;
            cout << "Product ID: "; cin >> id;
            cout << "Product name: "; cin >> name;
            cout << "Quantity: "; cin >> quantity;
            if(quantity < 0) cout << "Quantity cannot be negative.\n";
            else root = insertProduct(root, id, name, quantity);
        }
        else if(choice == 2)
        {
            int id; cout << "Product ID: "; cin >> id;
            Product* p = searchProduct(root, id);
            if(p) cout << p->id << " | " << p->name << " | Stock: " << p->quantity << "\n";
            else cout << "Product not found.\n";
        }
        else if(choice == 3) inorder(root);
        else if(choice == 4)
        {
            cout << "Preorder: "; preorder(root);
            cout << "\nInorder: "; inorder(root);
            cout << "Postorder: "; postorder(root);
            cout << "Level-order: "; levelOrder(root); cout << "\n";
        }
        else if(choice == 5)
        {
            int id; cout << "Product ID to restock: "; cin >> id;
            Product* p = searchProduct(root, id);
            if(!p) cout << "Product not found. Add it to inventory first.\n";
            else { restock.push({p->quantity, id}); cout << "Restocking request queued.\n"; }
        }
        else if(choice == 6)
        {
            if(restock.empty()) cout << "No pending restocking requests.\n";
            else
            {
                int id = restock.top().second; restock.pop();
                Product* p = searchProduct(root, id);
                if(p) cout << "Restock product " << p->name << " (ID " << id
                           << "), current stock: " << p->quantity << "\n";
            }
        }
    } while(choice != 0);
    return 0;
}
