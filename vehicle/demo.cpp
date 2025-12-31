#include <iostream>
using namespace std;


class Vehicle {
private:                
    int vehicleID;
    int year;

protected:
    string company;
    string model;

public:
    static int totalVehicles;

    Vehicle() {
        vehicleID = 0;
        year = 0;
        totalVehicles++;
    }

    Vehicle(int id, string c, string m, int y) {
        vehicleID = id;
        company = c;
        model = m;
        year = y;
        totalVehicles++;
    }

    virtual ~Vehicle() {   
        totalVehicles--;
    }

    int getID() {          
        return vehicleID;
    }

    void setID(int id) {   
        vehicleID = id;
    }

    virtual void display() {
        cout << "ID: " << vehicleID << endl;
        cout << "Company: " << company << endl;
        cout << "Model: " << model << endl;
        cout << "Year: " << year << endl;
    }
};

int Vehicle::totalVehicles = 0;


class Car : public Vehicle {
protected:
    string fuelType;

public:
    Car(int id, string c, string m, int y, string f)
        : Vehicle(id, c, m, y) {
        fuelType = f;
    }

    void display() {
        Vehicle::display();
        cout << "Fuel Type: " << fuelType << endl;
    }
};


class ElectricCar : public Car {
protected:
    int battery;

public:
    ElectricCar(int id, string c, string m, int y,
                string f, int b)
        : Car(id, c, m, y, f) {
        battery = b;
    }

    void display() {
        Car::display();
        cout << "Battery: " << battery << " kWh" << endl;
    }
};


class SportsCar : public ElectricCar {
    int topSpeed;

public:
    SportsCar(int id, string c, string m, int y,
              string f, int b, int s)
        : ElectricCar(id, c, m, y, f, b) {
        topSpeed = s;
    }

    void display() {
        ElectricCar::display();
        cout << "Top Speed: " << topSpeed << " km/h" << endl;
    }
};


class Sedan : public Car {
public:
    Sedan(int id, string c, string m, int y, string f)
        : Car(id, c, m, y, f) {}

    void display() {
        cout << "--- Sedan ---" << endl;
        Car::display();
    }
};

class SUV : public Car {
public:
    SUV(int id, string c, string m, int y, string f)
        : Car(id, c, m, y, f) {}

    void display() {
        cout << "--- SUV ---" << endl;
        Car::display();
    }
};


class Aircraft {
protected:
    int flightRange;

public:
    Aircraft(int r) {
        flightRange = r;
    }
};

class FlyingCar : public Car, public Aircraft {
public:
    FlyingCar(int id, string c, string m, int y,
              string f, int r)
        : Car(id, c, m, y, f),
          Aircraft(r) {}

    void display() {
        cout << "--- Flying Car ---" << endl;
        Vehicle::display();
        cout << "Fuel Type: " << fuelType << endl;
        cout << "Flight Range: " << flightRange << " km" << endl;
    }
};


class VehicleRegistry {
    Vehicle* vehicles[20];
    int count;

public:
    VehicleRegistry() {
        count = 0;
    }

    void addVehicle(Vehicle* v) {
        vehicles[count++] = v;
    }

    void showAll() {
        for (int i = 0; i < count; i++) {
            vehicles[i]->display();
            cout << "-----------------" << endl;
        }
    }

    void searchByID(int id) {
        for (int i = 0; i < count; i++) {
            if (vehicles[i]->getID() == id) {
                vehicles[i]->display();
                return;
            }
        }
        cout << "Vehicle not found!" << endl;
    }
};


int main() {
    VehicleRegistry vr;
    int choice;

    do {
        cout << "\n--- Vehicle Menu ---";
        cout << "\n1. Add Sedan";
        cout << "\n2. Add SUV";
        cout << "\n3. Add Sports Car";
        cout << "\n4. Add Flying Car";
        cout << "\n5. View All Vehicles";
        cout << "\n6. Search by ID";
        cout << "\n7. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 1)
            vr.addVehicle(new Sedan(1,"Honda","City",2022,"Petrol"));

        else if (choice == 2)
            vr.addVehicle(new SUV(2,"Hyundai","Creta",2023,"Diesel"));

        else if (choice == 3)
            vr.addVehicle(new SportsCar(3,"Tesla","Roadster",
                                        2024,"Electric",100,400));

        else if (choice == 4)
            vr.addVehicle(new FlyingCar(4,"Toyota","SkyCar",
                                        2025,"Hybrid",800));

        else if (choice == 5)
            vr.showAll();

        else if (choice == 6) {
            int id;
            cout << "Enter ID: ";
            cin >> id;
            vr.searchByID(id);
        }

    } while (choice != 7);

    cout << "\nTotal Vehicles: " << Vehicle::totalVehicles;
}