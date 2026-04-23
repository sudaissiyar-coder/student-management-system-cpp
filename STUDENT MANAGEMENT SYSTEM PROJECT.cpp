#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <queue>
#include <stack>
#include <algorithm>
#include <memory>

using namespace std;

class Student {
public:
    int id;
    string name;
    int age;
    float gpa;
    vector<string> courses;
    Student* next;  // For linked list
    Student* left;  // For BST
    Student* right; // For BST
    
    Student(int id, string name, int age, float gpa) 
        : id(id), name(name), age(age), gpa(gpa), next(nullptr), left(nullptr), right(nullptr) {}
    
    void display() const {
        cout << "\nID: " << id 
             << "\nName: " << name 
             << "\nAge: " << age 
             << "\nGPA: " << gpa 
             << "\nCourses: ";
        for(const auto& course : courses) {
            cout << course << " ";
        }
        cout << endl;
    }
};
class StudentLinkedList {
private:
    Student* head;
    
public:
    StudentLinkedList() : head(nullptr) {}
    
    ~StudentLinkedList() {
        Student* current = head;
        while(current) {
            Student* next = current->next;
            delete current;
            current = next;
        }
    }
    
    void insert(Student* student) {
        student->next = head;
        head = student;
    }
    
    Student* search(int id) {
        Student* current = head;
        while(current) {
            if(current->id == id) return current;
            current = current->next;
        }
        return nullptr;
    }
    
    bool remove(int id) {
        if(!head) return false;
        
        if(head->id == id) {
            Student* temp = head;
            head = head->next;
            delete temp;
            return true;
        }
        
        Student* current = head;
        while(current->next) {
            if(current->next->id == id) {
                Student* temp = current->next;
                current->next = temp->next;
                delete temp;
                return true;
            }
            current = current->next;
        }
        return false;
    }
    
    void displayAll() {
        Student* current = head;
        while(current) {
            current->display();
            current = current->next;
        }
    }
    
    void sortByGPA() {
        vector<Student*> students;
        Student* current = head;
        
        while(current) {
            students.push_back(current);
            current = current->next;
        }
        
        // Using insertion sort
        for(int i = 1; i < students.size(); i++) {
            Student* key = students[i];
            int j = i - 1;
            
            while(j >= 0 && students[j]->gpa > key->gpa) {
                students[j + 1] = students[j];
                j--;
            }
            students[j + 1] = key;
        }
        
        // Rebuild linked list
        head = nullptr;
        for(int i = students.size() - 1; i >= 0; i--) {
            students[i]->next = head;
            head = students[i];
        }
    }
};
class StudentBST {
private:
    Student* root;
    
    Student* insertHelper(Student* node, Student* student) {
        if(!node) return student;
        
        if(student->id < node->id) {
            node->left = insertHelper(node->left, student);
        } else {
            node->right = insertHelper(node->right, student);
        }
        return node;
    }
    
    Student* searchHelper(Student* node, int id) {
        if(!node || node->id == id) return node;
        
        if(id < node->id) 
            return searchHelper(node->left, id);
        else 
            return searchHelper(node->right, id);
    }
    
    void inorderHelper(Student* node) {
        if(!node) return;
        inorderHelper(node->left);
        node->display();
        inorderHelper(node->right);
    }
    
    Student* findMin(Student* node) {
        while(node && node->left) {
            node = node->left;
        }
        return node;
    }
    
    Student* removeHelper(Student* node, int id) {
        if(!node) return nullptr;
        
        if(id < node->id) {
            node->left = removeHelper(node->left, id);
        } else if(id > node->id) {
            node->right = removeHelper(node->right, id);
        } else {
            // Node found
            if(!node->left) {
                Student* temp = node->right;
                delete node;
                return temp;
            } else if(!node->right) {
                Student* temp = node->left;
                delete node;
                return temp;
            }
            
            // Node with two children
            Student* temp = findMin(node->right);
            node->id = temp->id;
            node->name = temp->name;
            node->age = temp->age;
            node->gpa = temp->gpa;
            node->courses = temp->courses;
            node->right = removeHelper(node->right, temp->id);
        }
        return node;
    }
    
public:
    StudentBST() : root(nullptr) {}
    
    void insert(Student* student) {
        student->left = student->right = nullptr;
        root = insertHelper(root, student);
    }
    
    Student* search(int id) {
        return searchHelper(root, id);
    }
    
    void remove(int id) {
        root = removeHelper(root, id);
    }
    
    void displayInorder() {
        inorderHelper(root);
    }
    
