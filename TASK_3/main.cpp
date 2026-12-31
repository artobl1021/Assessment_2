#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

// Stores the details for a single product
struct Product {
	int id = 0;
	std::string name;
	int quantity = 0;
};

// Searches the list by ID and returns a pointer to the product, or nullptr if not found
Product* findProduct(std::vector<Product>& products, int id) {
	for (Product& product : products) {
		if (product.id == id) {
			return &product;
		}
	}
	return nullptr;
}

// Prints all products lined up in neat columns
void displayProducts(const std::vector<Product>& products) {
	// Print the column titles and a divider line
	std::cout << std::left
		<< std::setw(8) << "ID"
		<< std::setw(20) << "Name"
		<< std::setw(10) << "Quantity" << std::endl;
	std::cout << std::string(38, '-') << std::endl;

	// Print each product using the same column widths
	for (const Product& product : products) {
		std::cout << std::left
			<< std::setw(8) << product.id
			<< std::setw(20) << product.name
			<< std::setw(10) << product.quantity << std::endl;
	}
}

int main() {
	// Set up the inventory
	std::vector<Product> products = {
		{ 1, "Headphones", 50 },
		{ 2, "Laptop Stand", 46 },
		{ 3, "Wireless Mouse", 33 },
		{ 4, "RAM DDR5", 55 },
		{ 5, "Graphic Card", 6 }
	};

	// Ask the user for a product ID and make sure it's a valid number
	int searchId = 0;
	int restockAmount = 0;
	std::cout << "Enter Product ID: " << std::endl;
	std::cin >> searchId;
	if (std::cin.fail()) {
		std::cout << "Enter valid numeric product ID." << std::endl;
		return 1;
	}

	// Ask how much to add and make sure it's a positive number
	std::cout << "Enter restock amount: " << std::endl;
	std::cin >> restockAmount;
	if (std::cin.fail() || restockAmount <= 0) {
		std::cout << "Restock amount has to be positive number." << std::endl;
		return 1;
	}

	// Look for the matching product in the list
	Product* found = findProduct(products, searchId);

	// Stop if the product wasn't found
	if (found == nullptr) {
		std::cout << "Product not found." << std::endl;
		return 1;
	}
	// Add the restock amount to the product we found and confirm the update
	else {
		(*found).quantity += restockAmount;
		std::cout << "Updated " << (*found).name << " to " << (*found).quantity << "." << std::endl;
	}

	// Show the full inventory after the update
	std::cout << "Updated Inventory:" << std::endl;
	displayProducts(products);

	// List any products that have fewer than 8 left in stock
	std::cout << "Low Stock Inventory: " << std::endl;
	bool hasLowStock = false;
	for (const Product& product : products) {
		if (product.quantity < 8) {
			std::cout << product.name << " (" << product.quantity << ")" << std::endl;
			hasLowStock = true;
		}
	}

	return 0;
}