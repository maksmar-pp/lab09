#include <iostream>
#include <limits>
#include <string>

using std::string;

struct Node {
	int key;
	string data;
	Node* next = nullptr;
};

Node* head = nullptr;
Node* lastAdded = nullptr;

void insertNode(int key, string data = "<None>");
void insertGrowinglyNode(int key, string data = "<None>");
void displayList(Node* listHead = head);
void freeList(Node*& listHead, Node*& listTail);
void deleteElement(Node* elementToRemove);
bool deleteNode(int key);
int deleteAll(int key);
bool modifyNode(int key, int newKey, string data);
void getStats();
Node* findNode(int key);
void displayFoundNode(int key);
void reverseList();
Node* copyList(Node* sourceHead);
Node* getNodeByIndex(int index);
int readInt(const string& prompt);

int main() {
	while (true) {
		displayList();

		std::cout << "1. Insert element\n"
			<< "2. Delete element by number\n"
			<< "3. Display list\n"
			<< "4. Modify element by key\n"
			<< "5. Get stats\n"
			<< "6. Find node by key\n"
			<< "7. Insert sorted (ascending)\n"
			<< "8. Delete all by key\n"
			<< "9. Exit\n"
			<< "10. Reverse list\n"
			<< "11. Copy list and test independence\n";

		int choice = readInt("Your choice: ");

		switch (choice) {
		case 1: {
			int n = readInt("Enter number of nodes: ");
			for (int i = 0; i < n; ++i) {
				std::cout << i + 1 << ". ";
				int key = readInt("Key: ");
				std::cout << "Data: ";
				string data;
				std::getline(std::cin, data);
				if (data.empty()) {
					insertNode(key);
				}
				else {
					insertNode(key, data);
				}
			}
			break;
		}
		case 2: {
			displayList();
			if (head == nullptr) {
				std::cout << "List is empty.\n";
				break;
			}
			int index = readInt("Enter element number to delete: ");
			Node* target = getNodeByIndex(index);
			if (target == nullptr) {
				std::cout << "Invalid element number.\n";
			}
			else {
				deleteElement(target);
				std::cout << "Element deleted.\n";
			}
			break;
		}
		case 3: {
			displayList();
			break;
		}
		case 4: {
			int key = readInt("Key to modify: ");
			int newKey = readInt("New key: ");
			std::cout << "New data: ";
			string data;
			std::getline(std::cin, data);
			if (modifyNode(key, newKey, data)) {
				std::cout << "Node modified.\n";
			}
			else {
				std::cout << "Node not found.\n";
			}
			break;
		}
		case 5: {
			getStats();
			break;
		}
		case 6: {
			int key = readInt("Key to find: ");
			displayFoundNode(key);
			break;
		}
		case 7: {
			int key = readInt("Key: ");
			std::cout << "Data: ";
			string data;
			std::getline(std::cin, data);
			if (data.empty()) {
				insertGrowinglyNode(key);
			}
			else {
				insertGrowinglyNode(key, data);
			}
			break;
		}
		case 8: {
			int key = readInt("Key to delete all occurrences: ");
			int removed = deleteAll(key);
			std::cout << "Deleted " << removed << " element(s).\n";
			break;
		}
		case 9: {
			freeList(head, lastAdded);
			return 0;
		}
		case 10: {
			reverseList();
			std::cout << "List reversed.\n";
			break;
		}
		case 11: {
			Node* copiedHead = copyList(head);
			Node* copiedTail = copiedHead;
			while (copiedTail != nullptr && copiedTail->next != nullptr) {
				copiedTail = copiedTail->next;
			}
			std::cout << "Original list:\n";
			displayList(head);
			std::cout << "Copied list:\n";
			displayList(copiedHead);
			if (copiedHead != nullptr) {
				copiedHead->key = -999;
				copiedHead->data = "MODIFIED";
				std::cout << "After modifying copy head:\n";
				std::cout << "Original list:\n";
				displayList(head);
				std::cout << "Copied list:\n";
				displayList(copiedHead);
			}
			freeList(copiedHead, copiedTail);
			break;
		}
		default: {
			std::cout << "Unknown option.\n";
			break;
		}
		}
	}
}

int readInt(const string& prompt) {
	int value;
	std::cout << prompt;
	while (!(std::cin >> value)) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Error. " << prompt;
	}
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	return value;
}

void insertNode(int key, string data) {
	Node* newNode = new Node{ key, data, nullptr };
	if (head == nullptr) {
		head = newNode;
	}
	else {
		lastAdded->next = newNode;
	}
	lastAdded = newNode;
}

void displayList(Node* listHead) {
	std::cout << "List:\n";
	int idx = 1;
	for (Node* temp = listHead; temp != nullptr; temp = temp->next) {
		std::cout << "\t" << idx++ << ". Key: " << temp->key << " data: " << temp->data << "\n";
	}
	std::cout << string(40, '-') << "\n";
}

void freeList(Node*& listHead, Node*& listTail) {
	while (listHead != nullptr) {
		Node* temp = listHead;
		listHead = listHead->next;
		delete temp;
	}
	listTail = nullptr;
}

