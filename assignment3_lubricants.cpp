// BT-101 Assignment 3: Lubricant Property Calculator
#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>
using namespace std;

double positive(const string& prompt) {
    double x;
    while (true) {
        cout << prompt;
        if (cin >> x && x > 0) return x;
        cout << "Enter a positive number.\n";
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
struct Lubricant { double vi; bool valid; };

Lubricant details(const string& label) {
    cout << "\n--- " << label << " ---\n";
    double v40 = positive("Kinematic viscosity at 40 C (cSt): ");
    double v100 = positive("Kinematic viscosity at 100 C (cSt): ");
    double flash, fire, cloud, pour;
    cout << "Flash point (C): "; cin >> flash;
    cout << "Fire point (C): "; cin >> fire;
    cout << "Cloud point (C): "; cin >> cloud;
    cout << "Pour point (C): "; cin >> pour;

    cout << fixed << setprecision(3);
    cout << "Viscosity ratio (v40/v100): " << v40 / v100 << "\n";
    if (fire > flash) cout << "Fire point check: PASS (fire point is higher).\n";
    else if (fire == flash) cout << "Fire point check: CAUTION (both are equal).\n";
    else cout << "Fire point check: WARNING (fire point is below flash point).\n";
    cout << "Cloud point: " << cloud << " C\nPour point: " << pour << " C\n";

    cout << "\nFor ASTM D2270 VI, enter L and H from the reference table for this v100.\n";
    double L = positive("Tabulated L value: ");
    double H = positive("Tabulated H value: ");
    // U is measured viscosity at 40 C; Y is measured viscosity at 100 C.
    if (!(L > H && H >= v40)) {
        cout << "L/H values are inconsistent with the required reference relationship; VI not calculated.\n";
        return {0, false};
    }
    double vi;
    if (v40 <= H) {
        double N = (log10(H) - log10(v40)) / log10(v100);
        vi = (pow(10.0, N) - 1.0) / 0.00715 + 100.0;
        cout << "Viscosity Index (high-VI ASTM D2270 equation): " << vi << "\n";
    } else {
        vi = ((L - v40) / (L - H)) * 100.0;
        cout << "Viscosity Index: " << vi << "\n";
    }
    return {vi, true};
}
int main() {
    cout << "ASSIGNMENT 3: LUBRICANT PROPERTY CALCULATOR\n";
    Lubricant a = details("LUBRICANT 1");
    Lubricant b = details("LUBRICANT 2");
    cout << "\n--- COMPARISON ---\n";
    if (!a.valid || !b.valid) cout << "Comparison unavailable: valid VI values are required for both lubricants.\n";
    else if (a.vi > b.vi) cout << "Lubricant 1 has the higher viscosity index.\n";
    else if (b.vi > a.vi) cout << "Lubricant 2 has the higher viscosity index.\n";
    else cout << "Both lubricants have the same viscosity index.\n";
    cout << "A higher VI generally indicates a smaller viscosity change with temperature.\n";
    return 0;
}
