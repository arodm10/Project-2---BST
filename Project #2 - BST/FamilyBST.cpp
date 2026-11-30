/*
	Name: Aaron Madrigal
	Course: CMPR 131 - Fall 2026
	Date: October 24, 2026
	Assignment: Group Project #2 - Team Sakura Labs

	Collaboration:
		Matthew Montoura
		Brandon Morgado De La Rosa

	Resources/AI Tools Used:
		- ChatGPT for compiler errors and debugging
*/

#include <iostream>
#include <iomanip>
#include <string>
#include "FamilyBST.h"
#include "tools.h"

using namespace std;

// ============================================================
// Constructors / Destructor
// ============================================================

/// Brandon ///
FamilyBST::Person* FamilyBST::findNode(Person* current, string targetName)
{
    // Base case: if current is nullptr, return nullptr
    if (current == nullptr)
        return nullptr;


    // If the current node's name matches the target name, return the current node
    if (targetName == current->name)
        return current;


    // Recursively search the left and right subtrees
    Person* found 
        = findNode(current->left, targetName);

    if (found != nullptr)
        return found;


    // If not found in the left subtree, search the right subtree
    return findNode(current->right, targetName);
}

/// Matt ///
FamilyBST::~FamilyBST()
{
    deleteTree(root);
	root = nullptr;
}

/// Aaron ///
void FamilyBST::deleteTree(Person* current)
{   
    // Base case
    if (current == nullptr) 
        return;

	// Recursively delete left and right subtrees
    deleteTree(current->left);
    deleteTree(current->right);

    delete current;
}

/// Matt ///
bool FamilyBST::add(string parentName, string childName, int childAge, bool isLeftChild)
{
	// Base case - if the tree is empty, create the root node
    if (root == nullptr) 
    {
        root = new Person(childName, childAge);
        return true;
    }

    // Check for duplicate names
    if (findNode(root, childName) != nullptr)
    {
        return false;
    }

	// Find the parent node, if it exists, 
    // add the child node to the left or 
    // right based on isLeftChild
    Person* parentNode = findNode(root, parentName);

    if (parentNode == nullptr) 
    {
        cout << "Parent not found." << endl;
        return false;
    }

    // If it exists, add the child node to 
    // the left or right based on isLeftChild

    Person* newChild = new Person(childName, childAge);
    newChild->Parent = parentNode;

    if (isLeftChild && parentNode->left == nullptr) 
    {
        parentNode->left = newChild;
        return true;
    }

    else if (!isLeftChild && parentNode->right == nullptr) 
    {
        parentNode->right = newChild;
        return true;
    }

    delete newChild;
    return false;
}

/// Matt ///
bool FamilyBST::find(string targetName)
{
    return findNode(root, targetName);
}

/// Brandon ///
// Remove only leaf nodes to preserve family relationships.
bool FamilyBST::remove(string targetName)
{
    Person* node = findNode(root, targetName);

    if (node == nullptr || node->left != nullptr || node->right != nullptr)
        return false;

    if (node == root)
        root = nullptr;
    else if (node->Parent->left == node)
        node->Parent->left = nullptr;
    else
        node->Parent->right = nullptr;

    delete node;
    return true;
}

/// Brandon ///
bool FamilyBST::update(string targetName, string newName, int newAge) {

    // Check if the member exists
    Person* member = findNode(root, targetName);

    if (member == nullptr) {
        return false;
    }

    // Prevent two members from having the same name
    Person* existing = findNode(root, newName);

    if (existing != nullptr && existing != member) {
        return false;
    }

	// Update the member's name and age
    member->setName(newName);
    member->setAge(newAge);

    return true;
}

// ============================================================
// Helper Functions

