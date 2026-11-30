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
Barang data[MAX];
int count = 0;


// Write all items in the array to inventaris.txt (code|name|category|price|stock)
void saveData() {
	ofstream File("inventaris.txt");
	for (int i = 0; i < count; i++) {
		File << data[i].code << "|" << data[i].name << "|" << data[i].category << "|" << data[i].price << "|" << data[i].stock << endl;
	}
	File.close();
}

// Read inventaris.txt line by line, split by '|', fill the array
void loadData() {
	count = 0;
	ifstream File("inventaris.txt");
	if (!File.is_open()) {
		return;
	}

	string baris;

	while (count < MAX && getline(File, baris)) {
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

		data[count].code = Bagian[0];
		data[count].name = Bagian[1];
		data[count].category = Bagian[2];
		data[count].price = stoi(Bagian[3]);
		data[count].stock = stoi(Bagian[4]);
		count++;
	}
	File.close();
}


// Add a new item (code must be unique, price and stock must not be negative)
void addItem() {
	if (count >= MAX) {
		cout << "Data is full." << endl;
		return;
	}
	string code;
	cout << "Enter item code: ";
	cin >> code;

	for (int i = 0; i < count; i++) {
		if (data[i].code == code) {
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
	data[count].code = code;
	data[count].name = name;
	data[count].category = category;
	data[count].price = price;
	data[count].stock = stock;
	count++;

	cout << "Item added successfully." << endl;
}

// Show all items as a table
void displayItems() {
	if (count == 0) {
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

	for (int i = 0; i < count; i++) {
		cout << left
			<< setw(8) << data[i].code
			<< setw(20) << data[i].name
			<< setw(14) << data[i].category
			<< setw(10) << data[i].price
			<< setw(6) << data[i].stock << endl;
	}
}

//Titto yyy

//Sort items ascending by item (selection)
//Mandatory for binary search btw
void sortByCode() {
	for (int i = 0; i < count - 1; i++) {
		int minIdx = i;
		for (int j = i + 1; j < count; j++) {
			if (data[j].code < data[minIdx].code) minIdx = j;
		}
		if (minIdx != i) {
			Barang temp = data[i];
			data[i] = data[minIdx];
			data[minIdx] = temp;
		}
	}
}

//Sort items by criteria (1: name, 2: price, 3: stock) and its order
void sortItems(int criteria, bool ascending) {
	for (int i = 0; i < count - 1; i++) {
		int targetIdx = i;
		for (int j = i + 1; j < count; j++) {
			bool condition = false;
			if (criteria == 1) condition = ascending ? (data[j].name < data[targetIdx].name) : (data[j].name > data[targetIdx].name);
			else if (criteria == 2) condition = ascending ? (data[j].price < data[targetIdx].price) : (data[j].price > data[targetIdx].price);
			else if (criteria == 3) condition = ascending ? (data[j].stock < data[targetIdx].stock) : (data[j].stock > data[targetIdx].stock);

			if (condition) targetIdx = j;
		}
		if (targetIdx != i) {
			Barang temp = data[i];
			data[i] = data[targetIdx];
			data[targetIdx] = temp;
		}
	}
}

//Display sorting prompt, validate inputs, sort items, and show the sorted table
void sortMenu() {
	if (count == 0) {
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
	for (int i = 0; i < count; i++) {
		if (data[i].code == targetCode) {
			return i;
		}
	}
	return -1;
}

// Linear search by item name
int linearSearchByName(string targetName) {
	for (int i = 0; i < count; i++) {
		if (data[i].name == targetName) {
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
	if (data[mid].code == targetCode) {
		return mid;
	}
	else if (data[mid].code > targetCode) {
		return binarySearch(targetCode, left, mid - 1);
	}
	else {
		return binarySearch(targetCode, mid + 1, right);
	}
}

// Search menu for finding an item by code (binary search) or name (linear search)
void searchItem() {
	if (count == 0) {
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
		idx = binarySearch(targetCode, 0, count - 1);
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
		cout << "Code     : " << data[idx].code << endl;
		cout << "Name     : " << data[idx].name << endl;
		cout << "Category : " << data[idx].category << endl;
		cout << "Price    : " << data[idx].price << endl;
		cout << "Stock    : " << data[idx].stock << endl;
	}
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
			// editItem();
			cout << "Not merged yet." << endl;
			break;
		case 4: // Fafa
			// deleteItem();
			cout << "Not merged yet." << endl;
			break;
		case 5: // Titto
			// searchItem();
			cout << "Not merged yet." << endl;
			break;
		case 6: // Titto
			// read criteria (1 name, 2 price, 3 stock) and direction, then:
			// sortItems(criteria, direction == 1);
			// displayItems();
			cout << "Not merged yet." << endl;
			break;
		case 7: // Ganggas
			// stockTransaction();
			cout << "Not merged yet." << endl;
			break;
		case 8: // Ganggas
			// report();
			cout << "Not merged yet." << endl;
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
