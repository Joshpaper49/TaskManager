# C++ Task Manager

A command-line task management application developed in C++20 to practice object-oriented programming, STL containers, date handling, and user input validation.

**Status:** In Development

## Features

- Interactive command-line menu
- Task creation with customizable names, descriptions, and due dates
- Automatic task creation dates
- Calendar date parsing and validation
- Formatted task tables with automatic text wrapping
- Separate collections for current, completed, and overdue tasks

## Technologies & Concepts

- **Language:** C++20
- **Data Structures:** `std::vector`, `std::string`
- **Date Handling:** `std::chrono`
- **Input Validation:** `std::optional`, exception handling
- **Programming Concepts:** Object-oriented programming, encapsulation, operator overloading

## Project Structure

| File | Purpose |
|---|---|
| `main.cpp` | Initializes the TaskManager and runs the application loop. |
| `Task.h / Task.cpp` | Defines task attributes, date handling, validation, and formatted output. |
| `TaskManager.h / TaskManager.cpp` | Handles menu navigation, task collections, creation, and display. |

## Running the Application

The project requires a C++20-compatible compiler with support for the calendar and time-zone features used by `std::chrono`.

Clone the repository:

```bash
git clone https://github.com/Joshpaper49/TaskManager.git
cd TaskManager
```

Compile the application with a compatible compiler:

```bash
g++ -std=c++20 main.cpp Task.cpp TaskManager.cpp -o TaskManager
```

Run the compiled executable:

```bash
./TaskManager
```

On Windows, use `.\TaskManager.exe`.

## Planned Improvements

- Complete interactive task editing
- Automatically organize completed and overdue tasks
- Implement task deletion
- Add file saving and loading for persistent task storage
- Improve input handling and application testing
