# Assessment 2

A collection of six C++ console applications completed for my second assessment at OPIT.

## Tasks

| Task | Description |
| --- | --- |
| `TASK_1` | Adjusts values in an integer array by a positive or negative amount entered by the user. |
| `TASK_2` | Reads expense records from a text file, reports totals and the highest expense, and writes a summary file. |
| `TASK_3` | Searches a product inventory by ID, adds restock quantities, and identifies low-stock products. |
| `TASK_4` | Parses weather CSV records and creates a report with the average temperature, highest-temperature date, and humid-day count. |
| `TASK_5` | Demonstrates inheritance and polymorphism by calculating standard and express delivery costs. |
| `TASK_6` | Provides a menu-based appointment system that lists, searches, adds, cancels, and saves appointments. |

## Requirements

- Windows
- Microsoft Visual Studio 2022
- C++ Desktop Development workload

Each task folder contains its own Visual Studio solution (`.sln`) and project (`.vcxproj`) files.

## Building and Running

1. Clone or download this repository.
2. Open the desired `.sln` file in Visual Studio.
3. Select **Build > Build Solution**.
4. Run the application with **Debug > Start Without Debugging**.

Example:

```text
TASK_2/TASK_2.sln
```

For tasks that read or write data files, run the program from the task folder or keep the relevant files beside the executable. The data files used by the applications are located in the same folders as their source code.

## Repository Structure

```text
Assessment_2/
|-- TASK_1/
|-- TASK_2/
|   |-- expenses.txt
|   `-- expense_summary.txt
|-- TASK_3/
|-- TASK_4/
|   |-- weather_records.csv
|   `-- weather_report.txt
|-- TASK_5/
`-- TASK_6/
    |-- appointments.csv
    `-- appointments_updated.csv
```
