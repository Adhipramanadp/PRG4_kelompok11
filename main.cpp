#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
using namespace std;

// ---------------------------------------------------------------
// Inventory Management System (C++ console)
// Data structure: struct Barang + array daftar[MAX] + counter jumlah
// ---------------------------------------------------------------

struct Barang {
	string code;
	string name;
	string category;
	int price;
	int stock;
};

const int MAX = 100;
Barang Items[MAX];
int itemCount = 0;


// Write all items in the array to inventaris.txt (code|name|category|price|stock)
void saveData() {
	ofstream File("inventaris.txt");
	for (int i = 0; i < itemCount; i++) {
		File << Items[i].code << "|" << Items[i].name << "|" << Items[i].category << "|" << Items[i].price << "|" << Items[i].stock << endl;
	}
	File.close();
}

// Read inventaris.txt line by line, split by '|', fill the array
void loadData() {
	itemCount = 0;
	ifstream File("inventaris.txt");
	if (!File.is_open()) {
		return;
	}

	string baris;

	while (itemCount < MAX && getline(File, baris)) {
		if (baris == "") {
			continue;
		}
		string Bagian[5];
		size_t awal = 0;
		for (int i = 0; i < 4; i++) {
			size_t pos = baris.find("|", awal);
			Bagian[i] = baris.substr(awal, pos - awal);
			awal = pos + 1;
		}
		Bagian[4] = baris.substr(awal);

		Items[itemCount].code = Bagian[0];
		Items[itemCount].name = Bagian[1];
		Items[itemCount].category = Bagian[2];
		Items[itemCount].price = stoi(Bagian[3]);
		Items[itemCount].stock = stoi(Bagian[4]);
		itemCount++;
	}
	File.close();
}


// Add a new item (code must be unique, price and stock must not be negative)
void addItem() {
	if (itemCount >= MAX) {
		cout << "Data is full." << endl;
		return;
	}
	string code;
	cout << "Enter item code: ";
	cin >> code;

	for (int i = 0; i < itemCount; i++) {
		if (Items[i].code == code) {
			cout << "Code already exists." << endl;
			return;
		}
	}
	string name, category;
	int price, stock;

	cin.ignore();
	cout << "Enter item name: ";
	getline(cin, name);
	cout << "Enter item category: ";
	getline(cin, category);
	cout << "Enter item price: ";
	cin >> price;
	cout << "Enter item stock: ";
	cin >> stock;

	if (cin.fail()) {
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Invalid input." << endl;
		return;
	}
	if (code.find('|') != string::npos || name.find('|') != string::npos || category.find('|') != string::npos) {
		cout << "Invalid input. Do not use the '|' character." << endl;
		return;
	}
	if (price < 0 || stock < 0) {
		cout << "Invalid input. Price and stock cannot be negative." << endl;
		return;
	}
	Items[itemCount].code = code;
	Items[itemCount].name = name;
	Items[itemCount].category = category;
	Items[itemCount].price = price;
	Items[itemCount].stock = stock;
	itemCount++;

	cout << "Item added successfully." << endl;
}

// Show all items as a table
void displayItems() {
	if (itemCount == 0) {
		cout << "Data is empty." << endl;
		return;
	}
	cout << left
		<< setw(8) << "Code"
		<< setw(20) << "Name"
		<< setw(14) << "Category"
		<< setw(10) << "Price"
		<< setw(6) << "Stock" << endl;
	cout << string(58, '-') << endl;

	for (int i = 0; i < itemCount; i++) {
		cout << left
			<< setw(8) << Items[i].code
			<< setw(20) << Items[i].name
			<< setw(14) << Items[i].category
			<< setw(10) << Items[i].price
			<< setw(6) << Items[i].stock << endl;
	}
}



//Sort items ascending by item (selection), mandatory for binary search
void sortByCode() {
	for (int i = 0; i < itemCount - 1; i++) {
		int minIdx = i;
		for (int j = i + 1; j < itemCount; j++) {
			if (Items[j].code < Items[minIdx].code) minIdx = j;
		}
		if (minIdx != i) {
			Barang temp = Items[i];
			Items[i] = Items[minIdx];
			Items[minIdx] = temp;
		}
	}
}

