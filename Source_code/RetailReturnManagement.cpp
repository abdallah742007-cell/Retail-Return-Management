#include <iostream>
#include <string>
using namespace std;

// ================== Retail Return Management System (Electric Devices) ==================
// Queue       -> pending return requests (circular array)
// Linked list -> history of processed returns (circular linked list)
// BST         -> restock inventory of approved devices
// Stack       -> undo the last processed return
// Bubble sort -> history sorted by price

const int n = 100;

// ================== Return record ==================
struct Return {
    int id;
    string device;
    string reason;
    double price;
    string status;
};

// function to print one return record
void printReturn(Return r) {
    cout << "ID: " << r.id << " | " << r.device << " | Reason: " << r.reason
         << " | Price: " << r.price << " | Status: " << r.status << endl;
}

// ================== Stack (array) ==================
// used to undo the last processed return

Return stackArr[n];
int top = -1;

bool isStackEmpty() {
    if (top == -1)
        return true;
    else
        return false;
}

bool isStackFull() {
    if (top == n - 1)
        return true;
    else
        return false;
}

int size() {
    return top + 1;
}

void push(Return r) {
    if (isStackFull()) {
        cout << "Stack Overflow!\n";
        return;
    }
    top++;
    stackArr[top] = r;
}

Return peekStack() {
    return stackArr[top];
}

Return pop() {
    Return r = stackArr[top];
    top--;
    return r;
}

// ================== Queue (circular array) ==================
// pending return requests (first come, first served)
// circular: when rear reaches the end it goes back to index 0,
// so free places at the front are used again

Return queueArr[n];
int front = -1, rear = -1;
int queueCount = 0;

bool isQueueEmpty() {
    return queueCount == 0;
}

bool isQueueFull() {
    return queueCount == n;
}

int queueSize() {
    return queueCount;
}

void enqueue(Return r) {
    if (isQueueFull()) {
        cout << "Queue is Full (Overflow)\n";
        return;
    }
    if (front == -1)
        front = 0;
    rear = (rear + 1) % n;
    queueArr[rear] = r;
    queueCount++;
}

Return peek() {
    return queueArr[front];
}

Return dequeue() {
    Return r = queueArr[front];
    queueCount--;
    if (queueCount == 0) {
        front = -1;
        rear = -1;
    } else {
        front = (front + 1) % n;
    }
    return r;
}

void displayQueue() {
    if (isQueueEmpty()) {
        cout << "No pending return requests.\n";
        return;
    }
    cout << "Pending return requests:\n";
    for (int i = 0; i < queueCount; i++) {
        printReturn(queueArr[(front + i) % n]);
    }
    cout << "Total pending: " << queueCount << endl;
}

// ================== Circular Linked List ==================
// chronological history of ALL processed returns (approved and rejected)
// the last node points back to the first node (head), so there is no nullptr at the end

struct ListNode {
    Return data;
    ListNode* next;
};

ListNode* head = nullptr;
int returnCount = 0;

bool isListEmpty() {
    return head == nullptr;
}

// Insert at the end of the list
bool insertAtEnd(Return r) {

    if (r.id <= 0 || r.device.empty() || r.price < 0) {
        cout << "Invalid return data." << endl;
        return false;
    }

    ListNode* newNode = new ListNode;
    newNode->data = r;

    if (head == nullptr) {
        head = newNode;
        newNode->next = head;          // a single node points to itself
    }
    else {
        ListNode* temp = head;

        while (temp->next != head) {   // stop at the last node
            temp = temp->next;
        }

        temp->next = newNode;
        newNode->next = head;          // keep the circle closed
    }

    returnCount++;
    return true;
}

// Delete the last node (the most recently processed return, used by undo)
bool deleteAtEnd() {

    if (head == nullptr) {
        cout << "List is empty." << endl;
        return false;
    }

    // Case 1: only one node
    if (head->next == head) {
        delete head;
        head = nullptr;
        returnCount--;
        return true;
    }

    // Case 2: go to the second last node
    ListNode* temp = head;

    while (temp->next->next != head) {
        temp = temp->next;
    }

    ListNode* last = temp->next;
    temp->next = head;                 // keep the circle closed
    delete last;
    returnCount--;

    return true;
}

