#include  <iostream>

void applyAdjustment(int* array, const int size, int adjustment) {
	for (int i = 0; i < size; ++i) {
		*(array + i) += adjustment;
	}
}	

void displayArray(const int* array, const int size) {
	std::cout << "Numbers in array: ";
	for (int i = 0; i < size; ++i) {
		std::cout << *(array + i) << ' ';
	}
}

int main() {
	const int SIZE = 6;
	int array[SIZE]{ 12, 18, 25, 31, 44, 50 };
	displayArray(array, SIZE);
	std::cout << "Enter the adjustment amount, value can be positive or negative: " << std::endl;
	int adjustment = 0;
	std::cin >> adjustment;
	if (!std::cin) {
		std::cout << "Wrong input, enter a whole positive or negative integer.";
		return 1;
	}
	applyAdjustment(array, SIZE, adjustment);
	displayArray(array, SIZE);

	return 0;
}