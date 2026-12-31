#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

int main() {
	// Open the expenses file for reading
	std::ifstream expensesFile("expenses.txt");

	// Stop if the file couldn't be opened
	if (!expensesFile) {
		std::cerr << "File could not be opened." << std::endl;
		return 1;
	}

	std::string category;
	std::string maxCategory;
	double amount = 0.0;
	double totalAmount = 0.0;
	double maxAmount = 0.0;
	int recordCount = 0;

	// Read each category and amount from the file one pair at a time
	while (expensesFile >> category >> amount) {
		++recordCount; // Count each entry starting from 1
		totalAmount += amount;

		// Keep track of the highest expense found so far
		if (amount > maxAmount) {
			maxAmount = amount;
			maxCategory = category;
		}
	}

	// Close the input file now that we're done reading
	expensesFile.close();

	// Always show amounts with 2 decimal places
	std::cout << std::fixed << std::setprecision(2);
	std::cout << "Total records: " << recordCount << std::endl;
	std::cout << "Total expense amount: " << totalAmount << std::endl;
	std::cout << "Highest expense: " << maxAmount << " in category " << maxCategory << "." << std::endl;

	// Create the summary file for writing
	std::ofstream expenseSummary("expense_summary.txt");
	if (!expenseSummary) {
		std::cerr << "Could not create file." << std::endl;
		return 1;
	}
	else {
		std::cout << "File created." << std::endl;
	}

	// Write the same summary results to the output file
	expenseSummary << std::fixed << std::setprecision(2);
	expenseSummary << "Total records: " << recordCount << std::endl;
	expenseSummary << "Total expense amount: " << totalAmount << std::endl;
	expenseSummary << "Highest expense: " << maxAmount << " in category " << maxCategory << "." << std::endl;

	// Close the output file to make sure everything is saved
	expenseSummary.close();

	std::cout << "File updated successfully." << std::endl;

	return 0;
}