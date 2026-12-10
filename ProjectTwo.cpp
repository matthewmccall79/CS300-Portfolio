//==================================================================================================
// Name			: ProjectTwo.cpp
// Author		: Matthew McCall
// Course		: CS 300 - Data Structures and Algorithms: Analysis and Design
// Assignment	: Project Two - ABCU Advising Assistance Program
// Date			: December 9, 2026
// Description	: This file loads ABCU course data from a CSV file into a binary search tree. It
//				  prints every course in alphanumeric order and prints the title and prerequisites
//				  of a single course. The particular design follows my Project One pseudocode; 
//				  ValidateFile->LoadCourses->Menu->SearchCourse / FindCourse, with the tree's
//				  Insert/addNode/InOrder.
//==================================================================================================

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

//==================================================================================================
// Course: holds one course from the file: its number, its name, and the course number of its
// prerequisites
//==================================================================================================
struct Course {
	string courseNumber;
	string name;
	vector<string> prerequisites;
};

//==================================================================================================
// Node: one spot in the binary search tree. It holds a course and points to the smaller
// courses (left) and the larger courses (right)
//==================================================================================================
struct Node {
	Course course;
	Node* left;
	Node* right;

	explicit Node(const Course& aCourse)
		: course(aCourse), left(nullptr), right(nullptr) {}
};

//==================================================================================================
// Trim: removes the spaces from the start and end of text. It also removes the hidden \r
// that Windows leaves at the end of each line
//==================================================================================================
string Trim(const string& text) {
	const string whitespace = " \t\r\n";
	size_t start = text.find_first_not_of(whitespace);
	if (start == string::npos) {
		return "";
	}
	size_t end = text.find_last_not_of(whitespace);
	return text.substr(start, end - start + 1);
}

//==================================================================================================
// ToUpper: changes text to upper case so "csci400" finds "CSCI400"
//==================================================================================================
string ToUpper(string text) {
	transform(text.begin(), text.end(), text.begin(),
		[](unsigned char c) { return static_cast<char>(toupper(c)); });
	return text;
}

//==================================================================================================
// Splitline: breaks one CSV line into pieces at each comma and drops any empty pieces at 
// the end (Excel can save "MATH201.Discrete Mathematics...")
//==================================================================================================
vector<string> SplitLine(const string line) {
	vector<string> tokens;
	stringstream stream(line);
	string token;
	while (getline(stream, token, ',')) {
		tokens.push_back(Trim(token));
	}
	while (!tokens.empty() && tokens.back().empty()) {
		tokens.pop_back();
	}
	return tokens;
}

//==================================================================================================
// CourseTree:  the binary search tree that stores the courses, sorted by course number.
// Reading it in order gives the alphanumeric course list, so no separate sort is 
// needed.
//==================================================================================================
class CourseTree {
public:
	CourseTree() : root(nullptr) { }
	~CourseTree() { Clear(); }

		// Insert: adds a course. An empty tree gets it as the root; otherwise addNode
		// finds its place
		void Insert(const Course& course) {
			if (root == nullptr) {
				root = new Node(course);
			} else {
				addNode(root, course);
			}
		}

		// FindCourse: goes left or right from the root until the course number matches.
		// Return nulptr if the course is not in the tree
		const Course* FindCourse(const string& courseNumber) const {
			Node* current = root;
			while (current != nullptr) {
				if (courseNumber == current->course.courseNumber) {
					return &current->course;
				}
				else if (courseNumber < current->course.courseNumber) {
					current = current->left;
				}
				else {
					current = current->right;
				}
			}
			return nullptr;
		}

		// PrintCourseList: prints every course in alphanumeric order
		void PrintCourseList() const { InOrder(root); }

		// Clear: deletes every course so the file can be loaded again
		void Clear() {
			DestroyTree(root);
			root = nullptr;
		}

private:
	Node* root;

	// addNode: goes left if the new course number is smaller, right if it is larger, until
	// it finds an empty spot for the course
	void addNode(Node* node, const Course& course) {
		if (course.courseNumber < node->course.courseNumber) {
			if (node->left == nullptr) {
				node->left = new Node(course);
			}
			else {
				addNode(node->left, course);
			}
		} else {
			if (node->right == nullptr) {
				node->right = new Node(course);
			}
			else {
				addNode(node->right, course);
			}
		}
	}

		// InOrder: prints the left side, then this course, then the right side
		void InOrder(Node * node) const {
			if (node == nullptr) {
				return;
			}
			InOrder(node->left);
			cout << node->course.courseNumber << ", " << node->course.name << endl;
			InOrder(node->right);
		}

