// Diego Schopp
// RGB Color Vision Palette Advisor
// Compares color pairs for a selected type of color blindness and saves
// the estimated compatibility ratings to a txt.
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>
using namespace std;

// Stores the name and RGB values of a color in a single object
// Each RGB component ranges from 0 to 255
class Color {
public:
    string name;
    int red, green, blue;

    // Constructor: initializes the color using the given values
    Color(string n, int r, int g, int b) {
        name = n;
        red = r;
        green = g;
        blue = b;
    }
};

// Function prototypes allow main() to call functions defined below it
vector<Color> makeColorList();

string getVisionType(int choice);

int findColor(vector<Color>& colors, string name);

string rateColors(const Color& first, const Color& second, string vision, string& warning);

void showReport();

int main() {
    // Createlist of colors and declare variables for user input

    vector<Color> colors = makeColorList();
    int choice, combinations;
    string color1, color2, warning, rating;

    // Ask user to select a type of color blindness

    cout << "RGB Color Vision Palette Advisor\n";
    cout << "1. Protanopia\n2. Deuteranopia\n3. Tritanopia\n";
    cout << "Choose your type of color blindness: ";
    if (!(cin >> choice)) return 1;

    // Convert the menu number into a vision type and reject choices that aren't possible

    string vision = getVisionType(choice);
    if (vision == "Invalid") {
        cout << "Invalid choice.\n";
        return 1;
    }

    // Display the available colors and ask how many pairs to compare?

    cout << "Available colors: ";
    for (int i = 0; i < static_cast<int>(colors.size()); i++) {
        cout << colors[i].name << " ";
    }

    // The number of combinations determines how many times the loop runs

    cout << "\nHow many color combinations? ";
    if (!(cin >> combinations) || combinations < 1) return 1;

    // File output: create the report and check that it opened
    // Opening with ofstream replaces the contents of any previous report

    ofstream report("colorvision_report.txt");
    if (!report) {
        cout << "Could not open report.\n";
        return 1;
    }

    report << "RGB Color Vision Palette Advisor\n";
    report << "Vision type: " << vision << "\n\n";

    // Repeat for each color combination entered by the user
    for (int i = 0; i < combinations; i++) {
        cout << "Enter two colors (lowercase): ";
        if (!(cin >> color1 >> color2)) return 1;
        // Find the position of each color in the vector
        // A position of -1 means the entered color was not found
        int firstIndex = findColor(colors, color1);
        int secondIndex = findColor(colors, color2);
        if (firstIndex == -1 || secondIndex == -1) {
            cout << "Invalid color. Try again.\n";
            i--; // Retry without counting the invalid combination
        } else {
            // Access the selected Color objects directly using their indexes
            // rateColors returns the rating and updates the warning by reference
            // Write both results to the report for this combination
            rating = rateColors(colors[firstIndex], colors[secondIndex], vision, warning);
            report << color1 << " and " << color2 << ": " << rating << "\n";
            report << warning << "\n\n";
        }
    }

    report << "Ratings are estimates, not accessibility certification.\n";
    report << "Use labels or patterns in addition to color.\n";
    // Close the output file before opening it for reading
    report.close();
    // Read the completed report back from the file and display it
    showReport();
    return 0;
}

// Creates and returns a vector containing all 11 colors
// Each Color object is initialized with its name and RGB values
vector<Color> makeColorList() {
    vector<Color> colors = {
        Color("red", 255, 0, 0), Color("green", 0, 128, 0),
        Color("blue", 0, 0, 255), Color("yellow", 255, 255, 0),
        Color("purple", 128, 0, 128), Color("orange", 255, 165, 0),
        Color("pink", 255, 192, 203), Color("brown", 165, 42, 42),
        Color("gray", 128, 128, 128), Color("black", 0, 0, 0),
        Color("white", 255, 255, 255)
    };
    return colors;
}

// Pass by value: choice is copied, so the og variable is unchanged
// The switch returns the vision type corresponding to the menu selection
string getVisionType(int choice) {
    switch (choice) {
        case 1: return "Protanopia";
        case 2: return "Deuteranopia";
        case 3: return "Tritanopia";
        default: return "Invalid";
    }
}

// Search vector for a color with the same name as the user input
// The vector is passed by reference to avoid making a copy
// Return the index of the matching color so main() can access it
int findColor(vector<Color>& colors, string name) {
    for (int i = 0; i < static_cast<int>(colors.size()); i++) {
        if (colors[i].name == name) return i;
    }
    return -1; // No matching color was found!!!
}

// Pass by reference: warning is updated for the report
/* The two color objects are passed by const reference so they are not copied
   or modified The function returns the compatibility rating as a string */

string rateColors(const Color& first, const Color& second, string vision, string& warning) {
    // Calculate the total difference between the RGB values
    // abs() keeps each difference positive or zero before adding them
    // sry for long line of code :(

    int difference = abs(first.red - second.red) + abs(first.green - second.green) + abs(first.blue - second.blue);

    // Check common color combinations that may be difficult to distinguish
    // Check both possible orders so the order of user input does not matter

    bool redGreen = (first.name == "red" && second.name == "green") || (first.name == "green" && second.name == "red");
    bool blueYellow = (first.name == "blue" && second.name == "yellow") || (first.name == "yellow" && second.name == "blue");

    // Check the vision-specific color pairs before using the RGB difference
    // Differences below 150 are poor, below 350 are moderate, and larger
    // differences are great!! These thresholds are simplf estimates

    if (((vision == "Protanopia" || vision == "Deuteranopia") && redGreen) || (vision == "Tritanopia" && blueYellow)) {
        warning = "These colors may be difficult to distinguish. Try black and white.";
        return "POOR";
    } else if (difference < 150) {
        warning = "Colors have similar RGB values. Try more distinct colors.";
        return "POOR";
    } else if (difference < 350) {
        warning = "Use labels or patterns to help distinguish these colors.";
        return "MODERATE";
    } else {
        warning = "Large RGB difference; check actual accessibility before use.";
        return "GOOD";
    }
}

// Void function: reads the saved report and displays it on the screen

void showReport() {

    // Open the same file created in main() and check for a file error
    ifstream report("colorvision_report.txt");
    string line;
    if (!report) {
        cout << "Could not read report.\n";
        return;
    }

    cout << "\n--- Report ---\n";
    // File input: getline reads an entire line, including spaces
    // The while loop stops when there are no more lines to read
    
    while (getline(report, line)) {
        cout << line << endl;
    }
    report.close();
}
