#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <iomanip>

using namespace std;

// Simulation area dimensions
const int WIDTH = 100;
const int HEIGHT = 50;

int vehicleCount = 0;

// Vehicle structure
struct Vehicle
{
    char type;               // 'T' for truck, 'C' for car
    double x, y;             // Current position
    double targetX, targetY; // Target position
    double speed;            // Movement speed
    bool arrived;            // Has arrived at target
    int id;                  // Vehicle ID

    Vehicle(char t, double sx, double sy, double tx, double ty, double v, int i)
        : type(t), x(sx), y(sy), targetX(tx), targetY(ty), speed(v), arrived(false), id(i) {}
};

// Generate random double in range
double randomDouble(double min, double max)
{
    return min + (max - min) * ((double)rand() / RAND_MAX);
}

// Print vehicle status
string printStatus(const Vehicle &v)
{
    string s = to_string(v.type) + to_string(v.id) + ": Pos(" + to_string(v.x) + ", " + to_string(v.y) + ") -> Target(" + to_string(v.targetX) + ", " + to_string(v.targetY) + ") ";
    if (v.arrived)
    {
        s += "[ARRIVED]";
    }
    else
    {
        double dx = v.targetX - v.x;
        double dy = v.targetY - v.y;
        double distance = sqrt(dx * dx + dy * dy);
        s += "Distance: " + to_string(distance);
    }
    return s;
}

// Vehicle movement thread
void moveVehicle(Vehicle &v)
{

    while (!v.arrived)
    {
        double dx = v.targetX - v.x;
        double dy = v.targetY - v.y;
        double distance = sqrt(dx * dx + dy * dy);

        if (distance < 2.0)
        {
            v.x = v.targetX;
            v.y = v.targetY;
            v.arrived = true;
            vehicleCount--;

            break;
        }

        // Move toward target
        double moveX = (dx / distance) * v.speed;
        double moveY = (dy / distance) * v.speed;

        v.x += moveX;
        v.y += moveY;

        this_thread::sleep_for(chrono::seconds(1));
    }
}

// Create a truck
Vehicle createTruck(int id)
{
    double targetX = randomDouble(0, WIDTH / 2);
    double targetY = randomDouble(0, HEIGHT / 2);

    double startX, startY;

    int quadrant = rand() % 3;
    switch (quadrant)
    {
    case 0: // Top-right
        startX = randomDouble(WIDTH / 2, WIDTH);
        startY = randomDouble(0, HEIGHT / 2);
        break;
    case 1: // Bottom-left
        startX = randomDouble(0, WIDTH / 2);
        startY = randomDouble(HEIGHT / 2, HEIGHT);
        break;
    case 2: // Bottom-right
        startX = randomDouble(WIDTH / 2, WIDTH);
        startY = randomDouble(HEIGHT / 2, HEIGHT);
        break;
    }

    double speed = randomDouble(1.0, 3.0);

    return Vehicle('T', startX, startY, targetX, targetY, speed, id);
}

// Create a car
Vehicle createCar(int id)
{
    double targetX = randomDouble(WIDTH / 2, WIDTH);
    double targetY = randomDouble(HEIGHT / 2, HEIGHT);

    double startX, startY;

    int quadrant = rand() % 3;
    switch (quadrant)
    {
    case 0: // Top-left
        startX = randomDouble(0, WIDTH / 2);
        startY = randomDouble(0, HEIGHT / 2);
        break;
    case 1: // Top-right
        startX = randomDouble(WIDTH / 2, WIDTH);
        startY = randomDouble(0, HEIGHT / 2);
        break;
    case 2: // Bottom-left
        startX = randomDouble(0, WIDTH / 2);
        startY = randomDouble(HEIGHT / 2, HEIGHT);
        break;
    }

    double speed = randomDouble(1.0, 3.0);

    return Vehicle('C', startX, startY, targetX, targetY, speed, id);
}

int main()
{
    srand(time(0));

    int numTrucks, numCars;

    cout << "=== Vehicle Simulation ===" << endl;
    cout << "Simulation area: " << WIDTH << " x " << HEIGHT << endl;
    cout << "Trucks (T) move to (0,0 to " << WIDTH / 2 << "," << HEIGHT / 2 << ")" << endl;
    cout << "Cars (C) move to(" << WIDTH / 2 << "," << HEIGHT / 2 << " to " << WIDTH << "," << HEIGHT << ")" << endl;
    cout << "==========================\n"
         << endl;

    cout << "Enter number of trucks: ";
    cin >> numTrucks;
    cout << "Enter number of cars: ";
    cin >> numCars;
    cout << endl;

    // Create vehicles
    vector<Vehicle> vehicles;

    for (int i = 0; i < numTrucks; i++)
    {
        vehicles.push_back(createTruck(i + 1));
    }

    for (int i = 0; i < numCars; i++)
    {
        vehicles.push_back(createCar(i + 1));
    }

    cout << "=== INITIAL POSITIONS ===" << endl;
    for (auto &v : vehicles)
    {
        cout << v.type << v.id << ": Start(" << fixed << setprecision(1)
             << v.x << ", " << v.y << ") -> Target("
             << v.targetX << ", " << v.targetY << ")" << endl;
    }
    cout << "\n=== MOVEMENT STARTED ===\n"
         << endl;

    vector<thread> threads;
    for (auto &v : vehicles)
    {
        vehicleCount++;
        threads.push_back(thread(moveVehicle, ref(v)));
    }

    while (vehicleCount > 0)
    {
        this_thread::sleep_for(chrono::milliseconds(100));
        system("clear");
        for (auto &v : vehicles)
        {
            cout << printStatus(v) << endl;
        }
    }

    cout << "\n=== ALL VEHICLES ARRIVED ===" << endl;

    return 0;
}