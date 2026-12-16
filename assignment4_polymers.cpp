// BT-101 Assignment 4: Polymer Classification and Identification
#include <iostream>
#include <map>
#include <string>
#include <algorithm>
using namespace std;

struct Polymer { string name, type, monomers, properties, uses; };

string normalize(string s) {
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c){ return (char)tolower(c); });
    while (!s.empty() && s.front() == ' ') s.erase(s.begin());
    while (!s.empty() && s.back() == ' ') s.pop_back();
    return s;
}
int main() {
    map<string, Polymer> p = {
        {"pvc", {"PVC (Polyvinyl Chloride)", "Thermoplastic", "Vinyl chloride (chloroethene)", "Chemical/moisture resistant; durable; good electrical insulation; rigid or flexible.", "Pipes, cable insulation, flooring, window frames and medical tubing."}},
        {"pmma", {"PMMA (Polymethyl Methacrylate / Acrylic)", "Thermoplastic", "Methyl methacrylate", "Transparent, lightweight, weather-resistant and rigid; excellent optical clarity.", "Aircraft windows, lenses, signboards and display panels."}},
        {"teflon", {"Teflon (PTFE)", "Thermoplastic", "Tetrafluoroethylene", "Excellent chemical resistance, low friction, non-stick surface and high thermal stability.", "Non-stick coatings, seals, gaskets, bearings and wire insulation."}},
        {"nylon-6", {"Nylon-6", "Thermoplastic", "Caprolactam (or 6-aminohexanoic acid)", "Strong, tough, abrasion-resistant and wear-resistant.", "Textile fibres, tyre cords, gears and bearings."}},
        {"nylon-6,6", {"Nylon-6,6", "Thermoplastic", "Hexamethylenediamine and adipic acid", "High strength, toughness, abrasion resistance and relatively high melting point.", "Textiles, ropes, automotive parts, gears and electrical components."}},
        {"polyester", {"Polyester (common PET)", "Thermoplastic (common PET)", "Ethylene glycol and terephthalic acid", "Strong, crease-resistant, dimensionally stable and moisture-resistant.", "Clothing fibres, bottles, packaging films and electrical insulation."}},
        {"phenol-formaldehyde resin", {"Phenol-Formaldehyde Resin (Bakelite)", "Thermosetting", "Phenol and formaldehyde", "Hard, rigid, heat-resistant and a good electrical insulator.", "Electrical switches, plugs, handles and laminates."}},
        {"urea-formaldehyde resin", {"Urea-Formaldehyde Resin", "Thermosetting", "Urea and formaldehyde", "Hard, rigid, good surface finish and electrical insulation.", "Plywood/particle-board adhesives and electrical fittings."}},
        {"buna-n", {"Buna-N (Nitrile Rubber / NBR)", "Elastomer (synthetic copolymer)", "1,3-butadiene and acrylonitrile", "Good oil, fuel and abrasion resistance; flexible.", "Oil seals, fuel hoses, gaskets, gloves and O-rings."}},
        {"buna-s", {"Buna-S (Styrene-Butadiene Rubber / SBR)", "Elastomer (synthetic copolymer)", "1,3-butadiene and styrene", "Good abrasion resistance, toughness and ageing resistance.", "Automobile tyres, footwear soles, conveyor belts and hoses."}}
    };
    map<string, Polymer> biodegradable = {
        {"pla", {"PLA (Polylactic Acid)", "Biodegradable thermoplastic", "Lactic acid (commonly via lactide)", "Bio-based; compostable under suitable industrial conditions.", "Compostable packaging, foodware, 3D-printing filament."}},
        {"phb", {"PHB (Polyhydroxybutyrate)", "Biodegradable polyester", "3-hydroxybutyrate units produced biologically", "Biodegradable and biocompatible; produced by microorganisms.", "Packaging, agricultural films and biomedical uses."}},
        {"pcl", {"PCL (Polycaprolactone)", "Biodegradable thermoplastic polyester", "Caprolactone", "Flexible biodegradable aliphatic polyester with low melting point.", "Biomedical materials and controlled-release systems."}},
        {"starch", {"Starch-based polymer", "Biodegradable polymer", "Starch (glucose-based polysaccharide)", "Renewable and biodegradable; moisture-sensitive unless modified.", "Compostable bags and packaging."}}
    };

    int choice;
    do {
        cout << "\nASSIGNMENT 4: POLYMER IDENTIFICATION\n1. Identify a polymer\n2. List included polymers\n3. Biodegradable polymers\n0. Exit\nChoice: ";
        if (!(cin >> choice)) { cin.clear(); cin.ignore(10000, '\n'); cout << "Invalid choice.\n"; continue; }
        if (choice == 1) {
            string key; cout << "Enter polymer (PVC, PMMA, Teflon, Nylon-6, Buna-N etc.): ";
            cin.ignore(); getline(cin, key); key = normalize(key);
            if (key == "ptfe") key = "teflon";
            if (key == "bakelite") key = "phenol-formaldehyde resin";
            if (key == "nylon 6") key = "nylon-6";
            if (key == "nylon 6,6") key = "nylon-6,6";
            if (key == "sbr") key = "buna-s";
            if (key == "nitrile rubber") key = "buna-n";
            if (key == "pet") key = "polyester";
            if (p.count(key)) {
                auto x = p[key];
                cout << "\nName: " << x.name << "\nClassification: " << x.type
                     << "\nMonomer(s): " << x.monomers << "\nProperties: " << x.properties
                     << "\nApplications: " << x.uses << "\n";
            } else cout << "Not found. Check spelling or select option 2.\n";
        } else if (choice == 2) {
            for (const auto& item : p) cout << "- " << item.second.name << "\n";
        } else if (choice == 3) {
            cout << "\nSeparate biodegradable polymer examples:\n";
            for (const auto& item : biodegradable) {
                const auto& x = item.second;
                cout << "\n" << x.name << "\nMonomer/source: " << x.monomers
                     << "\nProperties: " << x.properties << "\nApplications: " << x.uses << "\n";
            }
            cout << "Biodegradation depends on material grade and environmental conditions.\n";
        } else if (choice != 0) cout << "Invalid choice.\n";
    } while (choice != 0);
    return 0;
}
