# Flat File Key-Value Store

## 1. Project Overview

Flat File Key-Value Store is a persistent data storage system developed using the C programming language.

It allows users to store, retrieve, update, delete, and display data using key-value pairs.

Data is stored in a text file instead of a traditional database, providing simple and persistent storage.

## 2. Features

- **SET:** Add a new key or update an existing value.
- **GET:** Retrieve a value using its key.
- **DELETE:** Remove a key-value pair.
- **LIST ALL:** Display all stored records.
- **Data Persistence:** Save and load data from a text file.
- **Duplicate Key Handling:** Update existing keys instead of creating duplicates.
- **Input Validation:** Reject invalid keys, values, and unsupported characters.
- **Error Handling:** Handle missing files, invalid inputs, and storage errors.
- **Web Interface:** Manage data through a browser.
- **Testing:** Test database operations and different error conditions.

## 3. Technologies Used

- C (C11)
- HTML
- CSS
- JavaScript
- Windows Sockets (Winsock2)
- GCC Compiler

## 4. Project Structure

```text
FlatFileKeyValueStore/
├── data/
│   ├── database.txt
│   └── test_database.txt
├── include/
│   └── database.h
├── src/
│   ├── database.c
│   ├── main.c
│   └── server.c
├── tests/
│   └── test.c
├── web/
│   ├── index.html
│   ├── script.js
│   └── style.css
└── README.md
```

## 5. Requirements

- Windows Operating System
- GCC Compiler
- C11 Support
- Web Browser

## 6. How to Build and Run

Open PowerShell in the project folder.

### Build the Console Application

```powershell
gcc -fuse-ld=bfd -std=c11 -Wall -Wextra -I include src/main.c src/database.c -o "$env:TEMP\key_value_store.exe"
```

### Run the Console Application

```powershell
& "$env:TEMP\key_value_store.exe"
```

### Build the Web Server

```powershell
gcc -fuse-ld=bfd -std=c11 -Wall -Wextra -I include src/server.c src/database.c -o "$env:TEMP\server_test.exe" -lws2_32
```

### Run the Web Server

```powershell
& "$env:TEMP\server_test.exe"
```

Keep the server running, then open:

http://localhost:8080

The web interface provides SET, GET, DELETE, and LIST ALL operations.

## 7. Running Tests

Build the test program:

```powershell
gcc -fuse-ld=bfd -std=c11 -Wall -Wextra -I include tests/test.c src/database.c -o "$env:TEMP\test_c.exe"
```

Run the tests:

```powershell
& "$env:TEMP\test_c.exe"
```

Expected output:

```text
All tests passed successfully!
```

The test suite covers:

- Adding and updating records.
- Retrieving existing and missing keys.
- Deleting records.
- Handling duplicate keys.
- Handling empty and invalid inputs.
- Rejecting oversized keys and values.
- Handling malformed records.
- Testing the maximum record capacity.
- Loading a non-existing file.
- Handling invalid file paths during saving.

## 8. Data Storage

The database is stored in `data/database.txt`.

Each record contains a key and a value separated by a tab character.

The application loads stored records when it starts and saves changes to the file.

## 9. Project Goal

The goal of this project is to implement a persistent key-value storage system using C, file handling, error handling, testing, and a web interface.