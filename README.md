# Library Management System

A simple C++ console application for managing a library, supporting admin and student roles, book management, and persistent storage.

## Features
- **Admin**
  - Add, remove, list, issue, and return books
  - View all issued books
- **Student**
  - Register and login
  - Search, borrow, return, and view their own books
- **Book Management**
  - Track book status (available/issued)
  - Prevent duplicate book IDs
  - Prevent removal of issued books
- **Persistence**
  - Books and users are saved in `data/books.db` and `data/users.db`
- **Testing**
  - Unit tests using Catch2 (`test/test_library.cpp`)

## Getting Started

### Prerequisites
- C++17 compatible compiler
- CMake 3.14+

### Build & Run


#### On Windows (manual steps)
```sh
mkdir build
cd build
cmake ..
cmake --build .
./LibrarySystem   # or LibrarySystem.exe
```

### Running Tests
From the `build` directory:
```sh
./Tests   # or Tests.exe
```


## Directory Structure
```
LibraryManagement/
  include/      # Header files
  src/          # Source files
  data/         # Persistent data (created at runtime)
  test/         # Unit tests
  main.cpp      # Entry point
  CMakeLists.txt
  run.sh        # Build & run script (Linux/macOS/WSL)
```

## Notes
- Only students can register via the app; admin credentials are pre-set.
- The app creates the `data/` directory automatically if missing.
- All user and book data is stored in plain text for simplicity.
