# Color Vision Palette Advisor

## Description

**version 1.0**

The version 1.0 program asked the user to select a type of color blindness
and enter two color names. It then evaluated how difficult that color pair
might be to differentiate and displayed an accessibility rating.

## Developer

Diego Schopp

## Getting Started

**version 2.0 Updates**

The goal of version 2.0 is to build on the original program by using RGB
values for the color comparisons and saving the results in a file. The user
can type common names such as `red` or `blue`, and the program looks up their
RGB values. For example, blue is stored as RGB `(0, 0, 255)`.

To use the program, type `1`, `2`, or `3` to select protanopia, deuteranopia,
or tritanopia. Then enter the number of color combinations to check and type
two color names for each combination. The color list includes common colors:
red, green, blue, yellow, purple, orange, pink, brown, gray, black, and white.
It does not use technical color names or shade names such as dark red or light
blue.

The program gives each pair a poor, moderate, or good rating. The program
checks for invalid menu choices, invalid numbers, and color names that are not
in the color list.

The color list is stored in a vector. The `makeColorList` function creates the
vector, `findColor` searches it, and `rateColors` compares two RGB colors.
These functions demonstrate pass-by-value and pass-by-reference parameters as
well as different return types. The program uses `ofstream` to create
`colorvision_report.txt` and save the results after the combinations are
checked.

To compile and run the program, use:

```bash
g++ --std=c++11 main.cpp -o cvp
./cvp
```

Here is an example of the program running:

```text
RGB Color Vision Palette Advisor
Enter common color names such as blue, red, or green.

1. Protanopia
2. Deuteranopia
3. Tritanopia
Type 1, 2, or 3 for the type you would like to test: 1
How many color combinations would you like to test? 1

Combination #1
Enter the first color: red
Enter the second color: green
red is RGB(255, 0, 0).
green is RGB(0, 128, 0).
These colors may be difficult to differentiate.
Accessibility rating: POOR

A report was saved to colorvision_report.txt.
Finished evaluating the color palette.
```

**version 3.0 Updates**

The goal of version 3.0 is to build on the previous program by using a
`Color` class to store the name and RGB values of each color. The constructor
initializes these values when each color is added to the vector. The program
still uses the same 11 colors and three types of color blindness.

The class is declared in `Color.h` and its functions are defined in
`Color.cpp`. The name and RGB values are private, and public getter
functions allow the main program to read them without directly changing them.
This demonstrates encapsulation and information hiding. The main program
uses a vector of `Color` objects and calls `getName`, `getRed`, `getGreen`,
and `getBlue` to access their stored values.

The program now displays the available colors before asking the user to
enter two lowercase color names for each combination. If an invalid color
is entered, the user can try again without losing one of their combinations.
The `findColor` function returns the position of the color in the vector.

The program checks for color combinations that may be difficult to
distinguish for the selected type of color blindness and uses the RGB
differences to give each pair a poor, moderate, or good rating. The report
also includes warnings and suggestions, such as using black and white or
adding labels and patterns to help differentiate colors. These ratings are
estimates and do not guarantee accessibility.

The program uses `ofstream` to save the results in `colorvision_report.txt`.
The new `showReport` function uses `ifstream` and `getline` to read the
completed report and display it on the screen. This allows the user to view
all of the results together after entering their color combinations.

To compile version 3.0, keep `main.cpp`, `Color.h`, and `Color.cpp` in
the same folder and include both C++ source files in the compile command:

```bash
g++ --std=c++11 main.cpp Color.cpp -o cvp
./cvp
```
