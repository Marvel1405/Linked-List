#include <iostream>
#include <stdexcept>
#include <string>

// 1. Node Structure Definition
struct Node {
    int data;
    Node* next;

    Node(int val) : data(val), next(nullptr) {}
};

// 2. LinkedList Class Definition
class LinkedList {
private:
    Node* head;

public:
    // Constructor
    LinkedList() : head(nullptr) {}

    // Destructor (To prevent memory leaks)
    ~LinkedList() {
        Node* current = head;
        Node* next;
        while (current != nullptr) {
            next = current->next;
            delete current;
            current = next;
        }
        head = nullptr;
    }

    // Check if the list is empty
    bool isEmpty() const {
        return head == nullptr;
    }

    // --- A. Add Operations ---

    // 1. Add to the beginning (Head)
    void addAtBeginning(int data) {
        Node* newNode = new Node(data);
        newNode->next = head;
        head = newNode;
        std::cout << "Added " << data << " to the beginning.\n";
    }

    // 2. Add to the end (Tail)
    void addAtEnd(int data) {
        Node* newNode = new Node(data);
        if (isEmpty()) {
            head = newNode;
            std::cout << "Added " << data << " to the end (list was empty).\n";
            return;
        }
        Node* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newNode;
        std::cout << "Added " << data << " to the end.\n";
    }

    // 3. Add to the middle (After a specific position, 1-based)
    void addAtPosition(int data, int position) {
        if (position <= 0) {
            std::cerr << "Error: Position must be a positive integer.\n";
            return;
        }
        if (position == 1) {
            addAtBeginning(data);
            return;
        }

        Node* newNode = new Node(data);
        Node* current = head;
        int count = 1;

        // Stop at the node *before* the desired position
        while (current != nullptr && count < position - 1) {
            current = current->next;
            count++;
        }

        if (current == nullptr) {
            std::cerr << "Error: Position " << position << " out of bounds. Node not added.\n";
            delete newNode; // Clean up memory
        } else {
            newNode->next = current->next;
            current->next = newNode;
            std::cout << "Added " << data << " at position " << position << ".\n";
        }
    }

    // --- B. Delete Operations ---

    // 1. Delete by Value
    void deleteByValue(int value) {
        if (isEmpty()) {
            std::cerr << "Error: Cannot delete. List is empty.\n";
            return;
        }

        // Case 1: Head node matches the value
        if (head->data == value) {
            Node* temp = head;
            head = head->next;
            delete temp;
            std::cout << "Deleted node with value: " << value << ".\n";
            return;
        }

        // Case 2: Value is elsewhere
        Node* current = head;
        while (current->next != nullptr && current->next->data != value) {
            current = current->next;
        }

        if (current->next == nullptr) {
            std::cerr << "Error: Value " << value << " not found in the list.\n";
        } else {
            Node* temp = current->next;
            current->next = temp->next;
            delete temp;
            std::cout << "Deleted node with value: " << value << ".\n";
        }
    }

    // 2. Delete by Position (1-based)
    void deleteByPosition(int position) {
        if (isEmpty()) {
            std::cerr << "Error: Cannot delete. List is empty.\n";
            return;
        }
        if (position <= 0) {
             std::cerr << "Error: Position must be a positive integer.\n";
             return;
        }

        // Case 1: Deleting the head (position 1)
        if (position == 1) {
            Node* temp = head;
            head = head->next;
            delete temp;
            std::cout << "Deleted node at position 1 (head).\n";
            return;
        }

        // Case 2: Deleting elsewhere
        Node* current = head;
        int count = 1;

        // Stop at the node *before* the one to be deleted
        while (current != nullptr && count < position - 1) {
            current = current->next;
            count++;
        }

        if (current == nullptr || current->next == nullptr) {
            std::cerr << "Error: Position " << position << " is out of bounds.\n";
        } else {
            Node* temp = current->next; // The node to delete
            current->next = temp->next;
            delete temp;
            std::cout << "Deleted node at position " << position << ".\n";
        }
    }

