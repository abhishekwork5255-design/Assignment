// BT-101 Assignment 5: Electronic Configuration and Periodic Properties
#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
using namespace std;

struct Element { string symbol, name; };
const vector<Element> elements = {
{"H","Hydrogen"},{"He","Helium"},{"Li","Lithium"},{"Be","Beryllium"},{"B","Boron"},
{"C","Carbon"},{"N","Nitrogen"},{"O","Oxygen"},{"F","Fluorine"},{"Ne","Neon"},
{"Na","Sodium"},{"Mg","Magnesium"},{"Al","Aluminium"},{"Si","Silicon"},{"P","Phosphorus"},
{"S","Sulfur"},{"Cl","Chlorine"},{"Ar","Argon"},{"K","Potassium"},{"Ca","Calcium"},
{"Sc","Scandium"},{"Ti","Titanium"},{"V","Vanadium"},{"Cr","Chromium"},{"Mn","Manganese"},
{"Fe","Iron"},{"Co","Cobalt"},{"Ni","Nickel"},{"Cu","Copper"},{"Zn","Zinc"},
{"Ga","Gallium"},{"Ge","Germanium"},{"As","Arsenic"},{"Se","Selenium"},{"Br","Bromine"},
{"Kr","Krypton"},{"Rb","Rubidium"},{"Sr","Strontium"},{"Y","Yttrium"},{"Zr","Zirconium"},
{"Nb","Niobium"},{"Mo","Molybdenum"},{"Tc","Technetium"},{"Ru","Ruthenium"},{"Rh","Rhodium"},
{"Pd","Palladium"},{"Ag","Silver"},{"Cd","Cadmium"},{"In","Indium"},{"Sn","Tin"},
{"Sb","Antimony"},{"Te","Tellurium"},{"I","Iodine"},{"Xe","Xenon"},{"Cs","Cesium"},
{"Ba","Barium"},{"La","Lanthanum"},{"Ce","Cerium"},{"Pr","Praseodymium"},{"Nd","Neodymium"},
{"Pm","Promethium"},{"Sm","Samarium"},{"Eu","Europium"},{"Gd","Gadolinium"},{"Tb","Terbium"},
{"Dy","Dysprosium"},{"Ho","Holmium"},{"Er","Erbium"},{"Tm","Thulium"},{"Yb","Ytterbium"},
{"Lu","Lutetium"},{"Hf","Hafnium"},{"Ta","Tantalum"},{"W","Tungsten"},{"Re","Rhenium"},
{"Os","Osmium"},{"Ir","Iridium"},{"Pt","Platinum"},{"Au","Gold"},{"Hg","Mercury"},
{"Tl","Thallium"},{"Pb","Lead"},{"Bi","Bismuth"},{"Po","Polonium"},{"At","Astatine"},
{"Rn","Radon"},{"Fr","Francium"},{"Ra","Radium"},{"Ac","Actinium"},{"Th","Thorium"},
{"Pa","Protactinium"},{"U","Uranium"},{"Np","Neptunium"},{"Pu","Plutonium"},{"Am","Americium"},
{"Cm","Curium"},{"Bk","Berkelium"},{"Cf","Californium"},{"Es","Einsteinium"},{"Fm","Fermium"},
{"Md","Mendelevium"},{"No","Nobelium"},{"Lr","Lawrencium"},{"Rf","Rutherfordium"},{"Db","Dubnium"},
{"Sg","Seaborgium"},{"Bh","Bohrium"},{"Hs","Hassium"},{"Mt","Meitnerium"},{"Ds","Darmstadtium"},
{"Rg","Roentgenium"},{"Cn","Copernicium"},{"Nh","Nihonium"},{"Fl","Flerovium"},{"Mc","Moscovium"},
{"Lv","Livermorium"},{"Ts","Tennessine"},{"Og","Oganesson"}
};
const vector<pair<string,int>> order = {
{"1s",2},{"2s",2},{"2p",6},{"3s",2},{"3p",6},{"4s",2},{"3d",10},{"4p",6},
{"5s",2},{"4d",10},{"5p",6},{"6s",2},{"4f",14},{"5d",10},{"6p",6},
{"7s",2},{"5f",14},{"6d",10},{"7p",6}
};
map<int,map<string,int>> exceptions = {
{24,{{"3d",5},{"4s",1}}},{29,{{"3d",10},{"4s",1}}},
{41,{{"4d",4},{"5s",1}}},{42,{{"4d",5},{"5s",1}}},
{44,{{"4d",7},{"5s",1}}},{45,{{"4d",8},{"5s",1}}},
{46,{{"4d",10},{"5s",0}}},{47,{{"4d",10},{"5s",1}}},
{57,{{"5d",1},{"4f",0},{"6s",2}}},{58,{{"4f",1},{"5d",1},{"6s",2}}},
{64,{{"4f",7},{"5d",1},{"6s",2}}},{78,{{"5d",9},{"6s",1}}},{79,{{"5d",10},{"6s",1}}}
};
map<string,int> config(int z) {
    map<string,int> occ; int left = z;
    for (auto item : order) {
        int fill = min(left, item.second);
        occ[item.first] = fill; left -= fill;
        if (left == 0) break;
    }
    if (exceptions.count(z)) for (auto x : exceptions[z]) occ[x.first] = x.second;
    return occ;
}
int periodOf(const map<string,int>& c) {
    int p = 0;
    for (auto x : c) if (x.second > 0) p = max(p, x.first[0] - '0');
    return p;
}
string blockOf(int z, const map<string,int>& c) {
    if ((z >= 58 && z <= 70) || (z >= 90 && z <= 102)) return "f";
    if (z == 57 || z == 71 || z == 89 || z == 103) return "d";
    if (z >= 21 && z <= 112 && ((z >= 21 && z <= 30) || (z >= 39 && z <= 48) ||
        (z >= 72 && z <= 80) || (z >= 104 && z <= 112))) return "d";
    for (auto it = c.rbegin(); it != c.rend(); ++it)
        if (it->second > 0) return string(1, it->first.back());
    return "s";
}
int valence(int z, const map<string,int>& c, const string& block) {
    if (block == "s" || block == "p") {
        int highest = periodOf(c), total = 0;
        for (auto x : c) if (x.second && x.first[0] - '0' == highest) total += x.second;
        return total;
    }
    int total = 0;
    for (auto x : c) if (x.second) {
        if (x.first.back() == 's' || (block == "d" && x.first.back() == 'd' && x.first[0] - '0' == periodOf(c)-1) ||
            (block == "f" && x.first.back() == 'f')) total += x.second;
    }
    return total;
}
void display(int z) {
    auto c = config(z); string block = blockOf(z,c);
    cout << "\nAtomic number: " << z << "\nElement: " << elements[z-1].name << " (" << elements[z-1].symbol << ")\nElectronic configuration: ";
    for (auto x : order) if (c[x.first] > 0) cout << x.first << "^" << c[x.first] << " ";
    cout << "\nPeriod: " << periodOf(c) << "\nBlock: " << block << "-block\nValence electrons (outer/participating subshell convention): " << valence(z,c,block) << "\n";
    cout << "Classification: " << (block == "f" ? "Inner-transition element" : block == "d" ? "Transition element" : "Representative element") << "\n";
}
void firstTwenty() {
    cout << "\nFIRST 20 ELEMENTS\n";
    for (int z=1; z<=20; ++z) {
        auto c=config(z); string b=blockOf(z,c);
        cout << z << " " << elements[z-1].symbol << " " << elements[z-1].name << " | ";
        for (auto x : order) if (c[x.first] > 0) cout << x.first << "^" << c[x.first] << " ";
        cout << "| Valence electrons: " << valence(z,c,b) << "\n";
    }
}
int main() {
    int choice;
    do {
        cout << "\nASSIGNMENT 5: PERIODIC PROPERTIES\n1. Enter atomic number\n2. Display first 20 elements\n0. Exit\nChoice: ";
        if (!(cin >> choice)) { cin.clear(); cin.ignore(10000,'\n'); cout << "Invalid input.\n"; continue; }
        if (choice == 1) {
            int z; cout << "Atomic number (1-118): ";
            if (!(cin >> z) || z < 1 || z > 118) { cin.clear(); cin.ignore(10000,'\n'); cout << "Enter an integer from 1 to 118.\n"; }
            else display(z);
        } else if (choice == 2) firstTwenty();
        else if (choice != 0) cout << "Invalid choice.\n";
    } while (choice != 0);
    return 0;
}
