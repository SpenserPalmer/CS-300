// CS 300 - Project Two
// ABCU Advising Assistance Program
// Author: Spenser Palmer

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

//stores individual course info
struct Course {
    string courseNumber;
    string courseName;
    vector<string> prerequisites;
};

//represents a node in binary search tree
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(Course newCourse) {
        course = newCourse;
        left = nullptr;
        right = nullptr;
    }
};

//binary search tree used to store course objects
class BinarySearchTree {
    private:
        Node* root;

public:
    BinarySearchTree();
    ~BinarySearchTree();
    void Swap(BinarySearchTree& other);

    void Insert(Course course);
    Course* Search(string courseNumber);
    void PrintCourseList();

private:
    void InsertNode(Node* node, Course course);
    void InOrder(Node* node);
    void DestroyTree(Node* node);
};

//initialize empty binary search tree
BinarySearchTree::BinarySearchTree() {
    root = nullptr;
}

//destroy tree and release allocated memory
BinarySearchTree::~BinarySearchTree() {
    DestroyTree(root);
}

//delete all nodes in the tree
void BinarySearchTree::DestroyTree(Node* node) {
    if (node != nullptr) {
        DestroyTree(node->left);
        DestroyTree(node->right);
        delete node;
    }
}

//insert course into binary search tree
void BinarySearchTree::Insert(Course course) {
    //create root if tree is empty
    if (root == nullptr) {
        root = new Node(course);
    }
    else {
        InsertNode(root, course);
    }
}

//locate correct insertion
void BinarySearchTree::InsertNode(Node* node, Course course) {
    //insert smaller course numbers into left subtree
    if (course.courseNumber < node->course.courseNumber) {
        if (node->left == nullptr) {
            node->left = new Node(course);
        }
        else {
            InsertNode(node->left, course);
        }
    }

    //insert larger course numbers into right subtree
    else if (course.courseNumber > node->course.courseNumber) {
        if (node->right == nullptr) {
            node->right = new Node(course);
        }
        else {
            InsertNode(node->right, course);
        }
    }
}

Course* BinarySearchTree::Search(string courseNumber) {
    Node* current = root;

    while (current != nullptr) {
        //return course if  match is found
        if (courseNumber == current->course.courseNumber) {
            return &current->course;
        }

        //search left subtree
        else if (courseNumber < current->course.courseNumber) {
            current = current->left;
        }

        //search right subtree
        else {
            current = current->right;
        }
    }

    //course not found
    return nullptr;
}

//show all courses in alphanumeric order
void BinarySearchTree::PrintCourseList() {
    InOrder(root);
}

//traverse tree in alphanumeric order
void BinarySearchTree::InOrder(Node* node) {
    if (node != nullptr) {
        InOrder(node->left);

        cout << node->course.courseNumber << ", "
             << node->course.courseName << endl;

        InOrder(node->right);
    }
}

//exchange contents of two binary search trees
void BinarySearchTree::Swap(BinarySearchTree& other) {
    swap(root, other.root);
}

//read/validate course data from CSV file
bool LoadCourses(string fileName, BinarySearchTree& tree) {
    ifstream file(fileName);

    //verify that file opened
    if (!file.is_open()) {
        cout << "Error: Unable to open file." << endl;
        return false;
    }

    BinarySearchTree temporaryTree;
    vector<Course> courses;
    string line;

    //read each line of CSV file
    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        if (line.empty()) {
            continue;
        }

        stringstream lineStream(line);
        Course course;
        string prerequisite;

        //get course number/title
        getline(lineStream, course.courseNumber, ',');
        getline(lineStream, course.courseName, ',');

        //verify req. fields are present
        if (course.courseNumber.empty() ||
           course.courseName.empty()) {
            cout << "Error: Invalid course data." << endl;
            return false;
           }

        //check for duplicate course numbers
        if (temporaryTree.Search(course.courseNumber) != nullptr) {
            cout << "Error: Duplicate course number." << endl;
            return false;
        }

        //get all nonempty prerequisites
        while (getline(lineStream, prerequisite, ',')) {
            if (!prerequisite.empty()) {
                course.prerequisites.push_back(prerequisite);
            }
        }

        temporaryTree.Insert(course);
        courses.push_back(course);
    }

    file.close();

    if (courses.empty()) {
        cout << "Error: No courses found in file." << endl;
        return false;
    }

    //verify every prerequisite exists in tree
    for (const Course& course : courses) {
        for (const string& prerequisite : course.prerequisites) {
            if (temporaryTree.Search(prerequisite) == nullptr) {
                cout << "Error: Invalid prerequisite: "
                     << prerequisite << endl;
                return false;
            }
        }
    }

    //replace main tree after validation success
    tree.Swap(temporaryTree);

    cout << courses.size()
         << " courses loaded successfully." << endl;

    return true;
}

//show info and prerequisites for a specific course
void PrintCourse(string courseNumber, BinarySearchTree& tree) {
    //convert course number to uppercase
    transform(courseNumber.begin(), courseNumber.end(),
              courseNumber.begin(),
              [](unsigned char character) {
                return toupper(character);
              });

    Course* course = tree.Search(courseNumber);

    if (course == nullptr) {
        cout << "Error: Course not found." << endl;
        return;
    }

    //show course number/title
    cout << course->courseNumber << ", "
         << course->courseName << endl;

    if (course->prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
    }
    else {
        cout << "Prerequisites:" << endl;

        //get info for each prerequisite
        for (const string& prerequisite : course->prerequisites) {
            Course* prerequisiteCourse = tree.Search(prerequisite);

            if (prerequisiteCourse != nullptr) {
                cout << "  " << prerequisiteCourse->courseNumber
                     << ", " << prerequisiteCourse->courseName
                     << endl;
            }
        }
    }

}

//show available menu options
void ShowMenu() {
    cout << endl;
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit" << endl;
    cout << endl;
    cout << "What would you like to do?";
}

//main function
int main() {
    BinarySearchTree tree;
    bool dataLoaded = false;
    string choice;
    string fileName;
    string courseNumber;

    cout << "Welcome to the course planner." << endl;

    //continue showing menu until user exits
    while (true) {
        ShowMenu();

        if (!getline(cin, choice)) {
            break;
        }

        //load course data from a file
        if (choice == "1") {
            cout << "Enter the course data filename: ";
            getline(cin, fileName);

            if (LoadCourses(fileName, tree)) {
                dataLoaded = true;
            }
        }

        //show sorted course list
        else if (choice == "2") {
            if (dataLoaded) {
                cout << "Here is a sample schedule:" << endl;
                cout << endl;
                tree.PrintCourseList();
            }
            else {
                cout << "Error: Please load the course data first."
                     << endl;
            }
        }

        //show info for an individual course
        else if (choice == "3") {
            if (dataLoaded) {
                cout << "What course do you want to know about? ";
                getline(cin, courseNumber);

                PrintCourse(courseNumber, tree);
            }
            else {
                cout << "Error: Please load the course data first."
                     << endl;
            }
        }

        //exit program
        else if (choice == "9") {
            break;
        }

        //handle invalid menu picks
        else {
            cout << choice << " is not a valid option." << endl;
        }
    }
    
    cout << "Thank you for using the course planner!" << endl;

    return 0;
}