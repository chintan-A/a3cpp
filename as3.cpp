#include <iostream>
#include <string>
using namespace std;

class Vehicle {
private:
    int vehicleID;
    string manufacturer;
    string model;
    int year;

    static int totalVehicles;

public:
    Vehicle(int id = 0, string manu = "", string mod = "", int yr = 0)
        : vehicleID(id), manufacturer(manu), model(mod), year(yr) {
        totalVehicles++;
    }

    virtual ~Vehicle() { totalVehicles--; }

    void setVehicleID(int id) { vehicleID = id; }
    int getVehicleID() const { return vehicleID; }

    void setManufacturer(string manu) { manufacturer = manu; }
    string getManufacturer() const { return manufacturer; }

    void setModel(string mod) { model = mod; }
    string getModel() const { return model; }

    void setYear(int yr) { year = yr; }
    int getYear() const { return year; }

    static int getTotalVehicles() { return totalVehicles; }

    virtual void display() const {
        cout << "ID: " << vehicleID
             << ", Manufacturer: " << manufacturer
             << ", Model: " << model
             << ", Year: " << year;
    }
};
int Vehicle::totalVehicles = 0;

class Car : public Vehicle {
private:
    string fuelType;

public:
    Car(int id = 0, string manu = "", string mod = "", int yr = 0, string fuel = "")
        : Vehicle(id, manu, mod, yr), fuelType(fuel) {}

    void setFuelType(string fuel) { fuelType = fuel; }
    string getFuelType() const { return fuelType; }

    void display() const override {
        Vehicle::display();
        cout << ", Fuel: " << fuelType;
    }
};

class ElectricCar : public Car {
private:
    int batteryCapacity;

public:
    ElectricCar(int id = 0, string manu = "", string mod = "", int yr = 0, string fuel = "Electric", int battery = 0)
        : Car(id, manu, mod, yr, fuel), batteryCapacity(battery) {}

    void setBatteryCapacity(int cap) { batteryCapacity = cap; }
    int getBatteryCapacity() const { return batteryCapacity; }

    void display() const override {
        Car::display();
        cout << ", Battery: " << batteryCapacity << " kWh";
    }
};

class Aircraft {
private:
    int flightRange;

public:
    Aircraft(int range = 0) : flightRange(range) {}

    void setFlightRange(int range) { flightRange = range; }
    int getFlightRange() const { return flightRange; }

    void showAircraft() const {
        cout << ", Flight Range: " << flightRange << " km";
    }
};

class FlyingCar : public Car, public Aircraft {
public:
    FlyingCar(int id, string manu, string mod, int yr, string fuel, int range)
        : Car(id, manu, mod, yr, fuel), Aircraft(range) {}

    void display() const {
        Car::display();
        showAircraft();
    }
};

class SportsCar : public ElectricCar {
private:
    int topSpeed;

public:
    SportsCar(int id, string manu, string mod, int yr, int battery, int speed)
        : ElectricCar(id, manu, mod, yr, "Electric", battery), topSpeed(speed) {}

    void setTopSpeed(int speed) { topSpeed = speed; }
    int getTopSpeed() const { return topSpeed; }

    void display() const override {
        ElectricCar::display();
        cout << ", Top Speed: " << topSpeed << " km/h";
    }
};

class Sedan : public Car {
public:
    Sedan(int id, string manu, string mod, int yr, string fuel)
        : Car(id, manu, mod, yr, fuel) {}

    void display() const override {
        cout << "[Sedan] ";
        Car::display();
    }
};

class SUV : public Car {
public:
    SUV(int id, string manu, string mod, int yr, string fuel)
        : Car(id, manu, mod, yr, fuel) {}

    void display() const override {
        cout << "[SUV] ";
        Car::display();
    }
};

class VehicleRegistry {
private:
    Vehicle* vehicles[100];
    int count;

public:
    VehicleRegistry() : count(0) {}

    void addVehicle(Vehicle* v) {
        if (count < 100) {
            vehicles[count++] = v;
        } else {
            cout << "Registry is full!\n";
        }
    }

    void displayAll() const {
        if (count == 0) {
            cout << "No vehicles registered.\n";
            return;
        }
        for (int i = 0; i < count; i++) {
            vehicles[i]->display();
            cout << endl;
        }
    }

    void searchById(int id) const {
        for (int i = 0; i < count; i++) {
            if (vehicles[i]->getVehicleID() == id) {
                vehicles[i]->display();
                cout << endl;
                return;
            }
        }
        cout << "Vehicle with ID " << id << " not found.\n";
    }
};

int main() {
    VehicleRegistry registry;
    int choice = 0;

    while (choice != 9) {
        cout << "\n--- Vehicle Registry Menu ---\n";
        cout << "1. Add Car\n";
        cout << "2. Add Electric Car\n";
        cout << "3. Add Flying Car\n";
        cout << "4. Add Sports Car\n";
        cout << "5. Add Sedan\n";
        cout << "6. Add SUV\n";
        cout << "7. View All Vehicles\n";
        cout << "8. Search by ID\n";
        cout << "9. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        int id, year, battery, speed, range;
        string manu, model, fuel;

        if (choice == 1) {
            cout << "Enter ID, Manufacturer, Model, Year, Fuel: ";
            cin >> id >> manu >> model >> year >> fuel;
            registry.addVehicle(new Car(id, manu, model, year, fuel));
        }
        else if (choice == 2) {
            cout << "Enter ID, Manufacturer, Model, Year, Battery: ";
            cin >> id >> manu >> model >> year >> battery;
            registry.addVehicle(new ElectricCar(id, manu, model, year, "Electric", battery));
        }
        else if (choice == 3) {
            cout << "Enter ID, Manufacturer, Model, Year, Fuel, Range: ";
            cin >> id >> manu >> model >> year >> fuel >> range;
            registry.addVehicle(new FlyingCar(id, manu, model, year, fuel, range));
        }
        else if (choice == 4) {
            cout << "Enter ID, Manufacturer, Model, Year, Battery, Top Speed: ";
            cin >> id >> manu >> model >> year >> battery >> speed;
            registry.addVehicle(new SportsCar(id, manu, model, year, battery, speed));
        }
        else if (choice == 5) {
            cout << "Enter ID, Manufacturer, Model, Year, Fuel: ";
            cin >> id >> manu >> model >> year >> fuel;
            registry.addVehicle(new Sedan(id, manu, model, year, fuel));
        }
        else if (choice == 6) {
            cout << "Enter ID, Manufacturer, Model, Year, Fuel: ";
            cin >> id >> manu >> model >> year >> fuel;
            registry.addVehicle(new SUV(id, manu, model, year, fuel));
        }
        else if (choice == 7) {
            registry.displayAll();
        }
        else if (choice == 8) {
            cout << "Enter Vehicle ID: ";
            cin >> id;
            registry.searchById(id);
        }
        else if (choice == 9) {
            cout << "Exiting...\n";
        }
        else {
            cout << "Invalid choice! Try again.\n";
        }
    }

    return 0;
}
