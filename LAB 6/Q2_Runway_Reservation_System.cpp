#include <bits/stdc++.h>
using namespace std;

class Runway {
    set<double> reservations;
    double k;

public:
    explicit Runway(double gap) : k(gap) {}

    void reserveTime(double t) {
        auto it = reservations.lower_bound(t);

        // Check the next reservation.
        if (it != reservations.end() && *it - t < k) {
            cout << "Reservation rejected: too close to " << *it << ".\n";
            return;
        }

        // Check the previous reservation.
        if (it != reservations.begin()) {
            auto prevIt = prev(it);
            if (t - *prevIt < k) {
                cout << "Reservation rejected: too close to " << *prevIt << ".\n";
                return;
            }
        }

        reservations.insert(t);
        cout << "Landing time " << t << " reserved.\n";
    }

    void cancelTime(double t) {
        auto it = reservations.find(t);
        if (it == reservations.end()) {
            cout << "No reservation found at that exact time.\n";
            return;
        }
        reservations.erase(it);
        cout << "Reservation at " << t << " removed.\n";
    }

    void display() const {
        if (reservations.empty()) {
            cout << "No runway reservations.\n";
            return;
        }
        cout << "Reserved landing times: ";
        for (double t : reservations) cout << t << ' ';
        cout << '\n';
    }
};

int main() {
    double k;
    cout << "Enter minimum separation k in minutes (e.g. 3): ";
    if (!(cin >> k) || k <= 0) {
        cout << "Invalid separation.\n";
        return 0;
    }

    Runway r(k);
    int ch;
    double t;
    do {
        cout << "\n1.Reserve landing time  2.Remove landed reservation  3.Display  0.Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> ch)) break;

        switch (ch) {
            case 1:
                cout << "Enter landing time: ";
                if (!(cin >> t)) return 0;
                r.reserveTime(t);
                break;
            case 2:
                cout << "Enter landing time to remove: ";
                if (!(cin >> t)) return 0;
                r.cancelTime(t);
                break;
            case 3: r.display(); break;
            case 0: cout << "Exiting.\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);

    return 0;
}
