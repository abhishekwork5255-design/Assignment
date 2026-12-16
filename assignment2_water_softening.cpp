// BT-101 Assignment 2: Lime-Soda Softening and Method Comparison
#include <iostream>
#include <iomanip>
#include <limits>
using namespace std;

double readNumber(const string& prompt, bool positive = false) {
    double x;
    while (true) {
        cout << prompt;
        if (cin >> x && (positive ? x > 0 : x >= 0)) return x;
        cout << "Invalid input. Enter a " << (positive ? "positive" : "non-negative") << " number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
void calculate() {
    cout << "\nEnter hardness values in mg/L as CaCO3.\n";
    double volume = readNumber("Water volume to treat (litres): ", true);
    double caTemp = readNumber("Calcium temporary hardness: ");
    double mgTemp = readNumber("Magnesium temporary hardness: ");
    double caPerm = readNumber("Calcium permanent hardness: ");
    double mgPerm = readNumber("Magnesium permanent hardness: ");

    double limeAsCaCO3 = caTemp + 2 * mgTemp + mgPerm;
    double sodaAsCaCO3 = caPerm + mgPerm;
    double limeKg = limeAsCaCO3 * volume * (74.09 / 100.09) / 1'000'000.0;
    double sodaKg = sodaAsCaCO3 * volume * (105.99 / 100.09) / 1'000'000.0;

    cout << fixed << setprecision(6);
    cout << "\nTHEORETICAL CHEMICAL REQUIREMENT\n";
    cout << "Lime as Ca(OH)2 : " << limeKg << " kg\n";
    cout << "Soda as Na2CO3  : " << sodaKg << " kg\n";
    cout << "Total chemicals : " << limeKg + sodaKg << " kg\n";
    cout << "Note: Assumes pure reagents and theoretical stoichiometry; actual dosage may differ.\n";
}
void compareMethods() {
    int choice;
    do {
        cout << "\nWATER-SOFTENING METHODS\n"
             << "1. Lime-Soda process\n2. Zeolite process\n3. Ion-Exchange process\n0. Return\nChoice: ";
        if (!(cin >> choice)) {
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice.\n"; continue;
        }
        switch (choice) {
            case 1:
                cout << "\nLIME-SODA PROCESS\nWorking: Lime and soda react with calcium/magnesium salts to form insoluble precipitates, removed by settling and filtration.\n"
                     << "Advantages: Suitable for large-scale treatment, economical, and can reduce acidity and some impurities.\n";
                break;
            case 2:
                cout << "\nZEOLITE PROCESS\nWorking: Sodium zeolite exchanges Na+ ions for Ca2+ and Mg2+ ions. The bed is regenerated with sodium chloride solution.\n"
                     << "Advantages: Simple operation, compact plant, low residual hardness, convenient regeneration.\n";
                break;
            case 3:
                cout << "\nION-EXCHANGE PROCESS\nWorking: Cation resin exchanges ions for H+ and anion resin exchanges ions for OH-. H+ and OH- form water.\n"
                     << "Advantages: Produces highly demineralized water and removes dissolved cations and anions.\n";
                break;
            case 0: break;
            default: cout << "Choose 0, 1, 2 or 3.\n";
        }
    } while (choice != 0);
}
int main() {
    int choice;
    do {
        cout << "\nASSIGNMENT 2: BOILER WATER TREATMENT\n1. Calculate lime and soda requirement\n2. Compare softening methods\n0. Exit\nChoice: ";
        if (!(cin >> choice)) {
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice.\n"; continue;
        }
        if (choice == 1) calculate();
        else if (choice == 2) compareMethods();
        else if (choice != 0) cout << "Invalid choice.\n";
    } while (choice != 0);
    return 0;
}
