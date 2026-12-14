#include <iostream>
#include <string>
#include <ctime>
#include <cctype>
using namespace std;

// SURVIVE THE SEMESTER - University Survival Game


// 1. SINGLY LINKED LIST: Inventory
class Inventory {
    struct Node {
        string item;
        Node* next;
    };
    Node* head;

public:
    Inventory() { head = NULL; }

    bool addItem(string name) {
        Node* temp = head;
        while (temp != NULL) {
            if (temp->item == name) {
                cout << "Bhai, ye item pehle hi collect kar chuke ho!\n";
                return false;
            }
            temp = temp->next;
        }

        Node* newNode = new Node;
        newNode->item = name;
        newNode->next = head;
        head = newNode;

        cout << "ITEM COLLECTED: " << name << " [+20 points]\n";
        return true;
    }

    bool removeItem(string name) {
        Node* temp = head;
        Node* previous = NULL;

        while (temp != NULL) {
            if (temp->item == name) {
                if (previous == NULL)
                    head = temp->next;
                else
                    previous->next = temp->next;

                delete temp;
                return true;
            }
            previous = temp;
            temp = temp->next;
        }
        return false;
    }

    int countItems() {
        int count = 0;
        Node* temp = head;
        while (temp != NULL) {
            count++;
            temp = temp->next;
        }
        return count;
    }

    void showItems() {
        cout << "\n----- YOUR BACKPACK -----\n";
        if (head == NULL) {
            cout << "Backpack empty hai. Parhai kahan hai?\n";
            return;
        }

        Node* temp = head;
        while (temp != NULL) {
            cout << "[COLLECTED] " << temp->item << endl;
            temp = temp->next;
        }
    }