    // --- C. Display Operation ---

    void display() const {
        if (isEmpty()) {
            std::cout << "List is empty.\n";
            return;
        }
        Node* current = head;
        std::cout << "List: ";
        while (current != nullptr) {
            std::cout << current->data;
            if (current->next != nullptr) {
                std::cout << " -> ";
            }
            current = current->next;
        }
        std::cout << "\n";
    }
};

// --- D. Testing Function ---
void runTest(const std::string& title, void (*testFunction)(LinkedList&)) {
    std::cout << "\n" << std::string(50, '=') << "\n";
    std::cout << ":: " << title << " ::\n";
    std::cout << std::string(50, '=') << "\n";
    
    // Create a new list for each test
    LinkedList list; 
    testFunction(list);
    
    std::cout << "\n--- Final List State ---\n";
    list.display();
}

// --- E. Test Cases ---

// Test Case 1: Basic Insertions and Deletion by Value
void testBasicOperations(LinkedList& list) {
    std::cout << "Phase 1: Initial Building\n";
    list.addAtBeginning(10); // List: 10
    list.addAtEnd(30);       // List: 10 -> 30
    list.addAtPosition(20, 2); // List: 10 -> 20 -> 30
    list.display();
    
    std::cout << "\nPhase 2: Insertion and Deletion\n";
    list.addAtBeginning(5);    // List: 5 -> 10 -> 20 -> 30
    list.addAtPosition(25, 4); // List: 5 -> 10 -> 20 -> 25 -> 30 (Add 25 at position 4)
    list.display();
    
    list.deleteByValue(10); // Delete internal node
    list.deleteByValue(30); // Delete tail node
    list.display();
}

// Test Case 2: Edge Cases (Head, Tail, Out of Bounds, Empty List)
void testEdgeCases(LinkedList& list) {
    std::cout << "Phase 1: Empty List Error Handling\n";
    list.deleteByValue(99); // Attempt to delete from empty list
    list.deleteByPosition(1); // Attempt to delete from empty list

    std::cout << "\nPhase 2: Head and Tail Operations\n";
    list.addAtEnd(50); // List: 50
    list.addAtEnd(60); // List: 50 -> 60
    list.addAtBeginning(40); // List: 40 -> 50 -> 60
    list.display();

    list.deleteByPosition(1); // Delete Head
    list.display();
    list.deleteByPosition(2); // Delete the new Tail (was 60)
    list.display();
    
    std::cout << "\nPhase 3: Out of Bounds\n";
    list.addAtPosition(90, 10); // Invalid position
    list.deleteByPosition(5); // Invalid position
    list.deleteByValue(99); // Value not found
    list.display();
}

// Test Case 3: Mixed Operations with Position Deletion
void testMixedOperations(LinkedList& list) {
    std::cout << "Phase 1: Building a longer list\n";
    list.addAtEnd(1);
    list.addAtEnd(2);
    list.addAtEnd(3);
    list.addAtEnd(4);
    list.addAtEnd(5);
    list.display(); // List: 1 -> 2 -> 3 -> 4 -> 5

    std::cout << "\nPhase 2: Deletions by Position\n";
    list.deleteByPosition(3); // Delete '3' (middle)
    list.display(); // List: 1 -> 2 -> 4 -> 5
    
    list.deleteByPosition(4); // Delete '5' (tail)
    list.display(); // List: 1 -> 2 -> 4
    
    list.addAtPosition(100, 2); // Add 100 at position 2
    list.display(); // List: 1 -> 100 -> 2 -> 4
    
    list.deleteByValue(1); // Delete '1' (head)
    list.display(); // List: 100 -> 2 -> 4
}

// --- F. Main Function ---
int main() {
    // Run all test cases
    runTest("Test Set 1: Basic Inserts and Deletes by Value", testBasicOperations);
    runTest("Test Set 2: Edge Cases and Error Handling", testEdgeCases);
    runTest("Test Set 3: Mixed Operations with Position Deletion", testMixedOperations);

    return 0;
}