    void displayStudentsByGPA() {
        vector<Student*> students;
        collectStudents(root, students);
        
        // Sort by GPA using quicksort
        quickSort(students, 0, students.size() - 1);
        
        for(auto student : students) {
            student->display();
        }
    }
    
private:
    void collectStudents(Student* node, vector<Student*>& students) {
        if(!node) return;
        collectStudents(node->left, students);
        students.push_back(node);
        collectStudents(node->right, students);
    }
    
    int partition(vector<Student*>& students, int low, int high) {
        float pivot = students[high]->gpa;
        int i = low - 1;
        
        for(int j = low; j < high; j++) {
            if(students[j]->gpa >= pivot) { // Descending order
                i++;
                swap(students[i], students[j]);
            }
        }
        swap(students[i + 1], students[high]);
        return i + 1;
    }
    
    void quickSort(vector<Student*>& students, int low, int high) {
        if(low < high) {
            int pi = partition(students, low, high);
            quickSort(students, low, pi - 1);
            quickSort(students, pi + 1, high);
        }
    }
};
class StudentHashTable {
private:
    static const int TABLE_SIZE = 100;
    vector<Student*> table[TABLE_SIZE];
    
    int hashFunction(int id) {
        return id % TABLE_SIZE;
    }
    
public:
    void insert(Student* student) {
        int index = hashFunction(student->id);
        table[index].push_back(student);
    }
    
    Student* search(int id) {
        int index = hashFunction(id);
        for(auto student : table[index]) {
            if(student->id == id) {
                return student;
            }
        }
        return nullptr;
    }
    
    bool remove(int id) {
        int index = hashFunction(id);
        for(auto it = table[index].begin(); it != table[index].end(); ++it) {
            if((*it)->id == id) {
                table[index].erase(it);
                return true;
            }
        }
        return false;
    }
    
    void displayAll() {
        for(int i = 0; i < TABLE_SIZE; i++) {
            for(auto student : table[i]) {
                student->display();
            }
        }
    }
};
class CourseGraph {
private:
    unordered_map<string, vector<string>> adjList;
    
public:
    void addCourse(string course) {
        if(adjList.find(course) == adjList.end()) {
            adjList[course] = vector<string>();
        }
    }
    
    void addPrerequisite(string course, string prerequisite) {
        adjList[prerequisite].push_back(course);
    }
    
    bool canTakeCourse(string studentCourse, string targetCourse) {
        // BFS to check if targetCourse is a prerequisite
        unordered_map<string, bool> visited;
        queue<string> q;
        
        q.push(studentCourse);
        visited[studentCourse] = true;
        
        while(!q.empty()) {
            string current = q.front();
            q.pop();
            
            if(current == targetCourse) return true;
            
            for(const auto& nextCourse : adjList[current]) {
                if(!visited[nextCourse]) {
                    visited[nextCourse] = true;
                    q.push(nextCourse);
                }
            }
        }
        return false;
    }
    
