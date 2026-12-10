#include<iostream>
#include<string>
#include<limits>
using namespace std;

// Structure to store product information
struct Product
{
	int product_id;
	string name;
	double price;
	int stock_quantity;
	Product* next;      // Pointer for linked list
	Product* hashNext;  // Pointer for hash table chaining
};

// Head pointer for the linked list
Product* head = NULL;

// Hash table configuration
const int SIZE = 10;
Product* hashTable[SIZE] = {NULL};

// Hash function to calculate the index using product ID
int hashFunction(int id)
{
	return id % SIZE;
}

// Function to add a new product
void addProduct()
{
	Product* p = new Product;

	cout << "Enter Product ID: ";
	cin >> p->product_id;

	// Calculate hash table index
	int index = hashFunction(p->product_id);

	// Check whether the product ID already exists
	Product* temp = hashTable[index];
	while(temp != NULL)
	{
		if(temp->product_id == p->product_id)
		{
			cout << "Product ID already exists!\n";
			delete p;
			return;
		}
		temp = temp->hashNext;
	}

	// Clear input buffer before reading strings
	cin.ignore(numeric_limits<streamsize>::max(), '\n');

	cout << "Enter Product Name: ";
	getline(cin, p->name);

	cout << "Enter Price: ";
	cin >> p->price;

	cout << "Enter Stock Quantity: ";
	cin >> p->stock_quantity;

	// Insert product at the beginning of linked list
	p->next = head;
	head = p;

	// Insert product into hash table using chaining
	p->hashNext = hashTable[index];
	hashTable[index] = p;

	cout << "\nProduct Added Successfully!\n";
}

// Function to update an existing product
void updateProduct()
{
	int id;

	cout << "Enter Product ID to Update: ";
	cin >> id;

	// Find the corresponding hash table index
	int index = hashFunction(id);

	// Search for the product in the hash chain
	Product* temp = hashTable[index];
	while(temp != NULL)
	{
		if(temp->product_id == id)
		{
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			
			cout << "Enter New Name: ";
			getline(cin, temp->name);
			
			cout << "Enter New Price: ";
			cin >> temp->price;
			
			cout << "Enter New Stock Quantity: ";
			cin >> temp->stock_quantity;
			
			cout << "\nProduct Updated Successfully!\n";
			return;
		}
		temp = temp->hashNext;
	}

	cout << "Product not found!\n";
}

// Function to remove a discontinued product
void removeProduct()
{
	int id;

	cout << "Enter Product ID to Remove: ";
	cin >> id;

	int index = hashFunction(id);

	// 1. Remove from Hash Table
	Product* currHash = hashTable[index];
	Product* prevHash = NULL;
	bool found = false;

	while(currHash != NULL)
	{
		if(currHash->product_id == id)
		{
			found = true;
			if(prevHash == NULL)
			{
				hashTable[index] = currHash->hashNext;
			}
			else
			{
				prevHash->hashNext = currHash->hashNext;
			}
			break;
		}
		prevHash = currHash;
		currHash = currHash->hashNext;
	}

	if(!found)
	{
		cout << "Product not found!\n";
		return;
	}

	// 2. Remove from Linked List
	Product* currList = head;
	Product* prevList = NULL;

	while(currList != NULL)
	{
		if(currList->product_id == id)
		{
			if(prevList == NULL)
			{
				head = currList->next;
			}
			else
			{
				prevList->next = currList->next;
			}
			
			// Delete the node from memory
			delete currList; 
			cout << "\nProduct Removed Successfully!\n";
			return;
		}
		prevList = currList;
		currList = currList->next;
	}
}

// Function to display all registered products
void displayProducts()
{
	Product* temp = head;

	// Check whether the linked list is empty
	if(temp == NULL)
	{
		cout << "No products in the catalog.\n";
		return;
	}

	cout << "\n--- All Products ---\n";

	// Traverse the linked list and display product details
	while(temp != NULL)
	{
		cout << "\nProduct ID: " << temp->product_id << endl;
		cout << "Name: " << temp->name << endl;
		cout << "Price: $" << temp->price << endl;
		cout << "Stock: " << temp->stock_quantity << endl;

		temp = temp->next;
	}
}

// Main function: Controls the e-commerce management menu
int main()
{
	int choice;

	do
	{
		cout << "\n--- E-Commerce Product Catalog ---\n";
		cout << "1. Add Product\n";
		cout << "2. Update Product\n";
		cout << "3. Remove Product\n";
		cout << "4. Display All Products\n";
		cout << "5. Exit\n";
		cout << "Enter your choice: ";

		cin >> choice;

		// Perform operation according to user's choice
		switch(choice)
		{
			case 1:
				addProduct();
				break;

			case 2:
				updateProduct();
				break;

			case 3:
				removeProduct();
				break;

			case 4:
				displayProducts();
				break;

			case 5:
				cout << "Thank you...!\n";
				break;

			default:
				cout << "Invalid choice!\n";
		}
	}
	while(choice != 5);

	return 0;
}
