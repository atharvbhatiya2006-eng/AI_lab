#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Slot {
    string id, type;
    bool charging, reserved, occupied = false;
};

struct Vehicle {
    string id, type;
    bool electric, authorized;
};

vector<Slot> slots;
vector<Vehicle> vehicles;
vector<int> ans;

// Check constraints
bool valid(int v, int p) {
    return !slots[p].occupied &&
           vehicles[v].type == slots[p].type &&
           (!vehicles[v].electric || slots[p].charging) &&
           (!slots[p].reserved || vehicles[v].authorized);
}

// Backtracking
bool solve(int v) {
    if (v == vehicles.size())
        return true;

    for (int p = 0; p < slots.size(); p++) {
        if (valid(v, p)) {
            ans[v] = p;
            slots[p].occupied = true;

            if (solve(v + 1))
                return true;

            slots[p].occupied = false;
            ans[v] = -1;
        }
    }
    return false;
}

int main() {
    int ch;

    do {
        cout << "\n1. Add Parking Slot";
        cout << "\n2. Add Vehicle";
        cout << "\n3. Allocate Parking";
        cout << "\n4. Display Status";
        cout << "\n5. Exit";
        cout << "\nEnter choice: ";
        cin >> ch;

        switch (ch) {
        case 1: {
            Slot s;
            cout << "Enter ID, Type(Car/Bike), Charging(1/0), Reserved(1/0): ";
            cin >> s.id >> s.type >> s.charging >> s.reserved;
            slots.push_back(s);
            break;
        }

        case 2: {
            Vehicle v;
            cout << "Enter ID, Type(Car/Bike), Electric(1/0), Authorized(1/0): ";
            cin >> v.id >> v.type >> v.electric >> v.authorized;
            vehicles.push_back(v);
            break;
        }

        case 3:
            if (slots.empty() || vehicles.empty()) {
                cout << "Add slots and vehicles first!\n";
                break;
            }

            for (auto &s : slots)
                s.occupied = false;

            ans.assign(vehicles.size(), -1);

            if (solve(0)) {
                cout << "Allocation successful!\n";
                for (int i = 0; i < vehicles.size(); i++)
                    cout << vehicles[i].id << " -> "
                         << slots[ans[i]].id << endl;
            } else
                cout << "No valid allocation possible!\n";
            break;

        case 4:
            for (auto s : slots)
                cout << s.id << " | " << s.type << " | "
                     << (s.occupied ? "Occupied" : "Available") << endl;
            break;

        case 5:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }
    } while (ch != 5);

    return 0;
}