// Search a return by ID (returns NULL if not found)
ListNode* searchList(int key) {

    if (head == nullptr)
        return nullptr;

    ListNode* temp = head;

    do {
        if (temp->data.id == key)
            return temp;
        temp = temp->next;
    } while (temp != head);

    return nullptr;
}

// Copy all returns into an array (used for sorting), returns how many
int copyListToArray(Return arr[]) {

    if (head == nullptr)
        return 0;

    int count = 0;
    ListNode* temp = head;

    do {
        arr[count] = temp->data;
        count++;
        temp = temp->next;
    } while (temp != head);

    return count;
}

// Display all returns from the first to the last
void displayList() {

    if (head == nullptr) {
        cout << "No processed returns yet." << endl;
        return;
    }

    cout << "Processed returns history:" << endl;
    ListNode* temp = head;

    do {
        printReturn(temp->data);
        temp = temp->next;
    } while (temp != head);            // stop when we come back to the first node

    cout << "Total processed returns: " << returnCount << endl;
}

// Free all nodes before exiting
void clearList() {

    if (head == nullptr)
        return;

    // break the circle first, then delete like a normal list
    ListNode* last = head;
    while (last->next != head) {
        last = last->next;
    }
    last->next = nullptr;

    while (head != nullptr) {

        ListNode* temp = head;
        head = head->next;

        delete temp;
    }

    returnCount = 0;
}

// ================== BST ==================
// restock inventory of approved devices (sorted by return ID)

struct Node {
    Return data;
    Node *left, *right;

    Node(Return r) {
        data = r;
        left = NULL;
        right = NULL;
    }
};

Node *root = NULL;

// insert a return into the BST (sorted by ID)
Node *insertBST(Node *node, Return r) {
    if (node == NULL)
        return new Node(r);
    if (r.id < node->data.id)
        node->left = insertBST(node->left, r);
    else if (r.id > node->data.id)
        node->right = insertBST(node->right, r);
    else
        cout << "Duplicate return ID, not added.\n";
    return node;
}

// search the BST by ID
Node *searchBST(Node *node, int key) {
    if (node == NULL || node->data.id == key)
        return node;
    if (key < node->data.id)
        return searchBST(node->left, key);
    return searchBST(node->right, key);
}

// find the smallest node in a subtree
Node *minNode(Node *node) {
    while (node->left != NULL) {
        node = node->left;
    }
    return node;
}

// delete a return from the BST
Node *deleteBST(Node *node, int key) {
    if (node == NULL)
        return node;

    if (key < node->data.id)
        node->left = deleteBST(node->left, key);
    else if (key > node->data.id)
        node->right = deleteBST(node->right, key);
    else {
        // node with one child or no child
        if (node->left == NULL) {
            Node *temp = node->right;
            delete node;
            return temp;
        } else if (node->right == NULL) {
            Node *temp = node->left;
            delete node;
            return temp;
        }
        // node with two children: copy the smallest node of the right subtree
        Node *temp = minNode(node->right);
        node->data = temp->data;
        node->right = deleteBST(node->right, temp->data.id);
    }
    return node;
}

// function to print the inorder traversal
void inorderTraversal(Node *node) {
    if (node == NULL)
        return;
    inorderTraversal(node->left);
    printReturn(node->data);
    inorderTraversal(node->right);
}

// preorder traversal (root, left, right)
void preorderTraversal(Node *node) {
    if (node == NULL)
        return;
    printReturn(node->data);
    preorderTraversal(node->left);
    preorderTraversal(node->right);
}

// free all nodes (postorder: children first, then the node)
void clearBST(Node *node) {
    if (node == NULL)
        return;
    clearBST(node->left);
    clearBST(node->right);
    delete node;
}

// ================== Bubble Sort ==================
// sort an array of returns by price (lowest first)
// time: O(n^2) worst case, O(n) if the array is already sorted
void bubbleSortByPrice(Return arr[], int count) {
    for (int i = 0; i < count - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < count - i - 1; j++) {
            if (arr[j].price > arr[j + 1].price) {
                Return temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped)      // no swap in this round -> already sorted
            break;
    }
}