//Sort items by criteria (1: name, 2: price, 3: stock) and its order
void sortItems(int criteria, bool ascending) {
	for (int i = 0; i < itemCount - 1; i++) {
		int targetIdx = i;
		for (int j = i + 1; j < itemCount; j++) {
			bool condition = false;
			if (criteria == 1) condition = ascending ? (Items[j].name < Items[targetIdx].name) : (Items[j].name > Items[targetIdx].name);
			else if (criteria == 2) condition = ascending ? (Items[j].price < Items[targetIdx].price) : (Items[j].price > Items[targetIdx].price);
			else if (criteria == 3) condition = ascending ? (Items[j].stock < Items[targetIdx].stock) : (Items[j].stock > Items[targetIdx].stock);

			if (condition) targetIdx = j;
		}
		if (targetIdx != i) {
			Barang temp = Items[i];
			Items[i] = Items[targetIdx];
			Items[targetIdx] = temp;
		}
	}
}

//Display sorting prompt, validate inputs, sort items, and show the sorted table
void sortMenu() {
	if (itemCount == 0) {
		cout << "Data is empty." << endl;
		return;
	}

	int criteria, direction;
	cout << "Sort by:" << endl;
	cout << "1. Name" << endl;
	cout << "2. Price" << endl;
	cout << "3. Stock" << endl;
	cout << "Enter criteria (1-3): ";
	cin >> criteria;

	if (cin.fail() || criteria < 1 || criteria > 3) {
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Invalid input." << endl;
		return;
	}

	cout << "Order:" << endl;
	cout << "1. Ascending" << endl;
	cout << "2. Descending" << endl;
	cout << "Enter order (1-2): ";
	cin >> direction;

	if (cin.fail() || (direction != 1 && direction != 2)) {
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Invalid input." << endl;
		return;
	}

	sortItems(criteria, direction == 1);
	displayItems();
}

// Linear search by item code
int linearSearchByCode(string targetCode) {
	for (int i = 0; i < itemCount; i++) {
		if (Items[i].code == targetCode) {
			return i;
		}
	}
	return -1;
}

// Linear search by item name
int linearSearchByName(string targetName) {
	for (int i = 0; i < itemCount; i++) {
		if (Items[i].name == targetName) {
			return i;
		}
	}
	return -1;
}

// Recursive binary search by item code (array must be sorted by code first)
int binarySearch(string targetCode, int left, int right) {
	if (left > right) {
		return -1;
	}
	int mid = left + (right - left) / 2;
	if (Items[mid].code == targetCode) {
		return mid;
	}
	else if (Items[mid].code > targetCode) {
		return binarySearch(targetCode, left, mid - 1);
	}
	else {
		return binarySearch(targetCode, mid + 1, right);
	}
}

// Search menu for finding an item by code (binary search) or name (linear search)
void searchItem() {
	if (itemCount == 0) {
		cout << "Data is empty." << endl;
		return;
	}

	int searchChoice;
	cout << "Search by:" << endl;
	cout << "1. Code (Binary Search)" << endl;
	cout << "2. Name (Linear Search)" << endl;
	cout << "Enter choice (1-2): ";
	cin >> searchChoice;

	if (cin.fail() || (searchChoice != 1 && searchChoice != 2)) {
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Invalid input." << endl;
		return;
	}

	int idx = -1;
	if (searchChoice == 1) {
		string targetCode;
		cout << "Enter item code: ";
		cin >> targetCode;
		sortByCode();
		idx = binarySearch(targetCode, 0, itemCount - 1);
	}
	else {
		string targetName;
		cin.ignore();
		cout << "Enter item name: ";
		getline(cin, targetName);
		idx = linearSearchByName(targetName);
	}

	if (idx == -1) {
		cout << "Item not found." << endl;
	}
	else {
		cout << "Item found:" << endl;
		cout << "Code     : " << Items[idx].code << endl;
		cout << "Name     : " << Items[idx].name << endl;
		cout << "Category : " << Items[idx].category << endl;
		cout << "Price    : " << Items[idx].price << endl;
		cout << "Stock    : " << Items[idx].stock << endl;
	}
}

void editItem() {
	string code;
	cout << "Enter item code: ";
	cin >> code;

	int idx = linearSearchByCode(code);
	if (idx == -1) {
		cout << "Item not found." << endl;
		return;
	}

	string name, category;
	int price, stock;

	cin.ignore();
	cout << "Enter new item name: ";
	getline(cin, name);
	cout << "Enter new item category: ";
	getline(cin, category);
	cout << "Enter new item price: ";
	cin >> price;
	cout << "Enter new item stock: ";
	cin >> stock;

	if (cin.fail()) {
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Invalid input." << endl;
		return;
	}

	if (price < 0 || stock < 0) {
		cout << "Invalid input." << endl;
		return;
	}

	Items[idx].name = name;
	Items[idx].category = category;
	Items[idx].price = price;
	Items[idx].stock = stock;

	cout << "Item updated." << endl;
}

