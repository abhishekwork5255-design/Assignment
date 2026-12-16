// Combined launcher for macOS/Linux (requires g++ or clang++)
#include <iostream>
#include <cstdlib>
#include <string>
using namespace std;
int main() {
    const string files[5] = {
        "assignment1_water_hardness.cpp", "assignment2_water_softening.cpp",
        "assignment3_lubricants.cpp", "assignment4_polymers.cpp",
        "assignment5_periodic_properties.cpp"
    };
    const string binaries[5] = {"assignment1","assignment2","assignment3","assignment4","assignment5"};
    int choice;
    while (true) {
        cout << "\nBT-101 ENGINEERING CHEMISTRY - C++ ASSIGNMENTS\n"
             << "1. Water Analysis and Hardness\n2. Boiler Water Treatment and Softening\n"
             << "3. Lubricants and Their Properties\n4. Polymer Classification and Identification\n"
             << "5. Periodic Properties and Electronic Configuration\n0. Exit\nSelect assignment: ";
        if (!(cin >> choice)) { cin.clear(); cin.ignore(10000,'\n'); cout << "Invalid input.\n"; continue; }
        if (choice == 0) break;
        if (choice < 1 || choice > 5) { cout << "Choose 0-5.\n"; continue; }
        string compile = "c++ -std=c++17 -Wall -Wextra \"" + files[choice-1] + "\" -o \"" + binaries[choice-1] + "\"";
        if (system(compile.c_str()) != 0) { cout << "Compilation failed. Check compiler installation.\n"; continue; }
        string run = "./" + binaries[choice-1];
        system(run.c_str());
    }
    return 0;
}