// ================== Main program ==================

int nextId = 1; // auto-increment ID for new return requests

// list of electric devices and return reasons
string devices[6] = {"Laptop", "Smartphone", "Television", "Microwave", "Washing Machine", "Refrigerator"};
string reasons[4] = {"Defective", "Wrong item", "Changed mind", "Damaged in shipping"};

// read an integer safely (returns false if the user typed something else)
bool readInt(int &x) {
    cin >> x;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return false;
    }
    return true;
}

// 1) submit a new return request -> enqueue
void submitReturn() {
    if (isQueueFull()) {
        cout << "Queue is Full, cannot accept more requests.\n";
        return;
    }
    Return r;
    int d, rs;

    cout << "Choose the device:\n";
    for (int i = 0; i < 6; i++) {
        cout << i + 1 << ". " << devices[i] << endl;
    }
    cout << "Enter device number: ";
    if (!readInt(d) || d < 1 || d > 6) {
        cout << "Invalid device.\n";
        return;
    }

    cout << "Choose the reason:\n";
    for (int i = 0; i < 4; i++) {
        cout << i + 1 << ". " << reasons[i] << endl;
    }
    cout << "Enter reason number: ";
    if (!readInt(rs) || rs < 1 || rs > 4) {
        cout << "Invalid reason.\n";
        return;
    }

    cout << "Enter the device price: ";
    cin >> r.price;
    if (cin.fail() || r.price <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid price.\n";
        return;
    }

    r.id = nextId++;
    r.device = devices[d - 1];
    r.reason = reasons[rs - 1];
    r.status = "Pending";

    enqueue(r);
    cout << "Return request #" << r.id << " submitted successfully.\n";
}

// 2) process the next return -> dequeue, then list + BST + stack
void processReturn() {
    if (isQueueEmpty()) {
        cout << "No pending return requests.\n";
        return;
    }
    if (isStackFull()) {
        cout << "Stack is Full, cannot process more returns.\n";
        return;
    }
    Return r = peek();      // look at the first request without removing it
    int choice;

    cout << "Processing: ";
    printReturn(r);
    cout << "1. Approve\n2. Reject\nEnter your choice: ";
    if (!readInt(choice) || (choice != 1 && choice != 2)) {
        cout << "Invalid choice. The request stays in the queue.\n";
        return;
    }
    dequeue();              // remove it only after a valid choice

    if (choice == 1) {
        r.status = "Approved";
        root = insertBST(root, r); // approved device goes back to inventory
        cout << "Return approved. Device added to restock inventory.\n";
    } else {
        r.status = "Rejected";
        cout << "Return rejected.\n";
    }
    insertAtEnd(r); // keep it in the history
    push(r);        // keep it so it can be undone
}

// 5) undo the last processed return -> pop
void undoLast() {
    if (isStackEmpty()) {
        cout << "Stack Underflow! Nothing to undo.\n";
        return;
    }
    Return r = pop();
    deleteAtEnd();  // the undone return is always the last one in the history
    if (r.status == "Approved")
        root = deleteBST(root, r.id);
    cout << "Return #" << r.id << " (" << r.device << ") was undone and removed.\n";
}

// 6) display the restock inventory
void displayInventory() {
    if (root == NULL) {
        cout << "Restock inventory is empty.\n";
        return;
    }
    cout << "Restock inventory (sorted by ID):\n";
    inorderTraversal(root);
}

// 9) search the processed returns history by ID
void searchHistory() {
    int key;
    cout << "Enter return ID: ";
    if (!readInt(key)) {
        cout << "Invalid ID.\n";
        return;
    }
    ListNode* found = searchList(key);
    if (found != nullptr) {
        cout << "Found in history: ";
        printReturn(found->data);
    } else
        cout << "Not found in history.\n";
}

