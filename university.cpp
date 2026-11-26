#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 13;

struct CourseNode {
    string course;
    CourseNode* next;
};

struct Student {
    int roll;
    string name;
    string branch;
    CourseNode* courses;
    Student* next;
};

enum State { EMPTY, OCCUPIED, DELETED };

struct Slot {
    State state;
    int roll;
    Student* student;
};

class Registry {
    Student* head;
    Slot table[TABLE_SIZE];
    int count;

    int hashFn(int roll) { return roll % TABLE_SIZE; }

    // returns slot index of roll number, or -1
    int findSlot(int roll) {
        int start = hashFn(roll);
        for (int i = 0; i < TABLE_SIZE; i++) {
            int j = (start + i) % TABLE_SIZE;
            if (table[j].state == EMPTY) return -1;
            if (table[j].state == OCCUPIED && table[j].roll == roll) return j;
        }
        return -1;
    }

public:
    Registry() : head(nullptr), count(0) {
        for (int i = 0; i < TABLE_SIZE; i++) table[i] = {EMPTY, 0, nullptr};
    }

    ~Registry() {
        while (head) {
            Student* s = head;
            head = head->next;
            while (s->courses) {
                CourseNode* c = s->courses;
                s->courses = c->next;
                delete c;
            }
            delete s;
        }
    }

    Student* search(int roll) {
        int j = findSlot(roll);
        return j == -1 ? nullptr : table[j].student;
    }

    void registerStudent(int roll, const string& name, const string& branch) {
        if (search(roll)) {
            cout << "Roll Number already exists.\n";
            return;
        }
        if (count == TABLE_SIZE) {
            cout << "Hash table is full. Cannot register more students.\n";
            return;
        }
        Student* s = new Student{roll, name, branch, nullptr, head};
        head = s;

        // Linear probing: first slot that is not occupied
        int start = hashFn(roll);
        for (int i = 0; i < TABLE_SIZE; i++) {
            int j = (start + i) % TABLE_SIZE;
            if (table[j].state != OCCUPIED) {
                table[j] = {OCCUPIED, roll, s};
                break;
            }
        }
        count++;
        cout << "Student registered.\n";
    }

    void updateStudent(int roll, const string& name, const string& branch) {
        Student* s = search(roll);
        if (!s) {
            cout << "Student not found.\n";
            return;
        }
        s->name = name;
        s->branch = branch;
        cout << "Student information updated.\n";
    }

    void enroll(int roll, const string& course) {
        Student* s = search(roll);
        if (!s) {
            cout << "Student not found.\n";
            return;
        }
        for (CourseNode* c = s->courses; c; c = c->next)
            if (c->course == course) {
                cout << "Already enrolled in this course.\n";
                return;
            }
        s->courses = new CourseNode{course, s->courses};
        cout << "Enrolled in " << course << ".\n";
    }

    void withdraw(int roll, const string& course) {
        Student* s = search(roll);
        if (!s) {
            cout << "Student not found.\n";
            return;
        }
        CourseNode *cur = s->courses, *prev = nullptr;
        while (cur && cur->course != course) {
            prev = cur;
            cur = cur->next;
        }
        if (!cur) {
            cout << "Student is not enrolled in this course.\n";
            return;
        }
        if (prev) prev->next = cur->next;
        else s->courses = cur->next;
        delete cur;
        cout << "Withdrawn from " << course << ".\n";
    }

    void removeStudent(int roll) {
        int j = findSlot(roll);
        if (j == -1) {
            cout << "Student not found.\n";
            return;
        }
        Student* target = table[j].student;
        table[j].state = DELETED;  // mark as deleted so probing continues
        table[j].student = nullptr;
        count--;

        // Remove from linked list
        Student *cur = head, *prev = nullptr;
        while (cur != target) {
            prev = cur;
            cur = cur->next;
        }
        if (prev) prev->next = cur->next;
        else head = cur->next;

        while (cur->courses) {
            CourseNode* c = cur->courses;
            cur->courses = c->next;
            delete c;
        }
        delete cur;
        cout << "Student record removed.\n";
    }

    void printStudent(Student* s) {
        cout << "Roll: " << s->roll << " | Name: " << s->name
             << " | Branch: " << s->branch << " | Courses: ";
        if (!s->courses) cout << "None";
        for (CourseNode* c = s->courses; c; c = c->next)
            cout << c->course << (c->next ? ", " : "");
        cout << "\n";
    }

    void displayAll() {
        if (!head) {
            cout << "No students registered.\n";
            return;
        }
        for (Student* s = head; s; s = s->next) printStudent(s);
    }

    void displayHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "[" << i << "] ";
            if (table[i].state == OCCUPIED) cout << table[i].roll;
            else if (table[i].state == DELETED) cout << "(deleted)";
            else cout << "-";
            cout << "\n";
        }
    }
};

int main() {
    Registry r;
    int choice, roll;
    string name, branch, course;

    do {
        cout << "\n===== Student Registration System =====\n"
             << "1. Register student\n2. Update student information\n"
             << "3. Enroll student in course\n4. Withdraw student from course\n"
             << "5. Remove student record\n6. Display all students\n"
             << "7. Search by Roll Number\n8. Show hash table\n0. Exit\nChoice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Roll Number, Name, Branch (no spaces): ";
            cin >> roll >> name >> branch;
            r.registerStudent(roll, name, branch);
            break;
        case 2:
            cout << "Roll Number, New Name, New Branch: ";
            cin >> roll >> name >> branch;
            r.updateStudent(roll, name, branch);
            break;
        case 3:
            cout << "Roll Number, Course: ";
            cin >> roll >> course;
            r.enroll(roll, course);
            break;
        case 4:
            cout << "Roll Number, Course: ";
            cin >> roll >> course;
            r.withdraw(roll, course);
            break;
        case 5:
            cout << "Roll Number to remove: ";
            cin >> roll;
            r.removeStudent(roll);
            break;
        case 6:
            r.displayAll();
            break;
        case 7: {
            cout << "Roll Number: ";
            cin >> roll;
            Student* s = r.search(roll);
            if (s) r.printStudent(s);
            else cout << "Student not found.\n";
            break;
        }
        case 8:
            r.displayHashTable();
            break;
        case 0:
            cout << "Goodbye!\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
