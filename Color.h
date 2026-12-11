#ifndef COLOR_H_
#define COLOR_H_

#include <string>

// Stores the name and RGB values of a color in a single object
// Each RGB component ranges from 0 to 255
class Color {
private:
    // Private variables prevent direct access from outside the class
    std::string name;
    int red, green, blue;

public:
    // Constructor: initializes the color using the given values
    Color(std::string n, int r, int g, int b);

    // Getters return the stored values without allowing them to be changed
    // const means these functions do not modify the Color object
    std::string getName() const;
    int getRed() const;
    int getGreen() const;
    int getBlue() const;
};

#endif
