# Job & Internship Tracker

A C++ desktop application built with Qt6 to help students manage and track all their job and internship applications in one place.

---

## What Problem Does It Solve?

When job hunting, students apply to 20–30+ places and lose track of:
- Did I hear back from this company?
- When is this deadline?
- Did I have an interview scheduled?
- Which companies rejected me vs ghosted me?

This system solves all of that with a clean graphical interface.

---

## Features

- Add Internship or Job applications with full details
- View all applications in a searchable table
- Update application status (Applied / Interview / Offered / Rejected / Ghosted)
- Add Technical or HR interview rounds to any application
- Click any row to see full application details
- View summary report with success rate
- All data is automatically saved and loaded on startup

---

## OOP Concepts Used

| Concept | Where Applied |
|---|---|
| Encapsulation | All classes use private attributes with getters/setters |
| Inheritance | `InternshipApplication` and `JobApplication` inherit from `Application`. `TechnicalInterview` and `HRInterview` inherit from `Interview` |
| Polymorphism | `vector<Application*>` stores both types. `display()` and `getType()` are virtual and overridden |
| Composition | `Application` HAS-A `Company` object directly |
| Aggregation | `ReportGenerator` holds a reference to `Tracker` |
| Abstraction | Base classes `Application` and `Interview` define the interface |

---

## Class Architecture

```
Application  (base)
├── InternshipApplication   + duration
└── JobApplication          + salaryExpected

Interview  (base)
├── TechnicalInterview      + topic, difficultyRating
└── HRInterview             + interviewerName

Tracker          → manages vector<Application*>
ReportGenerator  → reads from Tracker, prints summaries
FileHandler      → saves and loads data to applications.txt
MainWindow       → Qt GUI, connects all classes
```

---

## Tech Stack

- **Language:** C++ 17
- **GUI Framework:** Qt 6 (Widgets)
- **Build System:** CMake
- **IDE:** Qt Creator
- **Data Storage:** Plain text file (applications.txt)

---

Project Structure

CS112_job_tracker_project_GUI/
├── main.cpp
├── mainwindow.h / mainwindow.cpp    ← Qt GUI
├── application.h / application.cpp  ← Base class
├── internshipapplication.h/.cpp
├── jobapplication.h/.cpp
├── interview.h / interview.cpp       ← Base class
├── technicalinterview.h/.cpp
├── HRinterview.h/.cpp
├── company.h / company.cpp
├── tracker.h / tracker.cpp
├── reportgenerator.h/.cpp
├── FileHandler.h / FileHandler.cpp
└── CMakeLists.txt

## Screenshots
<img width="1310" height="807" alt="image" src="https://github.com/user-attachments/assets/e7210a2b-2b1b-4ba0-82ca-2a4d26efd2ee" />
<img width="1311" height="807" alt="image" src="https://github.com/user-attachments/assets/90005f10-ca3e-4d69-94a4-aef6f6932258" />
<img width="1312" height="807" alt="image" src="https://github.com/user-attachments/assets/4844bcfb-6976-4f97-8407-92d4802f9f0f" />



