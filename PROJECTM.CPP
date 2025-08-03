#include <iostream.h>
#include <conio.h>
#include <string.h>
#include <ctype.h>
#include "atomicmass.h"  // Ensure this file defines elements[] and numElements

class Molecule {
public:
    double getAtomicMass(const char* element) {
        for (int i = 0; i < numElements; i++) {
            if (strcmp(elements[i].symbol, element) == 0) {
                return elements[i].mass;
            }
        }
        return 0.0;
    }
};

class MolarMassCalculator {
private:
    Molecule molecule;

    double calculateMolarMass(const char* formula, int& i) {
        double totalMass = 0.0;
        double groupMass = 0.0;

        while (formula[i] != '\0') {
            if (formula[i] == '(') {
                i++;  // Move past the '('
                groupMass = calculateMolarMass(formula, i);
                totalMass += groupMass;
            } else if (formula[i] == ')') {
                i++;  // Move past the ')'
                int groupMultiplier = 0;
                while (isdigit(formula[i])) {
                    groupMultiplier = groupMultiplier * 10 + (formula[i] - '0');
                    i++;
                }
                if (groupMultiplier == 0) {
                    groupMultiplier = 1;
                }
                return totalMass * groupMultiplier;
            } else {
                char element[3] = {0};
                element[0] = formula[i];
                i++;

                if (islower(formula[i])) {
                    element[1] = formula[i];
                    i++;
                }

                double atomicMass = molecule.getAtomicMass(element);
                int subscript = 0;
                while (isdigit(formula[i])) {
                    subscript = subscript * 10 + (formula[i] - '0');
                    i++;
                }
                if (subscript == 0) {
                    subscript = 1;
                }

                totalMass += atomicMass * subscript;
            }
        }

        return totalMass;
    }

public:
    void DisplayMolarMass() {
        char formula[50];

        cout << "\n=================== Molar Mass Calculation ===================\n";
        cout << "\nEnter the chemical formula (e.g., H2O, CO2, Ca(NO3)2): ";
        cin >> formula;

        int i = 0;
        double molarMass = calculateMolarMass(formula, i);
        cout << "\nCalculated Molar Mass:\n";
        cout << "------------------------------------------\n";
        cout << "Formula: " << formula << "\n";
        cout << "Molar Mass: " << molarMass << " g/mol\n";
        cout << "------------------------------------------\n";
    }
};

class DilutionCalculator {
public:
    void calculateDilution() {
        double M1 = -1, V1 = -1, M2 = -1, V2 = -1;

        cout << "\n==================== Dilution Calculation ====================\n";
        cout << "Enter the three known values and -1 for the unknown one.\n";

        cout << "Enter M1 (initial concentration in Molar) or -1 if unknown: ";
        cin >> M1;

        cout << "Enter V1 (initial volume in Liters) or -1 if unknown: ";
        cin >> V1;

        cout << "Enter M2 (final concentration in Molar) or -1 if unknown: ";
        cin >> M2;

        cout << "Enter V2 (final volume in Liters) or -1 if unknown: ";
        cin >> V2;

        if (M1 == -1) {
            M1 = (M2 * V2) / V1;
            cout << "\nThe initial concentration (M1) is: " << M1 << " M\n";
        } else if (V1 == -1) {
            V1 = (M2 * V2) / M1;
            cout << "\nThe initial volume (V1) is: " << V1 << " L\n";
        } else if (M2 == -1) {
            M2 = (M1 * V1) / V2;
            cout << "\nThe final concentration (M2) is: " << M2 << " M\n";
        } else if (V2 == -1) {
            V2 = (M1 * V1) / M2;
            cout << "\nThe final volume (V2) is: " << V2 << " L\n";
        } else {
            cout << "\n[Error] Three values must be entered, with one left as -1.\n";
        }
    }
};

class SolutionMaker {
public:
    void calculateMassOfSolute() {
        double molarity, volume, molarMass;
        char formula[50];
        MolarMassCalculator molarMassCalculator;
        int choice;

        cout << "\n=================== Solute Mass Calculator ===================\n";

        cout << "\nEnter the molarity of the solution (mol/L): ";
        cin >> molarity;

        cout << "Enter the volume of the solution (L): ";
        cin >> volume;

        cout << "\nWould you like to:\n";
        cout << "1. Enter the molar mass directly.\n";
        cout << "2. Calculate molar mass from the chemical formula.\n";
        cout << "\nPlease enter your choice (1 or 2): ";
        cin >> choice;

        if (choice == 1) {
            cout << "\nPlease enter the molar mass of the solute (g/mol): ";
            cin >> molarMass;
        } else if (choice == 2) {
            molarMassCalculator.DisplayMolarMass();
        } else {
            cout << "\n[Error] Invalid choice! Please restart the program and try again.\n";
            return;
        }

        double massOfSolute = molarity * volume * molarMass;
        cout << "\nCalculated Mass of Solute:\n";
        cout << "------------------------------------------\n";
        cout << "Molarity (M): " << molarity << " mol/L\n";
        cout << "Volume (V): " << volume << " L\n";
        cout << "Molar Mass (M_m): " << molarMass << " g/mol\n";
        cout << "Mass of Solute: " << massOfSolute << " grams\n";
        cout << "------------------------------------------\n";
    }
};

void main() {
    clrscr();

    MolarMassCalculator molarMassCalculator;
    SolutionMaker solutionMaker;
    DilutionCalculator dilutionCalculator;
    int option;

    cout << "\n========================= ChemCalC++ =========================\n";
    cout << "Please select an option:\n";
    cout << "1. Calculate Molar Mass of a Compound\n";
    cout << "2. Calculate Mass of Solute for Solution Preparation\n";
    cout << "3. Calculate Dilution (M1V1 = M2V2)\n";
    cout << "\nEnter your choice (1, 2, or 3): ";
    cin >> option;

    if (option == 1) {
        molarMassCalculator.DisplayMolarMass();
    } else if (option == 2) {
        solutionMaker.calculateMassOfSolute();
    } else if (option == 3) {
        dilutionCalculator.calculateDilution();
    } else {
        cout << "\n[Error] Invalid choice! Please restart the program and try again.\n";
    }

    cout << "\nThank you for using the ChemCalC++.\nGoodbye!\n";
    getch();
}
