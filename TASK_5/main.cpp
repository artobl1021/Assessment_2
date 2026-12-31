#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

// Base class that all delivery types share
class Delivery {
private:
	int trackingId;
	double weight;
	double distance;

protected:
	// Lets child classes read weight and distance without changing them
	double getWeight() const {
		return weight;
	}
	double getDistance() const {
		return distance;
	}

public:
	// Sets up the shared details for any delivery
	Delivery(int id, double w, double d)
		: trackingId(id), weight(w), distance(d) {
	}

	// Makes sure child objects get cleaned up properly
	virtual ~Delivery() = default;

	// Returns the tracking ID
	int GetTrackingId() const {
		return trackingId;
	}

	// Functions every child class must implement
	virtual std::string getType() const = 0;
	virtual double calculateCost() const = 0;
};

// Standard delivery (no extra fees)
class StandardDelivery : public Delivery {
public:
	// Passes the details up to Delivery to store
	StandardDelivery(int id, double w, double d)
		: Delivery(id, w, d) {
	}

	// Sets the delivery label
	std::string getType() const override {
		return "Standard";
	}

	// Works out the cost based on weight and distance
	double calculateCost() const override {
		return getWeight() * 2.0 + getDistance() * 1.2;
	}
};

// Express delivery (adds a fixed priority fee)
class ExpressDelivery : public Delivery {
private:
	// Extra charge for express shipping
	const double PRIO_DELIVERY = 10.20;

public:
	// Passes the details up to Delivery to store
	ExpressDelivery(int id, double w, double d)
		: Delivery(id, w, d) {
	}

	// Sets the delivery label
	std::string getType() const override {
		return "Express";
	}

	// Works out the cost and adds the priority fee on top
	double calculateCost() const override {
		return getWeight() * 2.0 + getDistance() * 1.2 + PRIO_DELIVERY;
	}
};

int main() {
	// Create a few standard and express deliveries
	StandardDelivery d1(1, 20, 135);
	ExpressDelivery d2(2, 35, 120);
	ExpressDelivery d3(3, 17, 57);
	StandardDelivery d4(4, 14, 35);
	StandardDelivery d5(5, 13, 44);
	ExpressDelivery d6(6, 7, 250);

	// Keep pointers to all of them in one list
	std::vector<Delivery*> deliveries = { &d1, &d2, &d3, &d4, &d5, &d6 };

	// Always show prices with 2 decimal places
	std::cout << std::fixed << std::setprecision(2);
	double totalDeliveryCost = 0.0;

	// Go through each delivery, print its details, and add to the total
	for (const Delivery* d : deliveries) {
		double cost = d->calculateCost();
		std::cout << "ID: " << d->GetTrackingId()
			<< " | Type: " << d->getType()
			<< " | Cost: " << cost << std::endl;

		totalDeliveryCost += cost;
	}

	// Print the combined cost at the end
	std::cout << "---------------------------------------" << std::endl;
	std::cout << "Total Delivery Cost: " << totalDeliveryCost << std::endl;

	return 0;
}