const int LOW_STOCK = 10; // items with stock below this value are listed as low stock

// Stock in / stock out for an existing item (stock can never become negative)
void stockTransaction() {
	string code;
	cout << "Enter item code: ";
	cin >> code;
	int idx = linearSearchByCode(code);
	if (idx == -1) {
		cout << "Item not found." << endl;
		return;
	}
	cout << "Item: " << Items[idx].name << " (current stock: " << Items[idx].stock << ")" << endl;
	cout << "1. Stock in" << endl;
	cout << "2. Stock out" << endl;
	cout << "Enter choice: ";
	int type;
	cin >> type;
	if (cin.fail() || (type != 1 && type != 2)) {
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Invalid choice." << endl;
		return;
	}
	int qty;
	cout << "Enter quantity: ";
	cin >> qty;
	if (cin.fail()) {
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Invalid input." << endl;
		return;
	}
	if (qty <= 0) {
		cout << "Invalid input. Quantity must be greater than 0." << endl;
		return;
	}
	if (type == 1) {
		Items[idx].stock += qty;
		cout << "Stock added. New stock: " << Items[idx].stock << endl;
	}
	else {
		if (qty > Items[idx].stock) {
			cout << "Insufficient stock." << endl;
			return;
		}
		Items[idx].stock -= qty;
		cout << "Stock reduced. New stock: " << Items[idx].stock << endl;
	}
}

// Recursive: total inventory value (price * stock) from index idx to the last item
long long totalValue(int idx) {
	if (idx == itemCount) {
		return 0;
	}
	return (long long)Items[idx].price * Items[idx].stock + totalValue(idx + 1);
}

// Report: low stock items + total inventory value
void report() {
	if (itemCount == 0) {
		cout << "Data is empty." << endl;
		return;
	}
	cout << "Low stock items (stock < " << LOW_STOCK << "):" << endl;
	bool found = false;
	for (int i = 0; i < itemCount; i++) {
		if (Items[i].stock < LOW_STOCK) {
			cout << Items[i].code << " - " << Items[i].name << " (stock: " << Items[i].stock << ")" << endl;
			found = true;
		}
	}
	if (!found) {
		cout << "None." << endl;
	}
	cout << "Total inventory value: " << totalValue(0) << endl;
}


void deleteItem() {
	string code;
	cout << "Enter item code: ";
	cin >> code;

	int idx = linearSearchByCode(code);
	if (idx == -1) {
		cout << "Item not found." << endl;
		return;
	}

	for (int i = idx; i < itemCount - 1; i++) {
		Items[i] = Items[i + 1];
	}

	itemCount--;
	cout << "Item deleted successfully." << endl;
}

// Print the main menu
void menu() {
	cout << "======== INVENTORY ========" << endl;
	cout << "1. Add item" << endl;
	cout << "2. Display items" << endl;
	cout << "3. Edit item" << endl;
	cout << "4. Delete item" << endl;
	cout << "5. Search item" << endl;
	cout << "6. Sort items" << endl;
	cout << "7. Stock transaction" << endl;
	cout << "8. Report" << endl;
	cout << "0. Exit" << endl;
	cout << "Enter your choice: ";
}

int main() {
	loadData();
	int choice;
	do {
		menu();
		cin >> choice;
		if (cin.fail()) {
			cin.clear();
			cin.ignore(1000, '\n');
			choice = -1;
		}

		switch (choice) {
		case 1:
			addItem();
			break;
		case 2:
			displayItems();
			break;

		case 3: // Fafa
			editItem();
			break;
		case 4: // Fafa
			deleteItem();
			break;
		case 5: // Titto
			searchItem();
			break;
		case 6: // Titto
			sortMenu();
			break;
		case 7: // Ganggas
			// stockTransaction();
			stockTransaction();
			break;
		case 8: // Ganggas
			// report();
			report();
			break;
		case 0:
			saveData();
			cout << "Exiting program..." << endl;
			break;
		default:
			cout << "Invalid choice. Please try again." << endl;
		}
	} while (choice != 0);
	return 0;
}