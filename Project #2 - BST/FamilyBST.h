/*
	Name: Aaron Madrigal
	Course: CMPR 131 - Fall 2026
	Date: October 24, 2026
	Assignment: Group Project #2 - Team Sakura Labs

	Collaboration:
		Matthew Montoura
		Brandon Morgado De La Rosa

	Resources/AI Tools Used:
		None
*/

#ifndef FamilyBST_H
#define FamilyBST_H

#include <string>
using namespace std;

/// Matt ///
class FamilyBST
{
public:
    struct Person
    {
        string  name;
        int     age;
        Person* Parent;
        Person* left;
        Person* right;
        
        // Constructor
        Person(string n, int a)
        : name(n), age(a), Parent(nullptr), left(nullptr), right(nullptr) {}

        // Destructor
        ~Person() {}

        // Getters and Setters
        string       getName() const    { return name; }
        void         setName(string n)  { name = n; }

        int          getAge() const     { return age; }
        void         setAge(int a)      { age = a; }
    };

private:
    // Struct Person functions
    Person* root;
    Person* findNode(Person* current, string targetName);
    void    deleteTree(Person* current);
    void    displayTreeHelper(Person* current, int level) const;

public:
	// Constructor
    FamilyBST()
    {
        root = nullptr;
    }

	// Destructor
    ~FamilyBST();


	// Getter
    Person* getRoot() const 
    { 
        return root;
    }

    bool add(string parentName, string childName, int childAge, bool isLeftChild);
    bool find(string targetName);
    void displayTree() const;
    bool remove(string targetName);
    bool update(string targetName, string newName, int newAge);

};

/// Aaron ///
// Menu Functions //
void displayMenu();
void addMember(FamilyBST& familyTree);
void findMember(FamilyBST& familyTree);
void removeMember(FamilyBST& familyTree);
void updateMember(FamilyBST& familyTree);
void displayFamilyTree(FamilyBST& familyTree);

#endif