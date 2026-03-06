# Console-Based Hospital Management System (C++17)

## Program Structure

This project is implemented in [`main.cpp`](./main.cpp) using object-oriented design and STL.

### Classes
- `Patient`
  - Stores: `patientID`, `name`, `age`, `gender`, `disease`, `doctorAssigned`, `phoneNumber`
  - Supports serialization/deserialization for file storage.

- `Doctor`
  - Stores: `doctorID`, `name`, `specialization`, `experience`
  - Supports serialization/deserialization.

- `Appointment`
  - Stores: `appointmentID`, `patientID`, `doctorID`, `date`, `time`
  - Supports serialization/deserialization.

- `HospitalSystem`
  - Maintains vectors for all records.
  - Uses `unordered_map<string, size_t>` indexes for O(1)-average ID lookup.
  - Handles all menus, validation, file I/O, searching, sorting, and updates.

## Data Structures and Algorithms Used

- `vector<Patient>`, `vector<Doctor>`, `vector<Appointment>` for dynamic record storage.
- `unordered_map<string, size_t>` for fast search by ID.
- `std::sort` for ordered display:
  - Patients sorted by name.
  - Doctors sorted by specialization.
  - Appointments sorted by date/time.
- `std::remove_if` for deletion of associated appointments on patient deletion.

## File Handling

Persistent storage files:
- `patients.txt`
- `doctors.txt`
- `appointments.txt`

Behavior:
- Data loads automatically at startup.
- Data saves automatically after create/update/delete operations.
- Main menu includes explicit `Save Data` option.
- Graceful notices/errors for missing or unwritable files.

## Search Time Complexity

With `unordered_map`:
- Search patient by ID: **O(1)** average, **O(n)** worst-case
- Search doctor by ID: **O(1)** average, **O(n)** worst-case
- Search appointment by ID: **O(1)** average, **O(n)** worst-case

Sorting operations for view menus use `std::sort`:
- **O(n log n)**

## Compilation and Run (g++)

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o hospital
./hospital
```

On Windows PowerShell:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o hospital
.\hospital
```

## Example Output (Sample Session)

```text
=======================================
 Hospital Management System (Console)
=======================================
1. Patient Management
2. Doctor Management
3. Appointment System
4. Search Records
5. Save Data
6. Exit
Enter choice: 2

=== Doctor Management ===
1. Add Doctor
2. View Doctor List
3. Assign Doctor to Patient
4. Back
Enter choice: 1
--- Add Doctor ---
Enter doctor ID: D101
Enter name: Dr Mehta
Enter specialization: Cardiology
Enter years of experience (0-60): 12
Doctor added successfully.

=== Patient Management ===
1. Add Patient
2. View All Patients
3. Search Patient by ID
4. Update Patient Details
5. Delete Patient Record
6. Back
Enter choice: 1
--- Add Patient ---
Enter patient ID: P1001
Enter name: Ravi Kumar
Enter age (0-130): 29
Enter gender: Male
Enter disease: Fever
Enter assigned doctor ID (or NA): D101
Enter phone number: 9876543210
Patient added successfully.

=== Appointment System ===
1. Book Appointment
2. View Appointments
3. Cancel Appointment
4. Back
Enter choice: 2
--- View Appointments ---
Appointment ID  Patient ID    Doctor ID   Date          Time
------------------------------------------------------------------
A5001           P1001         D101        2026-03-10    10:30
```