/// Brandon ///
void FamilyBST::displayTreeHelper(Person* current, int level) const{
	
    // Base case
    if (current == nullptr) {
        return;
    }

	// Indent based on the level of the node
    for (int i = 0; i < level; i++) {
        cout << "    ";
    }

	// Recursively display the current node's name and age
    cout << current->name
        << " (Age: " << current->age << ")"
        << endl;

    displayTreeHelper(current->left, level + 1);
    displayTreeHelper(current->right, level + 1);
}

/// Brandon ///
void FamilyBST::displayTree() const
{
    // Check if tree is empty
    if (root == nullptr)
    {
        cout << "Family tree is empty." << endl;
        indent();

        return;
    }

    // Display tree recursively with helper
    displayTreeHelper(root, 0);
}

// ============================================================
// Menu Functions

/// Aaron ///
void displayMenu()
{
    // Title
    for (int count = 0; count <= 13; count++)   // For loop to put border around title
    {
        cout << "*";

        if (count == 6)
            cout << " Family Tree Menu ";
    }

    indent();

    for (int count = 0; count <= 31; count++)
		cout << "-";

    indent(2);

    // Menu options
    cout << "1. Add a Family Member" << endl;
	cout << "2. Find Family Member" << endl;
	cout << "3. Remove Family Member" << endl;
    cout << "4. Update Family Member" << endl;
	cout << "5. Display family tree" << endl;
	cout << "-1. Exit" << endl;

	indent();
}

/// Brandon ///
void addMember(FamilyBST& familyTree)
{
	// Get user input for the new family member
    string childName 
        = getLine("Enter family member's name: ");

    int childAge 
        = getBoundedInt("Enter age: ", 0, 120);

	string parentName = "";
	bool isLeftChild = true;

	// If there the there is a root, get the parent name and position
    if (familyTree.getRoot() != nullptr)
    {
        parentName
            = getLine("Enter parent's name: ");

		// Check if the parent exists in the tree
        if (!familyTree.find(parentName))
        {
            cout << "Parent not found." << endl;
            indent();
            return;
        }

        int position
            = getBoundedInt("Enter position (1 = Left, 2 = Right): ", 1, 2);

        // Determine if the new member is a left or right child
        isLeftChild
            = (position == 1);
    }

    indent();


	// Add the new family member to the tree
    if (familyTree.add(parentName, childName, childAge, isLeftChild))
    {
        cout << "Family member added successfully!" << endl;
    }
    else
    {
        cout << "Failed to add family member." << endl;
    }

    indent();
}

/// Aaron ///
void findMember(FamilyBST& familyTree)
{
	// Get user input for the family member to find
	string targetName 
        = getLine("Enter family member's name to find: ");

    indent();

	// Search for the family member in the tree
    if (familyTree.find(targetName))
    {
        cout << "Found " << targetName << endl;
    }

    // Show target name does not exist if not found
    else
    {
        cout << "Family member " << targetName << " does not exist" << endl;
    }

    indent();
}

/// Brandon ///
void removeMember(FamilyBST& familyTree)
{
	// Get user input for the family member to remove
    string childName = getLine("Enter family member's name you want to delete/remove: ");

    // Remove if found returns true
    if (familyTree.remove(childName)) {
        cout << "Family member removed successfully!" << endl;
    }
    else {
        cout << "Failed to remove family member." << endl;
    }

    indent();
}

/// Brandon ///
void updateMember(FamilyBST& familyTree)
{
    string oldName = getLine("Enter family member's name to update: ");
    string newName = getLine("Enter new name: ");
    int newAge = getBoundedInt("Enter new age: ", 0, 120);

    if (familyTree.update(oldName, newName, newAge)) {
        cout << "Family member updated successfully!" << endl;
    }
    else {
        cout << "Failed to update family member" << endl;
    }

    indent();
}

/// Brandon ///
void displayFamilyTree(FamilyBST& familyTree)
{
    cout << "\n======== FAMILY TREE ========" << endl;

    familyTree.displayTree();

    cout << "==============================" << endl;

    indent(3);
}