    vector<string> topologicalSort() {
        unordered_map<string, int> inDegree;
        vector<string> result;
        queue<string> q;
        
        // Calculate in-degree
        for(auto& pair : adjList) {
            inDegree[pair.first];
            for(auto& neighbor : pair.second) {
                inDegree[neighbor]++;
            }
        }
        
        // Add courses with 0 in-degree
        for(auto& pair : inDegree) {
            if(pair.second == 0) {
                q.push(pair.first);
            }
        }
        
        // Kahn's algorithm
        while(!q.empty()) {
            string current = q.front();
            q.pop();
            result.push_back(current);
            
            for(auto& neighbor : adjList[current]) {
                inDegree[neighbor]--;
                if(inDegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }
        
        return result;
    }
};
class StudentManagementSystem {
private:
    StudentLinkedList linkedList;
    StudentBST bst;
    StudentHashTable hashTable;
    CourseGraph courseGraph;
    stack<Student*> undoStack;
    queue<Student*> registrationQueue;
    
public:
    void addStudent(int id, string name, int age, float gpa) {
        Student* newStudent = new Student(id, name, age, gpa);
        
        // Add to all data structures
        linkedList.insert(newStudent);
        bst.insert(newStudent);
        hashTable.insert(newStudent);
        
        // Push to undo stack
        undoStack.push(newStudent);
        
        cout << "Student added successfully!\n";
    }
    
    Student* searchStudent(int id) {
        // O(1) search using hash table
        Student* student = hashTable.search(id);
        if(student) {
            cout << "Student found:\n";
            student->display();
        } else {
            cout << "Student not found!\n";
        }
        return student;
    }
    
    void removeStudent(int id) {
        Student* student = hashTable.search(id);
        if(student) {
            linkedList.remove(id);
            bst.remove(id);
            hashTable.remove(id);
            cout << "Student removed successfully!\n";
        } else {
            cout << "Student not found!\n";
        }
    }
    
    void displayAllStudents() {
        cout << "\n=== All Students (Hash Table) ===\n";
        hashTable.displayAll();
    }
    
    void displaySortedByID() {
        cout << "\n=== Students Sorted by ID (BST Inorder) ===\n";
        bst.displayInorder();
    }
    
    void displaySortedByGPA() {
        cout << "\n=== Students Sorted by GPA ===\n";
        bst.displayStudentsByGPA();
    }
    
    void registerForCourse(int studentId, string course) {
        Student* student = hashTable.search(studentId);
        if(student) {
            // Check prerequisites using graph
            if(courseGraph.canTakeCourse("", course)) {
                student->courses.push_back(course);
                registrationQueue.push(student);
                cout << "Course registered successfully!\n";
            } else {
                cout << "Prerequisites not met!\n";
            }
        }
    }
    
    void processRegistrations() {
        cout << "\n=== Processing Registrations ===\n";
        while(!registrationQueue.empty()) {
            Student* student = registrationQueue.front();
            registrationQueue.pop();
            cout << "Processed registration for: " << student->name << endl;
        }
    }
    
    void undoLastAdd() {
        if(!undoStack.empty()) {
            Student* lastStudent = undoStack.top();
            undoStack.pop();
            removeStudent(lastStudent->id);
            cout << "Last addition undone!\n";
        } else {
            cout << "No operations to undo!\n";
        }
    }
    
    void addCourseDependency(string course, string prerequisite) {
        courseGraph.addCourse(course);
        courseGraph.addCourse(prerequisite);
        courseGraph.addPrerequisite(course, prerequisite);
        cout << "Course dependency added!\n";
    }
    
    void displayCourseSchedule() {
        vector<string> schedule = courseGraph.topologicalSort();
        cout << "\n=== Recommended Course Schedule ===\n";
        for(int i = 0; i < schedule.size(); i++) {
            cout << i + 1 << ". " << schedule[i] << endl;
        }
    }
    
    void displayMenu() {
        cout << "\n=== STUDENT MANAGEMENT SYSTEM ===\n";
        cout << "1. Add Student\n";
        cout << "2. Search Student\n";
        cout << "3. Remove Student\n";
        cout << "4. Display All Students\n";
        cout << "5. Display Students Sorted by ID\n";
        cout << "6. Display Students Sorted by GPA\n";
        cout << "7. Register for Course\n";
        cout << "8. Process Registrations\n";
        cout << "9. Add Course Dependency\n";
        cout << "10. Display Course Schedule\n";
        cout << "11. Undo Last Addition\n";
        cout << "12. Exit\n";
        cout << "Enter your choice: ";
    }
    
    void run() {
        int choice;
        
        // Add some sample course dependencies
        courseGraph.addCourse("CS101");
        courseGraph.addCourse("CS201");
        courseGraph.addCourse("CS301");
        courseGraph.addPrerequisite("CS201", "CS101");
        courseGraph.addPrerequisite("CS301", "CS201");
        
        do {
            displayMenu();
            cin >> choice;
            
            switch(choice) {
                case 1: {
                    int id, age;
                    string name;
                    float gpa;
                    cout << "Enter Student ID: ";
                    cin >> id;
                    cout << "Enter Name: ";
                    cin.ignore();
                    getline(cin, name);
                    cout << "Enter Age: ";
                    cin >> age;
                    cout << "Enter GPA: ";
                    cin >> gpa;
                    addStudent(id, name, age, gpa);
                    break;
                }
                case 2: {
                    int id;
                    cout << "Enter Student ID to search: ";
                    cin >> id;
                    searchStudent(id);
                    break;
                }
                case 3: {
                    int id;
                    cout << "Enter Student ID to remove: ";
                    cin >> id;
                    removeStudent(id);
                    break;
                }
                case 4:
                    displayAllStudents();
                    break;
                case 5:
                    displaySortedByID();
                    break;
                case 6:
                    displaySortedByGPA();
                    break;
                case 7: {
                    int id;
                    string course;
                    cout << "Enter Student ID: ";
                    cin >> id;
                    cout << "Enter Course: ";
                    cin >> course;
                    registerForCourse(id, course);
                    break;
                }
                case 8:
                    processRegistrations();
                    break;
                case 9: {
                    string course, prereq;
                    cout << "Enter Course: ";
                    cin >> course;
                    cout << "Enter Prerequisite: ";
                    cin >> prereq;
                    addCourseDependency(course, prereq);
                    break;
                }
                case 10:
                    displayCourseSchedule();
                    break;
                case 11:
                    undoLastAdd();
                    break;
                case 12:
                    cout << "Exiting...\n";
                    break;
                default:
                    cout << "Invalid choice!\n";
            }
        } while(choice != 12);
    }
};
int main() {
    StudentManagementSystem sms;
    sms.run();
    return 0;
}
