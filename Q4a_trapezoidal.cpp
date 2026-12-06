// SECV1113 Assignment 2 - Question 4 (Group 5, equation a)
// Numerical integration using the Trapezoidal Rule
// f(x) = sqrt(x) + a*sqrt(x^b) - c/sqrt(x^d)

#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>
#include <vector>
#include <cstdlib>
using namespace std;

// ---------- global data ----------
double a = 0, b = 0, c = 0, d = 0;   // coefficients
double lowerL = 0, upperL = 0, h = 0; // limits and step size
int n = 0;                            // number of sub-intervals
bool dataReady = false;
vector<double> xs, fs;                // xi and f(xi)
double result = 0;
bool computed = false;

// ---------- the function ----------
double f(double x)
{
    return sqrt(x) + a * sqrt(pow(x, b)) - c / sqrt(pow(x, d));
}

// ---------- safe input ----------
// Reads one number; returns false (and clears the stream) if input is not a number.
bool readNumber(const string &prompt, double &value)
{
    cout << prompt;
    if (cin >> value)
        return true;
    if (cin.eof()) exit(0);   // input stream closed
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "  ERROR: invalid input. Please enter a number only.\n";
    return false;
}

// Keeps asking until a valid number is entered.
double askNumber(const string &prompt)
{
    double v;
    while (!readNumber(prompt, v)) {}
    return v;
}

// ---------- option 1: input ----------
void inputData()
{
    cout << "\n--- Enter data for f(x) = sqrt(x) + a*sqrt(x^b) - c/sqrt(x^d) ---\n";
    a = askNumber("Enter a : ");
    b = askNumber("Enter b : ");
    c = askNumber("Enter c : ");
    d = askNumber("Enter d : ");

    // lower limit must be > 0 because of sqrt(x) and division by x^d
    while (true) {
        lowerL = askNumber("Enter lower limit (l) : ");
        if (lowerL > 0) break;
        cout << "  ERROR: l must be greater than 0 (sqrt(x) and c/sqrt(x^d) are undefined/infinite at x <= 0).\n";
    }

    while (true) {
        upperL = askNumber("Enter upper limit (u) : ");
        if (upperL > lowerL) break;
        cout << "  ERROR: u must be greater than l (" << lowerL << ").\n";
    }

    while (true) {
        h = askNumber("Enter step size (h)  : ");
        if (h <= 0) {
            cout << "  ERROR: h must be greater than 0.\n";
            continue;
        }
        if (h > (upperL - lowerL)) {
            cout << "  ERROR: h cannot be larger than (u - l) = " << (upperL - lowerL) << ".\n";
            continue;
        }
        double ratio = (upperL - lowerL) / h;
        n = (int)llround(ratio);
        if (fabs(ratio - n) > 1e-9) {
            cout << "  ERROR: (u - l) / h = " << ratio
                 << " is not a whole number. Choose h so that it divides (u - l) exactly.\n";
            continue;
        }
        break;
    }

    dataReady = true;
    computed = false;
    cout << "\nData saved. Number of sub-intervals n = " << n << "\n";
}

// ---------- option 2: generate xi and f(xi) ----------
void generateTable()
{
    xs.clear();
    fs.clear();
    for (int i = 0; i <= n; i++) {
        double x = lowerL + i * h;
        xs.push_back(x);
        fs.push_back(f(x));
    }
}

void displayTable()
{
    if (!dataReady) {
        cout << "\n  ERROR: please enter the data first (option 1).\n";
        return;
    }
    generateTable();

    cout << "\n--- Values of xi and f(xi) ---\n";
    cout << left << setw(6) << "i" << setw(16) << "xi" << setw(16) << "f(xi)" << "\n";
    cout << string(38, '-') << "\n";
    cout << fixed << setprecision(6);
    for (int i = 0; i <= n; i++)
        cout << left << setw(6) << i << setw(16) << xs[i] << setw(16) << fs[i] << "\n";
}

// ---------- option 3: trapezoidal rule ----------
void trapezoidal()
{
    if (!dataReady) {
        cout << "\n  ERROR: please enter the data first (option 1).\n";
        return;
    }
    generateTable();

    // I = (h/2) * [ f0 + 2(f1 + ... + f(n-1)) + fn ]
    double sumMiddle = 0;
    for (int i = 1; i < n; i++)
        sumMiddle += fs[i];

    result = (h / 2.0) * (fs[0] + 2.0 * sumMiddle + fs[n]);
    computed = true;

    cout << "\n--- Trapezoidal Rule ---\n";
    cout << fixed << setprecision(6);
    cout << "Limits : " << lowerL << " to " << upperL << "\n";
    cout << "h = " << h << ",  n = " << n << "\n";
    cout << "f(x0) = " << fs[0] << ",  f(xn) = " << fs[n] << "\n";
    cout << "Sum of middle terms = " << sumMiddle << "\n";
    cout << "I = (h/2)[f0 + 2(sum of middle) + fn]\n";
    cout << "Integration of f(x) from " << lowerL << " to " << upperL
         << " = " << result << "\n";
}

// ---------- main ----------
int main()
{
    int choice;
    do {
        cout << "\n==========================================\n";
        cout << " NUMERICAL INTEGRATION - TRAPEZOIDAL RULE\n";
        cout << " f(x) = sqrt(x) + a*sqrt(x^b) - c/sqrt(x^d)\n";
        cout << "==========================================\n";
        cout << " 1. Enter data (a, b, c, d, l, u, h)\n";
        cout << " 2. Display xi and f(xi)\n";
        cout << " 3. Calculate integration (Trapezoidal Rule)\n";
        cout << " 4. Display all (table + result)\n";
        cout << " 5. Exit\n";
        cout << "------------------------------------------\n";
        cout << " Choose an option: ";

        if (!(cin >> choice)) {
            if (cin.eof()) return 0;   // input stream closed
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\n  ERROR: invalid choice. Enter a number from 1 to 5.\n";
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1: inputData();     break;
            case 2: displayTable();  break;
            case 3: trapezoidal();   break;
            case 4:
                displayTable();
                if (dataReady) trapezoidal();
                break;
            case 5: cout << "\nProgram ended. Thank you!\n"; break;
            default: cout << "\n  ERROR: invalid choice. Enter a number from 1 to 5.\n";
        }
    } while (choice != 5);

    return 0;
}
