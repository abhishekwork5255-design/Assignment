# BT-101 Engineering Chemistry — C++ Assignments 1–5

This package contains C++ versions of all five assignments from the supplied BT-101 PDF.

## Can this run on your MacBook?
Yes. macOS includes Apple's Clang compiler when Xcode Command Line Tools are installed. Python is not needed for these C++ programs.

Check the compiler:
```bash
clang++ --version
```

If the compiler is missing, install Apple's command-line developer tools:
```bash
xcode-select --install
```
Follow the macOS installation prompt.

## Extract and open
After downloading the ZIP, extract it, then in Terminal:
```bash
cd ~/Downloads/BT101_CPP_Assignments
```
(Adjust the path if you extracted it elsewhere.)

## Run all assignments through the menu
```bash
clang++ -std=c++17 main.cpp -o bt101_assignments
./bt101_assignments
```
The launcher compiles the selected assignment and runs it.

## Compile and run one assignment separately
Example for Assignment 1:
```bash
clang++ -std=c++17 assignment1_water_hardness.cpp -o assignment1
./assignment1
```
Repeat with the relevant source filename and executable name for assignments 2–5.

## Files
- `assignment1_water_hardness.cpp`
- `assignment2_water_softening.cpp`
- `assignment3_lubricants.cpp`
- `assignment4_polymers.cpp`
- `assignment5_periodic_properties.cpp`
- `main.cpp` — combined menu launcher
- `README.md`

## Scientific assumptions and notes
1. Assignment 1 follows the formula printed in the PDF: hardness = V × M × 100000 / S. Hardness category bands are soft (0–60), moderately hard (61–120), hard (121–180), and very hard (>180) mg/L as CaCO3.
2. Assignment 2 inputs are concentrations in mg/L as CaCO3. The theoretical calculation assumes pure chemicals and simplified stoichiometry; real treatment doses depend on reagent purity and operating conditions.
3. Assignment 3 requires ASTM D2270 reference values L and H for the measured viscosity at 100 °C. Obtain these from the applicable table/reference; do not enter arbitrary values. The program applies the low-VI equation or high-VI equation as applicable.
4. Assignment 4 includes all ten polymers listed in the assignment. Buna-N and Buna-S are identified as elastomers/copolymers. Biodegradable examples are provided separately (PLA, PHB, PCL and starch-based polymers).
5. Assignment 5 uses Aufbau filling with selected common ground-state exceptions. For complex heavy transition/inner-transition elements, verify the detailed configuration and valence-electron convention against your prescribed Chemistry reference.

## Submission
Add your name, roll number, branch and semester if required. Compile and run each program, test inputs, then upload the `.cpp` files and GitHub repository URL as instructed in the PDF. The PDF states no hardcopy submission.
