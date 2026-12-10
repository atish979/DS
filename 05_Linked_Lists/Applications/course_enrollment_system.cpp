#include<iostream>
#include<string>
#include<limits>
using namespace std;

// Structure to store student information
struct Student
{
	string roll_number;
	string name;
	string department;
	string courses[10]; // Fixed array to store enrolled courses (since vectors are excluded)
	int courseCount;    // Tracks the number of enrolled courses
	Student* next;      // Pointer for linked list
	Student* hashNext;  // Pointer for hash table chaining
};

// Head pointer for the linked list
Student* head = NULL;

// Hash table configuration
const int SIZE = 10;
Student* hashTable[SIZE] = {NULL};

// Hash function to calculate the index using Roll Number
int hashFunction(string roll)
{
	int sum = 0;
	for(int i = 0; i < roll.length(); i++)
	{
		sum += roll[i];
	}
	return sum % SIZE;
}

// Function to register a new student
void registerStudent()
{
	Student* s = new Student;
	s->courseCount = 0; // Initialize course count

	cout << "Enter Roll Number: ";
	cin >> s->roll_number;

	// Calculate hash table index
	int index = hashFunction(s->roll_number);

	// Check whether the Roll Number already exists
	Student* temp = hashTable[index];
	while(temp != NULL)
	{
		if(temp->roll_number == s->roll_number)
		{
			cout << "Roll Number already exists!\n";
			delete s;
			return;
		}
		temp = temp->hashNext;
	}

	// Clear input buffer before reading strings
	cin.ignore(numeric_limits<streamsize>::max(), '\n');

	cout << "Enter Student Name: ";
	getline(cin, s->name);

	cout << "Enter Department: ";
	getline(cin, s->department);

	// Insert student at the beginning of linked list
	s->next = head;
	head = s;

	// Insert student into hash table using chaining
	s->hashNext = hashTable[index];
	hashTable[index] = s;

	cout << "\nStudent Registered Successfully!\n";
}

// Function to update student information
void updateStudentInfo()
{
	string roll;

	cout << "Enter Roll Number to Update: ";
	cin >> roll;

	// Find the corresponding hash table index
	int index = hashFunction(roll);

	// Search for the student in the hash chain
	Student* temp = hashTable[index];
	while(temp != NULL)
	{
		if(temp->roll_number == roll)
		{
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			
			cout << "Enter New Name: ";
			getline(cin, temp->name);
			
			cout << "Enter New Department: ";
			getline(cin, temp->department);
			
			cout << "\nStudent Information Updated Successfully!\n";
			return;
		}
		temp = temp->hashNext;
	}

	cout << "Student not found!\n";
}

// Function to enroll a student in a course
void enrollCourse()
{
	string roll;

	cout << "Enter Roll Number: ";
	cin >> roll;

	int index = hashFunction(roll);

	Student* temp = hashTable[index];
	while(temp != NULL)
	{
		if(temp->roll_number == roll)
		{
			if(temp->courseCount >= 10)
			{
				cout << "Maximum course limit reached!\n";
				return;
			}

			string courseID;
			cout << "Enter Course ID to Enroll: ";
			cin >> courseID;

			// Check for duplicate enrollment
			for(int i = 0; i < temp->courseCount; i++)
			{
				if(temp->courses[i] == courseID)
				{
					cout << "Already enrolled in this course!\n";
					return;
				}
			}

			temp->courses[temp->courseCount] = courseID;
			temp->courseCount++;
			cout << "\nCourse Enrolled Successfully!\n";
			return;
		}
		temp = temp->hashNext;
	}

	cout << "Student not found!\n";
}

// Function to withdraw a student from a course
void withdrawCourse()
{
	string roll;

	cout << "Enter Roll Number: ";
	cin >> roll;

	int index = hashFunction(roll);

	Student* temp = hashTable[index];
	while(temp != NULL)
	{
		if(temp->roll_number == roll)
		{
			string courseID;
			cout << "Enter Course ID to Withdraw: ";
			cin >> courseID;

			int foundIndex = -1;
			for(int i = 0; i < temp->courseCount; i++)
			{
				if(temp->courses[i] == courseID)
				{
					foundIndex = i;
					break;
				}
			}

			if(foundIndex != -1)
			{
				// Shift remaining courses to fill the gap
				for(int i = foundIndex; i < temp->courseCount - 1; i++)
				{
					temp->courses[i] = temp->courses[i + 1];
				}
				temp->courseCount--;
				cout << "\nCourse Withdrawn Successfully!\n";
			}
			else
			{
				cout << "Student is not enrolled in this course!\n";
			}
			return;
		}
		temp = temp->hashNext;
	}

	cout << "Student not found!\n";
}

// Function to remove a student record completely
void removeStudent()
{
	string roll;

	cout << "Enter Roll Number to Remove: ";
	cin >> roll;

	int index = hashFunction(roll);

	// 1. Remove from Hash Table
	Student* currHash = hashTable[index];
	Student* prevHash = NULL;
	bool found = false;

	while(currHash != NULL)
	{
		if(currHash->roll_number == roll)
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
		cout << "Student not found!\n";
		return;
	}

	// 2. Remove from Linked List
	Student* currList = head;
	Student* prevList = NULL;

	while(currList != NULL)
	{
		if(currList->roll_number == roll)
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
			cout << "\nStudent Record Removed Successfully!\n";
			return;
		}
		prevList = currList;
		currList = currList->next;
	}
}

// Function to display all registered students
void displayStudents()
{
	Student* temp = head;

	// Check whether the linked list is empty
	if(temp == NULL)
	{
		cout << "No student records available.\n";
		return;
	}

	cout << "\n--- All Student Records ---\n";

	// Traverse the linked list and display student details
	while(temp != NULL)
	{
		cout << "\nRoll Number: " << temp->roll_number << endl;
		cout << "Name: " << temp->name << endl;
		cout << "Department: " << temp->department << endl;
		
		cout << "Enrolled Courses: ";
		if(temp->courseCount == 0)
		{
			cout << "None";
		}
		else
		{
			for(int i = 0; i < temp->courseCount; i++)
			{
				cout << temp->courses[i];
				if(i < temp->courseCount - 1) cout << ", ";
			}
		}
		cout << endl;

		temp = temp->next;
	}
}

// Main function: Controls the university management menu
int main()
{
	int choice;

	do
	{
		cout << "\n--- University Student Registration System ---\n";
		cout << "1. Register Student\n";
		cout << "2. Update Student Info\n";
		cout << "3. Enroll in Course\n";
		cout << "4. Withdraw from Course\n";
		cout << "5. Remove Student Record\n";
		cout << "6. Display All Students\n";
		cout << "7. Exit\n";
		cout << "Enter your choice: ";

		cin >> choice;

		// Perform operation according to user's choice
		switch(choice)
		{
			case 1:
				registerStudent();
				break;

			case 2:
				updateStudentInfo();
				break;

			case 3:
				enrollCourse();
				break;

			case 4:
				withdrawCourse();
				break;

			case 5:
				removeStudent();
				break;

			case 6:
				displayStudents();
				break;

			case 7:
				cout << "Thank you...!\n";
				break;

			default:
				cout << "Invalid choice!\n";
		}
	}
	while(choice != 7);

	return 0;
}
