# Car Showroom Management System (C++)

A console-based **Car Showroom Management System** written in C++ that allows you to **add, edit, view, search, filter, and delete car records**. It also includes **colored console output** for better readability using the Windows API.

---

## Features

- **Add New Car Records**: Add details like brand, model, color, year, and price.
- **Edit Existing Records**: Update existing car records by searching with brand and model.
- **View All Records**: Display all cars with clear formatting.
- **Search Records**: Find cars by brand and model.
- **Filter Records**: Filter cars by price range, color, brand, model, or year range.
- **Delete Records**: Remove records with confirmation.
- **File Persistence**: Records are saved to and loaded from a text file.
- **Colored Console Output**: Important messages and different sections are highlighted using colors.

---

## Technologies Used

- **C++**: Core programming language.
- **STL (Standard Template Library)**: `vector`, `string`, algorithms like `transform`.
- **File I/O**: Reading/writing car records from/to a text file.
- **Windows API (`windows.h`)**: For changing console text color.
- **`cars.h`**: A header containing the list of valid car brands (`carBrands`).

---

## Global Variables

The program uses two important global variables that can be changed as needed:

| Variable | Description | Default Value |
|----------|-------------|---------------|
| `YEAR` | Maximum allowed year for a car entry | `2026` |
| `FILE_PATH` | Path to the text file where car records are stored | `carMangaementCPP.txt` |

> **Tip:** Make sure the file path exists and your program has write permissions. Change it to a path of your choice if needed.

---

## Getting Started

### Prerequisites

- Windows OS (for console colors using `windows.h`)
- C++ compiler (e.g., **g++**, **Visual Studio**, **Code::Blocks**)

## Usage
- Navigate the menu by entering the corresponding number.
- Follow prompts to add, edit, search, filter, or delete car records.
- Records are automatically saved to the file after any modification
- Colors:
    * **Red** = Errors or invalid input
    * **Green** = Successful actions
    * **Yellow** = Confirmation prompts
    * **Blue** = Information or headers

## Notes
- **Console Colors**: You can customize colors by modifying the `setColor(int color)` function.
- **Changing Maximum year**: Update the `YEAR` constant if you want to allow future car models.
- **File Path**: Make sure the file path in `FILE_PATH` exists. The program will create the file if it doesn't exist, but the folder must exist.
- **Valid Brands**: Only brands listed in `cars.h` are accepted. Update `cars.h` if you want to add new brands.

## License
*This project is **open source** and free to use. Feel free to modify and distribute it.*

## Author
**Hassaan Mubarak** - Developed in 2026 as a console-based C++ project.