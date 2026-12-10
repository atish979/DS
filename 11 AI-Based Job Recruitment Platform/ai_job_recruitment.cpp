#include <iostream>
#include <string>
#include <queue>
using namespace std;

// Candidate records are arranged by unique Candidate ID in a BST.
struct Candidate
{
    int id, skillScore, interviewScore;
    string name, role;
    Candidate *left, *right;
    Candidate(int i, string n, string r, int s, int v)
        : id(i), skillScore(s), interviewScore(v), name(n), role(r), left(NULL), right(NULL) {}
};

Candidate* insertCandidate(Candidate* root, Candidate* item)
{
    if(root == NULL) return item;
    if(item->id < root->id) root->left = insertCandidate(root->left, item);
    else if(item->id > root->id) root->right = insertCandidate(root->right, item);
    else cout << "Candidate ID already exists.\n";
    return root;
}

Candidate* searchCandidate(Candidate* root, int id)
{
    if(root == NULL || root->id == id) return root;
    return id < root->id ? searchCandidate(root->left, id) : searchCandidate(root->right, id);
}

Candidate* minimum(Candidate* root)
{
    while(root && root->left) root = root->left;
    return root;
}

Candidate* removeCandidate(Candidate* root, int id)
{
    if(root == NULL) return NULL;
    if(id < root->id) root->left = removeCandidate(root->left, id);
    else if(id > root->id) root->right = removeCandidate(root->right, id);
    else
    {
        if(root->left == NULL) { Candidate* r = root->right; delete root; return r; }
        if(root->right == NULL) { Candidate* l = root->left; delete root; return l; }
        Candidate* next = minimum(root->right);
        root->id = next->id; root->name = next->name; root->role = next->role;
        root->skillScore = next->skillScore; root->interviewScore = next->interviewScore;
        root->right = removeCandidate(root->right, next->id);
    }
    return root;
}

void updateCandidate(Candidate* root)
{
    int id; cout << "Candidate ID: "; cin >> id;
    Candidate* c = searchCandidate(root, id);
    if(!c) { cout << "Candidate not found.\n"; return; }
    cout << "New name: "; cin >> c->name;
    cout << "New role: "; cin >> c->role;
    cout << "Skill score (0-100): "; cin >> c->skillScore;
    cout << "Interview score (0-100): "; cin >> c->interviewScore;
    cout << "Candidate updated.\n";
}

void preorder(Candidate* r)
{
    if(!r) return;
    cout << r->id << " - " << r->name << " (" << r->role << ")\n";
    preorder(r->left); preorder(r->right);
}
void inorder(Candidate* r)
{
    if(!r) return;
    inorder(r->left);
    cout << r->id << " - " << r->name << " (" << r->role << ")\n";
    inorder(r->right);
}
void postorder(Candidate* r)
{
    if(!r) return;
    postorder(r->left); postorder(r->right);
    cout << r->id << " - " << r->name << " (" << r->role << ")\n";
}
void levelOrder(Candidate* r)
{
    if(!r) return;
    queue<Candidate*> q; q.push(r);
    while(!q.empty())
    {
        Candidate* c = q.front(); q.pop();
        cout << c->id << " - " << c->name << "\n";
        if(c->left) q.push(c->left);
        if(c->right) q.push(c->right);
    }
}

int main()
{
    Candidate* root = NULL;
    // Priority queue ranks candidates by combined score (higher score first).
    priority_queue<pair<int,int>> ranking;
    int choice;
    do
    {
        cout << "\n--- AI-Based Job Recruitment Platform ---\n"
             << "1. Add candidate  2. Update candidate  3. Remove candidate\n"
             << "4. Search candidate  5. Candidate report traversals\n"
             << "6. Rank candidates  0. Exit\nChoice: ";
        cin >> choice;
        if(choice == 1)
        {
            int id, skill, interview; string name, role;
            cout << "Candidate ID: "; cin >> id;
            cout << "Name: "; cin >> name;
            cout << "Role: "; cin >> role;
            cout << "Skill score (0-100): "; cin >> skill;
            cout << "Interview score (0-100): "; cin >> interview;
            if(skill < 0 || skill > 100 || interview < 0 || interview > 100)
                cout << "Scores must be between 0 and 100.\n";
            else root = insertCandidate(root, new Candidate(id, name, role, skill, interview));
        }
        else if(choice == 2) updateCandidate(root);
        else if(choice == 3)
        {
            int id; cout << "Candidate ID: "; cin >> id;
            if(searchCandidate(root, id)) { root = removeCandidate(root, id); cout << "Candidate removed.\n"; }
            else cout << "Candidate not found.\n";
        }
        else if(choice == 4)
        {
            int id; cout << "Candidate ID: "; cin >> id;
            Candidate* c = searchCandidate(root, id);
            if(c) cout << c->name << " | " << c->role << " | Skills: " << c->skillScore
                       << " | Interview: " << c->interviewScore << "\n";
            else cout << "Candidate not found.\n";
        }
        else if(choice == 5)
        {
            cout << "\nPreorder:\n"; preorder(root);
            cout << "\nInorder (ID order):\n"; inorder(root);
            cout << "\nPostorder:\n"; postorder(root);
            cout << "\nLevel-order:\n"; levelOrder(root);
        }
        else if(choice == 6)
        {
            ranking = priority_queue<pair<int,int>>();
            // Traverse the BST and place each candidate's total score in the heap.
            queue<Candidate*> q;
            if(root) q.push(root);
            while(!q.empty())
            {
                Candidate* c = q.front(); q.pop();
                int total = c->skillScore + c->interviewScore;
                ranking.push({total, c->id});
                if(c->left) q.push(c->left);
                if(c->right) q.push(c->right);
            }
            cout << "Candidate ranking (score / ID):\n";
            while(!ranking.empty())
            {
                cout << ranking.top().first << " / " << ranking.top().second << "\n";
                ranking.pop();
            }
        }
    } while(choice != 0);
    return 0;
}
