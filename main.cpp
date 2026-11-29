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
Barang daftar[MAX];
int jumlah = 0;


// Write all items in the array to inventaris.txt (code|name|category|price|stock)
void saveData() {
	ofstream File("inventaris.txt");
	for (int i = 0; i < jumlah; i++) {
		File << daftar[i].code << "|" << daftar[i].name << "|" << daftar[i].category << "|" << daftar[i].price << "|" << daftar[i].stock << endl;
	}
	File.close();
}

// Read inventaris.txt line by line, split by '|', fill the array
void loadData() {
	jumlah = 0;
	ifstream File("inventaris.txt");
	if (!File.is_open()) {
		return;
	}

	string baris;

	while (jumlah < MAX && getline(File, baris)) {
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

		daftar[jumlah].code = Bagian[0];
		daftar[jumlah].name = Bagian[1];
		daftar[jumlah].category = Bagian[2];
		daftar[jumlah].price = stoi(Bagian[3]);
		daftar[jumlah].stock = stoi(Bagian[4]);
		jumlah++;
	}
	File.close();
}


// Add a new item (code must be unique, price and stock must not be negative)
void addItem() {
	if (jumlah >= MAX) {
		cout << "Data is full." << endl;
		return;
	}
	string code;
	cout << "Enter item code: ";
	cin >> code;

	for (int i = 0; i < jumlah; i++) {
		if (daftar[i].code == code) {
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
	daftar[jumlah].code = code;
	daftar[jumlah].name = name;
	daftar[jumlah].category = category;
	daftar[jumlah].price = price;
	daftar[jumlah].stock = stock;
	jumlah++;

	cout << "Item added successfully." << endl;
}

// Show all items as a table
void displayItems() {
	if (jumlah == 0) {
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

	for (int i = 0; i < jumlah; i++) {
		cout << left
			<< setw(8) << daftar[i].code
			<< setw(20) << daftar[i].name
			<< setw(14) << daftar[i].category
			<< setw(10) << daftar[i].price
			<< setw(6) << daftar[i].stock << endl;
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