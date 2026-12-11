#include "Color.h"
using namespace std;

// Constructor: initializes the color using the given values
Color::Color(string n, int r, int g, int b) {
    name = n;
    red = r;
    green = g;
    blue = b;
}

// The Color:: prefix identifies these functions as members of the Color class
// Each getter returns a private member variable without changing the object
string Color::getName() const {
    return name;
}

int Color::getRed() const {
    return red;
}

int Color::getGreen() const {
    return green;
}

int Color::getBlue() const {
    return blue;
}
