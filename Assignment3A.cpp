#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

struct Road {
    string name;
    int sensor;
    double greenTime;
};

vector<Road> roads = {
    {"North", 0, 0},
    {"South", 1, 0},
    {"East", 1, 0},
    {"West", 2, 0}
};

// Prior probabilities: Low, Medium, High traffic
double prior[3] = {0.3, 0.4, 0.3};

// Conditional Probability Table
// Rows: Actual traffic condition
// Columns: Sensor observation
double cpt[3][3] = {
    {0.8, 0.15, 0.05},
    {0.1, 0.80, 0.10},
    {0.05, 0.15, 0.8}
};

int duration[3] = {20, 40, 60};

// Bayesian inference
void adjustSignals() {
    for (auto &r : roads) {
        double posterior[3], total = 0;

        for (int i = 0; i < 3; i++) {
            posterior[i] = prior[i] * cpt[i][r.sensor];
            total += posterior[i];
        }

        r.greenTime = 0;

        for (int i = 0; i < 3; i++) {
            posterior[i] /= total;
            r.greenTime += posterior[i] * duration[i];
        }
    }

    cout << "Signal timings updated!\n";
}

// Update sensor observations
void updateTraffic() {
    for (auto &r : roads) {
        do {
            cout << r.name << " (0-Low, 1-Medium, 2-High): ";
            cin >> r.sensor;
        } while (r.sensor < 0 || r.sensor > 2);
    }

    adjustSignals();
}

// Display signal timings
void display() {
    Road busy = roads[0];

    cout << fixed << setprecision(2);
    cout << "\n===== SIGNAL STATUS =====\n";

    for (auto r : roads) {
        cout << r.name << ": " << r.greenTime << " seconds\n";

        if (r.greenTime > busy.greenTime)
            busy = r;
    }

    cout << "Highest Priority: " << busy.name << endl;
}

int main() {
    int ch;
    adjustSignals();

    do {
        cout << "\n1. Update Traffic Conditions";
        cout << "\n2. Adjust Signal Timings";
        cout << "\n3. Display Signal Status";
        cout << "\n4. Exit";
        cout << "\nEnter choice: ";
        cin >> ch;

        switch (ch) {
            case 1: updateTraffic(); break;
            case 2: adjustSignals(); break;
            case 3: display(); break;
            case 4: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (ch != 4);

    return 0;
}