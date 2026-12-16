// BT-101 Assignment 1: Water Analysis and Hardness Calculation
#include <iostream>
#include <iomanip>
#include <limits>
using namespace std;

double readValue(const string& prompt, bool allowZero = false) {
    double x;
    while (true) {
        cout << prompt;
        if (cin >> x && (allowZero ? x >= 0 : x > 0)) return x;
        cout << "Invalid input. Please enter a " << (allowZero ? "non-negative" : "positive") << " number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
string category(double h) {
    if (h <= 60) return "Soft";
    if (h <= 120) return "Moderately hard";
    if (h <= 180) return "Hard";
    return "Very hard";
}
int main() {
    cout << "ASSIGNMENT 1: WATER QUALITY ANALYSIS\n";
    double sample = readValue("Water sample volume (mL): ");
    double edta = readValue("EDTA volume consumed (mL): ");
    double molarity = readValue("EDTA molarity (mol/L): ");
    double hardness = edta * molarity * 100000.0 / sample;

    cout << fixed << setprecision(2);
    cout << "\nTotal hardness: " << hardness << " mg/L (ppm) as CaCO3\n";
    cout << "Water category: " << category(hardness) << "\n";

    cout << "\nTEMPORARY/PERMANENT HARDNESS CONTRIBUTION\n";
    double temporary = readValue("Temporary hardness (mg/L as CaCO3): ", true);
    double permanent = readValue("Permanent hardness (mg/L as CaCO3): ", true);
    double total = temporary + permanent;
    if (total == 0) {
        cout << "Both values are zero; percentages cannot be calculated.\n";
    } else {
        cout << "Temporary hardness: " << temporary / total * 100 << "%\n";
        cout << "Permanent hardness: " << permanent / total * 100 << "%\n";
        cout << "Combined hardness: " << total << " mg/L as CaCO3\n";
    }
    return 0;
}