Node* getNodeByIndex(int index) {
	if (index < 1) {
		return nullptr;
	}
	int currentIdx = 1;
	for (Node* temp = head; temp != nullptr; temp = temp->next) {
		if (currentIdx == index) {
			return temp;
		}
		currentIdx++;
	}
	return nullptr;
}

void deleteElement(Node* elementToRemove) {
	if (head == nullptr || elementToRemove == nullptr) {
		return;
	}

	if (head == elementToRemove && elementToRemove->next == nullptr) {
		head = nullptr;
		lastAdded = nullptr;
		delete elementToRemove;
		return;
	}

	if (head == elementToRemove && elementToRemove->next != nullptr) {
		head = elementToRemove->next;
		delete elementToRemove;
		return;
	}

	Node* element = head;
	while (element != nullptr && element->next != elementToRemove) {
		element = element->next;
	}

	if (element == nullptr) {
		return;
	}

	if (elementToRemove->next == nullptr) {
		element->next = nullptr;
		lastAdded = element;
	}
	else {
		element->next = elementToRemove->next;
	}

	delete elementToRemove;
}

bool deleteNode(int key) {
	Node* curr = head;
	Node* prev = nullptr;
	while (curr != nullptr) {
		if (curr->key == key) {
			if (prev == nullptr) {
				head = curr->next;
			}
			else {
				prev->next = curr->next;
			}
			if (curr == lastAdded) {
				lastAdded = prev;
			}
			delete curr;
			return true;
		}
		prev = curr;
		curr = curr->next;
	}
	return false;
}

bool modifyNode(int key, int newKey, string data) {
	for (Node* temp = head; temp != nullptr; temp = temp->next) {
		if (temp->key == key) {
			temp->key = newKey;
			temp->data = data;
			return true;
		}
	}
	return false;
}

void getStats() {
	if (head == nullptr) {
		std::cout << "No elements.\n";
		return;
	}

	int count = 0;
	int sum = 0;
	int min = head->key;
	int max = head->key;

	for (Node* temp = head; temp != nullptr; temp = temp->next) {
		count++;
		sum += temp->key;
		if (temp->key < min) {
			min = temp->key;
		}
		if (temp->key > max) {
			max = temp->key;
		}
	}

	double avg = static_cast<double>(sum) / count;
	std::cout << "Count: " << count << "\n"
		<< "Sum: " << sum << "\n"
		<< "Min: " << min << "\n"
		<< "Max: " << max << "\n"
		<< "Avg: " << avg << "\n";
}

Node* findNode(int key) {
	for (Node* temp = head; temp != nullptr; temp = temp->next) {
		if (temp->key == key) {
			return temp;
		}
	}
	return nullptr;
}

void displayFoundNode(int key) {
	Node* found = findNode(key);
	if (found == nullptr) {
		std::cout << "Key " << key << " not found.\n";
	}
	else {
		std::cout << "Found -> Key: " << found->key << " data: " << found->data << "\n";
	}
}

void insertGrowinglyNode(int key, string data) {
	Node* newNode = new Node{ key, data, nullptr };
	if (head == nullptr) {
		head = newNode;
		lastAdded = newNode;
		return;
	}

	if (newNode->key < head->key) {
		newNode->next = head;
		head = newNode;
		return;
	}

	for (Node* curr = head; curr != nullptr; curr = curr->next) {
		if (curr->next == nullptr) {
			curr->next = newNode;
			lastAdded = newNode;
			return;
		}
		if (curr->key <= newNode->key && curr->next->key > newNode->key) {
			newNode->next = curr->next;
			curr->next = newNode;
			return;
		}
	}
}

int deleteAll(int key) {
	if (head == nullptr) {
		return 0;
	}
	int count = 0;
	Node* curr = head;
	Node* prev = nullptr;
	while (curr != nullptr) {
		if (curr->key == key) {
			Node* toDelete = curr;
			curr = curr->next;
			if (prev == nullptr) {
				head = curr;
			}
			else {
				prev->next = curr;
			}
			if (toDelete == lastAdded) {
				lastAdded = prev;
			}
			delete toDelete;
			count++;
		}
		else {
			prev = curr;
			curr = curr->next;
		}
	}
	return count;
}

void reverseList() {
	Node* prev = nullptr;
	Node* curr = head;
	Node* next = nullptr;
	while (curr != nullptr) {
		next = curr->next;
		curr->next = prev;
		prev = curr;
		curr = next;
	}
	lastAdded = head;
	head = prev;
}

Node* copyList(Node* sourceHead) {
	if (sourceHead == nullptr) {
		return nullptr;
	}
	Node* newHead = new Node{ sourceHead->key, sourceHead->data, nullptr };
	Node* currSource = sourceHead->next;
	Node* temp = newHead;
	while (currSource != nullptr) {
		Node* newNode = new Node{ currSource->key, currSource->data, nullptr };
		temp->next = newNode;
		temp = temp->next;
		currSource = currSource->next;
	}
	return newHead;
}