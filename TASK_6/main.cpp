#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <limits>
#include <iomanip>
#include <cctype>

class Appointment {
private:
	std::string patientId;
	std::string patientName;
	std::string service;
	std::string date;

public:
	// Constructor
	Appointment(std::string id, std::string name,
		std::string s, std::string d)
		: patientId(id), patientName(name), service(s), date(d) {
	}

	// Getters
	std::string getId() const {
		return patientId;
	}
	std::string getPatientName() const {
		return patientName;
	}
	std::string getService() const {
		return service;
	}
	std::string getDate() const {
		return date;
	}

	// Print appointment details to console
	void display() const {
		std::cout << std::left
			<< "ID: " << patientId
			<< " | Patient: " << patientName
			<< " | Service: " << service
			<< " | Date: " << date << std::endl;
	}

	// Format appointment as a CSV row for saving
	std::string line() const {
		return patientId + "," + patientName + "," + service + "," + date;
	}
};

// Convert a string to lowercase for case-insensitive comparisons
std::string toLower(std::string answer) {
	for (char& c : answer) {
		c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
	}
	return answer;
}

int main() {
	// Create empty appointments vector
	std::vector<Appointment> appointmentList;

	// Open CSV file for reading
	std::ifstream appointments("appointments.csv");
	if (!appointments) {
		std::cerr << "File could not be opened." << std::endl;
		return 1;
	}

	// Skip header row
	std::string line;
	std::getline(appointments, line);

	// Read and parse each appointment line into the vector
	while (std::getline(appointments, line)) {
		if (line.empty()) continue;

		std::stringstream ss(line);
		std::string id, name, service, date;

		std::getline(ss, id, ',');
		std::getline(ss, name, ',');
		std::getline(ss, service, ',');
		std::getline(ss, date);

		if (!id.empty() && !name.empty() && !service.empty() && !date.empty()) {
			appointmentList.push_back(Appointment(id, name, service, date));
		}
	}

	appointments.close();

	// Main menu loop
	int choice = 0;

	do {
		std::cout << "\n---- Appointment Menu ----" << std::endl;
		std::cout << "1. List all appointments" << std::endl;
		std::cout << "2. Search appointment by service" << std::endl;
		std::cout << "3. Add new appointment" << std::endl;
		std::cout << "4. Cancel appointment by ID" << std::endl;
		std::cout << "5. Save current appointments" << std::endl;
		std::cout << "6. Exit" << std::endl;
		std::cout << std::endl;
		std::cout << "Enter your choice: " << std::endl;

		// Validate numeric menu input
		while (!(std::cin >> choice)) {
			std::cout << "Invalid input. Please enter a number (1-6)" << std::endl;
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		}
		// Clear leftover newline before using getline
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

		std::string answer;

		switch (choice) {
		case 1:
			// List all appointments in memory
			if (appointmentList.empty()) {
				std::cout << "No appointments found." << std::endl;
			}
			else {
				for (const Appointment& appointment : appointmentList) {
					appointment.display();
				}
			}
			break;

		case 2:
			// Search by exact service name (case-insensitive)
			std::cout << "Enter a type of service: " << std::endl;
			std::getline(std::cin, answer);
			for (const Appointment& appointment : appointmentList) {
				if (toLower(appointment.getService()) == toLower(answer)) {
					appointment.display();
				}
			}
			break;

		case 3: {
			// Add a new appointment to the vector with input validation
			std::cout << "---- Make New Appointment ----" << std::endl;
			std::cout << std::endl;
			std::string id, name, service, date;

			// Validate ID (not empty, no commas, not a duplicate)
			while (true) {
				std::cout << "Enter new appointment ID. ie. 'A103': " << std::endl;
				std::getline(std::cin, id);
				if (id.empty() || id.find(',') != std::string::npos) {
					std::cout << "ID cannot be empty or contain commas." << std::endl;
					continue;
				}

				bool exists = false;
				for (const Appointment& appointment : appointmentList) {
					if (toLower(appointment.getId()) == toLower(id)) {
						exists = true;
						break;
					}
				}

				if (exists) {
					std::cout << "This ID already exists." << std::endl;
					continue;
				}

				break;
			}

			// Validate patient name
			while (true) {
				std::cout << "Enter the patient name: " << std::endl;
				std::getline(std::cin, name);
				if (name.empty() || name.find(',') != std::string::npos) {
					std::cout << "Name cannot be empty or contain commas." << std::endl;
					continue;
				}
				break;
			}

			// Validate service type
			while (true) {
				std::cout << "Enter the service type: " << std::endl;
				std::getline(std::cin, service);
				if (service.empty() || service.find(',') != std::string::npos) {
					std::cout << "Service cannot be empty or contain commas." << std::endl;
					continue;
				}
				break;
			}

			// Validate date format (YYYY-MM-DD)
			while (true) {
				std::cout << "Enter an appointment date. (YYYY-MM-DD): " << std::endl;
				std::getline(std::cin, date);
				if (date.length() != 10 || date[4] != '-' || date[7] != '-') {
					std::cout << "Invalid date format. Please use YYYY-MM-DD." << std::endl;
					continue;
				}
				break;
			}

			appointmentList.push_back(Appointment(id, name, service, date));
			std::cout << "Appointment added successfully!" << std::endl;
			break;
		}

		case 4: {
			// Cancel an appointment by ID (case-insensitive)
			std::cout << "Enter the appointments ID to cancel ie. 'A101': " << std::endl;
			std::getline(std::cin, answer);

			bool found = false;

			// Search for matching ID and erase using iterator
			for (auto it = appointmentList.begin(); it != appointmentList.end(); ++it) {
				if (toLower(it->getId()) == toLower(answer)) {
					appointmentList.erase(it);
					std::cout << "Appointment " << answer << " canceled." << std::endl;
					found = true;
					break;
				}
			}

			// Notify user if no matching ID was found
			if (!found) {
				std::cout << "Appointment not found." << std::endl;
			}

			break;
		}

		case 5: {
			// Open new CSV file for saving updated appointments
			std::ofstream appointmentsUpdated("appointments_updated.csv");

			if (!appointmentsUpdated.is_open()) {
				std::cerr << "Could not open the file." << std::endl;
				break;
			}

			// Write CSV header row
			appointmentsUpdated << "id,name,service,date" << std::endl;

			// Write each appointment as a CSV line
			for (const Appointment& appointment : appointmentList) {
				appointmentsUpdated << appointment.getId() << ","
					<< appointment.getPatientName() << ","
					<< appointment.getService() << ","
					<< appointment.getDate() << std::endl;
			}

			appointmentsUpdated.close();

			std::cout << "Appointments updated successfully" << std::endl;
			break;
		}

		case 6:
			std::cout << "Goodbye!" << std::endl;
			break;

		default:
			std::cout << "Invalid choice. Please enter a number (1-6)." << std::endl;
			break;
		}

	} while (choice != 6);

	return 0;
}