    ~Inventory() {
        while (head != NULL) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// 2. DOUBLY LINKED LIST: Campus navigation
class Campus {
    struct Node {
        string place;
        Node* next;
        Node* previous;
    };
    Node* head;
    Node* current;

public:
    Campus() {
        head = new Node;
        head->place = "Library";
        head->previous = NULL;

        Node* lab = new Node;
        lab->place = "Computer Lab";
        lab->previous = head;
        head->next = lab;

        Node* canteen = new Node;
        canteen->place = "Canteen";
        canteen->previous = lab;
        lab->next = canteen;

        Node* desk = new Node;
        desk->place = "Submission Desk";
        desk->previous = canteen;
        canteen->next = desk;
        desk->next = NULL;

        current = head;
    }

    string getPlace() {
        return current->place;
    }

    void nextPlace() {
        if (current->next != NULL) {
            current = current->next;
            cout << "You reached: " << current->place << endl;
        } else {
            cout << "Aagay rasta nahi! Campus khatam ho gaya.\n";
        }
    }

    void previousPlace() {
        if (current->previous != NULL) {
            current = current->previous;
            cout << "You reached: " << current->place << endl;
        } else {
            cout << "Peechay koi location nahi!\n";
        }
    }

    void showPlace() {
        cout << "\nCURRENT LOCATION: " << current->place << endl;

        if (current->place == "Library")
            cout << "Parhne aaye thay ya reels ki attendance lagane?\n";
        else if (current->place == "Computer Lab")
            cout << "Code likhne aaye thay ya Google kholne?\n";
        else if (current->place == "Canteen")
            cout << "Bhai degree leni hai ya canteen ka franchise?\n";
        else
            cout << "Final boss mil gaya: Submission Desk!\n";
    }

    ~Campus() {
        while (head != NULL) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// 3. CIRCULAR LINKED LIST: DSA questions
class Challenges {
    struct Node {
        string question;
        string answer;
        Node* next;
    };
    Node* current;

public:
    Challenges() {
        Node* first = new Node;
        Node* second = new Node;
        Node* third = new Node;

        first->question = "Which data structure follows FIFO?";
        first->answer = "queue";

        second->question = "Which data structure follows LIFO?";
        second->answer = "stack";

        third->question = "Which linked list connects last node to first?";
        third->answer = "circular linked list";

        first->next = second;
        second->next = third;
        third->next = first;

        current = first;
    }

    bool askQuestion() {
        string answer;
        cout << "\nDSA CHALLENGE\n";
        cout << current->question << endl;
        cout << "Your answer: ";
        getline(cin >> ws, answer);

        // Convert answer to lowercase
        for (int i = 0; i < (int)answer.length(); i++)
            answer[i] = (char)tolower(answer[i]);

        bool correct = (answer == current->answer);

        if (correct)
            cout << "Wah! Aaj dimagh ne kaam kar liya! +30 points\n";
        else
            cout << "Confidence 100%, jawab zero! Correct answer: "
                 << current->answer << endl;

        current = current->next; // move to next circular question
        return correct;
    }

    ~Challenges() {
        Node* second = current->next;
        Node* third = second->next;
        delete current;
        delete second;
        delete third;
    }
};

// 4. QUEUE: Pending tasks (First In First Out)
class TaskQueue {
    struct Node {
        string task;
        Node* next;
    };
    Node* front;
    Node* rear;

public:
    TaskQueue() {
        front = rear = NULL;
        addTask("Complete DSA Assignment");
        addTask("Revise Linked Lists");
        addTask("Prepare Project");
    }

    void addTask(string name) {
        Node* newNode = new Node;
        newNode->task = name;
        newNode->next = NULL;

        if (rear == NULL) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        cout << "NEW TASK ASSIGNED: " << name << endl;
    }

    bool completeTask() {
        if (front == NULL) {
            cout << "No pending tasks! Ye moment rare hai.\n";
            return false;
        }

        Node* temp = front;
        cout << "TASK COMPLETED: " << temp->task << endl;

        front = front->next;
        if (front == NULL)
            rear = NULL;

        delete temp;
        return true;
    }

    bool isEmpty() {
        return front == NULL;
    }

    void showTasks() {
        cout << "\n----- PENDING TASKS -----\n";
        if (front == NULL) {
            cout << "All tasks completed!\n";
            return;
        }

        Node* temp = front;
        while (temp != NULL) {
            cout << "[PENDING] " << temp->task << endl;
            temp = temp->next;
        }
    }

    ~TaskQueue() {
        while (front != NULL) {
            Node* temp = front;
            front = front->next;
            delete temp;
        }
    }
};

// 5. STACK: Undo collected items (Last In First Out)
class UndoStack {
    struct Node {
        string item;
        Node* next;
    };
    Node* top;

public:
    UndoStack() { top = NULL; }

    void push(string name) {
        Node* newNode = new Node;
        newNode->item = name;
        newNode->next = top;
        top = newNode;
    }

    bool pop(string &name) {
        if (top == NULL) {
            cout << "Undo history empty hai!\n";
            return false;
        }

        Node* temp = top;
        name = temp->item;
        top = top->next;
        delete temp;
        return true;
    }

    ~UndoStack() {
        while (top != NULL) {
            Node* temp = top;
            top = top->next;
            delete temp;
        }
    }
};

// MAIN GAME
int main() {
    Inventory bag;
    Campus campus;
    Challenges quiz;
    TaskQueue tasks;
    UndoStack undo;

    string item, undoneItem;
    int choice, score = 0, correctChallenges = 0;
    int completedTasks = 0;

    time_t startTime = time(NULL);
    int timeLimit = 120; // 2 minutes

    cout << "\n====================================\n";
    cout << "       SURVIVE THE SEMESTER\n";
    cout << "       UNIVERSITY SURVIVAL GAME\n";
    cout << "====================================\n";
    cout << "Assignment pending, excuses trending!\n";

    bool running = true;

    while (running) {
        int usedTime = (int)difftime(time(NULL), startTime);
        int remaining = timeLimit - usedTime;

        if (remaining <= 0) {
            cout << "\nTIME OVER! Deadline ne tumhein pakar liya.\n";
            break;
        }

        cout << "\n------------------------------------\n";
        cout << "Location: " << campus.getPlace() << endl;
        cout << "Score: " << score << endl;
        cout << "Time left: " << remaining << " seconds\n";
        cout << "------------------------------------\n";

        cout << "1. Show Location\n";
        cout << "2. Move Forward\n";
        cout << "3. Move Backward\n";
        cout << "4. Collect Item\n";
        cout << "5. Show Backpack\n";
        cout << "6. Play DSA Challenge\n";
        cout << "7. Show Pending Tasks\n";
        cout << "8. Complete Next Task\n";
        cout << "9. Undo Last Collected Item\n";
        cout << "10. Submit Assignment\n";
        cout << "0. Exit Game\n";
        cout << "Select option: ";

        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid option! Dobara try karo.\n";
            continue;
        }

        switch (choice) {
            case 1:
                campus.showPlace();
                break;

            case 2:
                campus.nextPlace();
                break;

            case 3:
                campus.previousPlace();
                break;

            case 4:
                if (campus.getPlace() == "Library")
                    item = "Library Notes";
                else if (campus.getPlace() == "Computer Lab")
                    item = "USB Drive";
                else if (campus.getPlace() == "Canteen")
                    item = "Assignment File";
                else
                    item = "Submission Receipt";

                if (bag.addItem(item)) {
                    undo.push(item);
                    score += 20;
                }
                break;

            case 5:
                bag.showItems();
                break;

            case 6:
                if (quiz.askQuestion()) {
                    correctChallenges++;
                    score += 30;
                }
                break;

            case 7:
                tasks.showTasks();
                break;

            case 8:
                if (tasks.completeTask()) {
                    completedTasks++;
                    score += 10;
                }
                break;

            case 9:
                if (undo.pop(undoneItem)) {
                    if (bag.removeItem(undoneItem)) {
                        score -= 20;
                        cout << "Last collected item undone: "
                             << undoneItem << endl;
                    }
                }
                break;

            case 10:
                if (campus.getPlace() != "Submission Desk") {
                    cout << "Pehle Submission Desk tak pohancho!\n";
                } else if (bag.countItems() >= 3 &&
                           tasks.isEmpty() &&
                           completedTasks >= 3 &&
                           correctChallenges >= 1) {
                    cout << "\nMISSION SUCCESSFUL!\n";
                    cout << "Kaam khatam, ab result tumhari kismat ke hawale!\n";
                    cout << "Final Score: " << score << endl;
                    running = false;
                } else {
                    cout << "\nMISSION INCOMPLETE!\n";
                    cout << "Items: " << bag.countItems() << "/3\n";
                    cout << "Tasks completed: " << completedTasks << "/3\n";
                    cout << "Correct challenges: " << correctChallenges << "/1\n";
                    cout << "Pending tasks: ";
                    if (tasks.isEmpty()) cout << "0\n";
                    else cout << "Still pending\n";
                }
                break;

            case 0:
                cout << "Mission se pehle hi retirement? Khair, bye!\n";
                running = false;
                break;

            default:
                cout << "Invalid option! Ye game hai, guess paper nahi!\n";
        }
    }

    cout << "\n========== GAME OVER ==========\n";
    cout << "Final Score: " << score << endl;
    cout << "Items Collected: " << bag.countItems() << endl;
    cout << "Tasks Completed: " << completedTasks << endl;
    cout << "Challenges Won: " << correctChallenges << endl;
    cout << "Thanks for playing!\n";

    return 0;
}