// 10) show the history sorted by price (bubble sort)
void displaySortedHistory() {
    Return arr[n];
    int count = copyListToArray(arr);
    if (count == 0) {
        cout << "No processed returns yet.\n";
        return;
    }
    bubbleSortByPrice(arr, count);
    cout << "Processed returns sorted by price (lowest first):\n";
    for (int i = 0; i < count; i++) {
        printReturn(arr[i]);
    }
}

// 11) display the restock inventory in preorder
void displayInventoryPreorder() {
    if (root == NULL) {
        cout << "Restock inventory is empty.\n";
        return;
    }
    cout << "Restock inventory (preorder):\n";
    preorderTraversal(root);
}

// 12) update the reason of a processed return
// the same return exists in the history, the BST and the stack, so all of them are updated
void updateReason() {
    int key, rs;
    cout << "Enter return ID: ";
    if (!readInt(key)) {
        cout << "Invalid ID.\n";
        return;
    }
    ListNode* found = searchList(key);
    if (found == nullptr) {
        cout << "Not found in history.\n";
        return;
    }
    cout << "Choose the new reason:\n";
    for (int i = 0; i < 4; i++) {
        cout << i + 1 << ". " << reasons[i] << endl;
    }
    cout << "Enter reason number: ";
    if (!readInt(rs) || rs < 1 || rs > 4) {
        cout << "Invalid reason.\n";
        return;
    }
    found->data.reason = reasons[rs - 1];            // history
    Node* inBst = searchBST(root, key);
    if (inBst != NULL)
        inBst->data.reason = reasons[rs - 1];        // BST (only if approved)
    for (int i = 0; i <= top; i++) {                 // stack
        if (stackArr[i].id == key)
            stackArr[i].reason = reasons[rs - 1];
    }
    cout << "Reason updated.\n";
}

// 13) show the size of each structure
void showStatus() {
    cout << "Pending requests (queue): " << queueSize() << " / " << n << endl;
    cout << "Processed returns (history): " << returnCount << endl;
    cout << "Undo stack size: " << size() << " / " << n << endl;
    if (!isQueueEmpty()) {
        cout << "Next in queue: ";
        printReturn(peek());
    }
    if (!isStackEmpty()) {
        cout << "Last processed (top of stack): ";
        printReturn(peekStack());
    }
}

// ================== main ==================
int main() {
    int choice, key;

    while (true) {
        cout << "\n===== Retail Return Management System =====\n";
        cout << "1. Submit a return request\n";
        cout << "2. Process the next return\n";
        cout << "3. Display pending requests\n";
        cout << "4. Display processed returns history\n";
        cout << "5. Undo the last processed return\n";
        cout << "6. Display restock inventory\n";
        cout << "7. Search restock inventory by ID\n";
        cout << "8. Search processed returns history by ID\n";
        cout << "9. Display history sorted by price\n";
        cout << "10. Display restock inventory (preorder)\n";
        cout << "11. Update the reason of a processed return\n";
        cout << "12. Show sizes and top elements\n";
        cout << "13. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        // stop if the input is not a number
        if (cin.eof())      // input stream closed -> stop instead of looping forever
            return 0;
        if (cin.fail()) {
            cout << "Invalid Choice\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (choice) {
        case 1:
            submitReturn();
            break;
        case 2:
            processReturn();
            break;
        case 3:
            displayQueue();
            break;
        case 4:
            displayList();
            break;
        case 5:
            undoLast();
            break;
        case 6:
            displayInventory();
            break;
        case 7:
            cout << "Enter return ID: ";
            if (!readInt(key)) {
                cout << "Invalid ID.\n";
                break;
            }
            if (searchBST(root, key) != NULL) {
                cout << "Found in inventory: ";
                printReturn(searchBST(root, key)->data);
            } else
                cout << "Not found in inventory.\n";
            break;
        case 8:
            searchHistory();
            break;
        case 9:
            displaySortedHistory();
            break;
        case 10:
            displayInventoryPreorder();
            break;
        case 11:
            updateReason();
            break;
        case 12:
            showStatus();
            break;
        case 13:
            clearList();        // free the memory before leaving
            clearBST(root);
            root = NULL;
            cout << "Exiting program...\n";
            return 0;
        default:
            cout << "Invalid Choice\n";
        }
    }
    return 0;
}
