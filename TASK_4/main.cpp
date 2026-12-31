#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>

// Create structure for WeatherRecord.
struct WeatherRecord {
	std::string date;
	double temperature;
	int humidity;
};

// Parse function. Returns true If line was valid and populated.
bool parseLine(const std::string& line, WeatherRecord& record) {
	std::stringstream ss(line);
	std::string dateStr, tempStr, humidityStr;

	// Extract condition. It checks for comma-separated fields. If any of them are missing
	// it returns false.
	if (!std::getline(ss, dateStr, ',') ||
		!std::getline(ss, tempStr, ',') ||
		!std::getline(ss, humidityStr, ',')) {
		return false;
	}

	// Check if any of the fields are empty.
	if (dateStr.empty() || tempStr.empty() || humidityStr.empty()) {
		return false;
	}
	// Attempt to convert the text fields into numeric values.
	try {
		double temperature = std::stod(tempStr);
		int humidity = std::stoi(humidityStr);
		
		// Only populate the record once both conversions succeed.
		record.date = dateStr;
		record.temperature = temperature;
		record.humidity = humidity;
	}
	catch (...) {
		// Conversion failed
		return false;
	}
	return true;
}

int main() {
	// Open the .csv file.
	std::ifstream file("weather_records.csv");

	//Verify if file was opened sucessfully.
	if (!file.is_open()) {
		std::cout << "Error: Could not open weather_records.csv." << std::endl;
		return 1;
	}
	// Vector to store all weather records.
	
	std::vector<WeatherRecord> records;

	std::string line;
	//Read the first line to skip the header row.
	std::getline(file, line);
	// Read the lines one by one untill the end of file.
	while (std::getline(file, line)) {
		if (line.empty()) {
			continue;
		}

		// Try to parse line and store it in the vector.
		WeatherRecord record;
		if (parseLine(line, record)) {
			records.push_back(record);
		}
	}
	if (records.empty()) {
		std::cout << "No valid records found." << std::endl;
		return 1;
	}

	// Close file to free memory.
	file.close();
	
	//Initialize variables for calculations.
	double tempSum = 0.0;
	double maxTemp = records[0].temperature;
	std::string maxTempDate = records[0].date;
	int highHumidityDays = 0;
	// For loop checks for Max temperature and days above humidity of 80%
	for (const WeatherRecord& record : records) {
		tempSum += record.temperature;

		if (record.temperature > maxTemp) {
			maxTemp = record.temperature;
			maxTempDate = record.date;
		}

		if (record.humidity > 80) {
			highHumidityDays++;
		}
	}
	// Calculate average temperature.
	double avgTemp = tempSum / records.size();
	
	// Check if file is open and write results to weather_report.txt.
	std::ofstream report("weather_report.txt");
	if (!report.is_open()) {
		std::cout << "Error: Could not create report file." << std::endl;
		return 1;
	}

	report << std::fixed << std::setprecision(2);
	report << "Average temperature: " << avgTemp << " Celsius." << std::endl;
	report << "Date with the highest temperature: " << maxTempDate << "." << std::endl;
	report << "Number of days with humidity above 80%: " << highHumidityDays << std::endl;

	report.close();

	std::cout << "Operation successful." << std::endl;

	return 0;
}