		// DestroyTree: frees every node's memory, children before parents
		void DestroyTree(Node * node) {
			if (node == nullptr) {
				return;
			}
			DestroyTree(node->left);
			DestroyTree(node->right);
			delete node;
		}
	};

	//==============================================================================================
	// ValidateFile reads through the entire file and checks it out before any course is loaded.
	// So a bad file never leaves the program half loaded. The first pass makes sure that 
	// each line has a course number and a name, and that no course numer shows up twice. The
	// second pass goes back through the prerequisites to make sure none of them points to its 
	// own course or to a course that isn't in the file. If everything is good it fills allLines 
	// with the cleaned-up lines and returns true. If anything is wrong, it prints an error and 
	// returns false.
	//==============================================================================================
	bool ValidateFile(const string& fileName, vector<vector<string>>& allLines) {
		ifstream file(fileName);
		if (!file.is_open()) {
			cout << "Error could not open file \"" << fileName << "\"." << endl;
			return false;
		}

		set<string> courseNumbers;
		string line;
		int lineNumber = 0;

		// Pass 1
		while (getline(file, line)) {
			++lineNumber;
			// Excel can put a UTF-8 byte order mark (BOM) at the start of the file;
			// remove it so the first course number is read correctly
			if (lineNumber == 1 && line.size() >= 3 &&
				line.compare(0, 3, "\xEF\xBB\xBF") == 0) {
				line.erase(0, 3);
			}
			if (Trim(line).empty()) {
				continue;
			}

			vector<string> tokens = SplitLine(line);
			if (tokens.size() < 2 || tokens[0].empty() || tokens[1].empty()) {
				cout << "Error: line " << lineNumber
					<< " needs a course number and a course name." << endl;
				return false;
			}

			// Store course numbers in upper case so all lookups match
			courseNumbers.insert(tokens[0]);
			allLines.push_back(tokens);
		}
		file.close();

		if (allLines.empty()) {
			cout << "Error: no courses were found in \"" << fileName << "\"."
				<< endl;
			return false;
		}

		// Pass 2
		for (const vector<string>& tokens : allLines) {
			for (size_t i = 2; i < tokens.size(); ++i) {
				if (tokens[i] == tokens[0]) {
					cout << "Error: course " << tokens[0]
						<< " cannot be its own prerequisite." << endl;
					return false;
				}
				if (courseNumbers.count(tokens[i]) == 0) {
					cout << "Error: prerequisite " << tokens[i] << " for "
						<< tokens[0] << " was not found." << endl;
					return false;
				}
			}
		}
		return true;
	}

	//=============================================================================================
	// LoadCourses: validates the file, then builds a Course from each line and inserts it
	// into the tree. Returns true if the courses were loaded
	//=============================================================================================
	bool LoadCourses(const string& fileName, CourseTree& courses) {
		vector<vector<string>> allLines;
		if (!ValidateFile(fileName, allLines)) {
			return false;
		}

		courses.Clear();
		for (const vector<string>& tokens : allLines) {
			Course newCourse;
			newCourse.courseNumber = tokens[0];
			newCourse.name = tokens[1];
			for (size_t i = 2; i < tokens.size(); ++i) {
				newCourse.prerequisites.push_back(tokens[i]);
			}
			courses.Insert(newCourse);
		}

		cout << allLines.size() << " courses loaded." << endl;
		return true;
	}

	//==============================================================================================
	// SearchCourse: prints a course's number and name, then each prerequisite's number and 
	// name, or "Prerequisites: None"
	//==============================================================================================
	void SearchCourse(const CourseTree& courses, const string& courseNumber) {
		const Course* course = courses.FindCourse(ToUpper(courseNumber));
		if (course == nullptr) {
			cout << "Course " << courseNumber << " not found." << endl;
			return;
		}

		cout << course->courseNumber << ", " << course->name << endl;

		if (course->prerequisites.empty()) {
			cout << "Prerequisites: None" << endl;
			return;
		}

		cout << "Prerequisites: ";
		for (size_t i = 0; i < course->prerequisites.size(); ++i) {
			const Course* prereq = courses.FindCourse(course->prerequisites[i]);
			if (i > 0) {
				cout << ", ";
			}
			cout << course->prerequisites[i];
			if (prereq != nullptr) {
				cout << " (" << prereq->name << ")";
			}
		}
		cout << endl;
	}

	// PrintMenu: shows the menu options 
	void PrintMenu() {
		cout << endl;
		cout << "1. Load Data Structure." << endl;
		cout << "2. Print Course List." << endl;
		cout << "3. Print Course." << endl;
		cout << "9. Exit" << endl;
		cout << endl;
		cout << "What would you like to do? ";
	}

	//==============================================================================================
	// Menu: repeats until the user chooses 9. The "loaded" flag stops options 2 and 3
	// from running before the data has been loaded.
	//==============================================================================================
	void Menu() {
		CourseTree courses;
		bool loaded = false;
		string choice;

		while (true) {
			PrintMenu();
			if (!getline(cin, choice)) {
				break;
			}
			choice = Trim(choice);

			if (choice == "1") {
				cout << "Enter the name of the course data file: ";
				string fileName;
				getline(cin, fileName);
				fileName = Trim(fileName);
				if (fileName.empty()) {
					cout << "Error: no file name was entered." << endl;
				}
				else if (LoadCourses(fileName, courses)) {
					loaded = true;
				}
			}
			else if (choice == "2") {
				if (!loaded) {
					cout << "Please load the data first (option 1)." << endl;
				}
				else {
					cout << "Here is a sample schedule:" << endl << endl;
					courses.PrintCourseList();
				}
			}
			else if (choice == "3") {
				if (!loaded) {
					cout << "Please load the data first (option 1)." << endl;
				}
				else {
					cout << "What course do you want to know about? ";
					string courseNumber;
					getline(cin, courseNumber);
					courseNumber = Trim(courseNumber);
					if (courseNumber.empty()) {
						cout << "Error: no course number was entered." << endl;
					}
					else {
						SearchCourse(courses, courseNumber);
					}
				}
			}
			else if (choice == "9") {
				break;
			}
			else {
				cout << (choice.empty() ? string("(blank)") : choice)
					<< " is not a valid option." << endl;
			}
		}

		cout << "Thank you for using the course planner!" << endl;
	}

	//==============================================================================================
	// main: prints the welcome message and starts the menu
	//==============================================================================================
	int main() {
		cout << "Welcome to the course planner." << endl;
		Menu();
		return 0;
	}