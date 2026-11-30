# Smart Campus Lost And Found System

## Overview
The **Smart Campus Lost & Found Management System** is a console-based application built in C++ designed to help university students and staff efficiently report, search, and manage lost and found items across the campus. It includes secure student portal access, automated matching between lost and found records, reporting tools, and persistent file storage.

## Key Features
- **Student Portal Simulation**: Secure login entry using Student ID/Roll Number.
- **Item Reporting**: File detailed reports for both lost and found items with categorical metadata.
- **Advanced Search**: Query items by category, location, or name.
- **Auto-Matching Engine**: Automatically detect potential matches between lost and found logs.
- **Record Management**: View complete records, delete obsolete entries, and generate item statistics.
- **Data Persistence**: Save and load records securely via local file storage (`lost_found_records.txt`).

## Tech Stack
- **Language**: C++
- **Standard Libraries**: `<iostream>`, `<fstream>`, `<string>`, `<iomanip>`

## How to Run
1. Ensure you have a C++ compiler installed (e.g., `g++`).
2. Compile the source code:
   ```bash
   g++ smart_campus_lost_found.cpp -o smart_campus_lost_found
   ```
3. Run the executable:
   ```bash
   ./smart_campus_lost_found
   ```