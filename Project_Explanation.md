# Dorm Management System: Technical Project Documentation

This document provides a comprehensive technical breakdown of the Dorm Management System. It is designed to assist in presentations and interviews, covering architecture, file structures, and Data Structures and Algorithms (DSA).

---

## 1. Project Overview
The **Dorm Management System** is a desktop application built using **C++** and the **Qt Framework (Qt6)**. It uses **QML** for a modern, responsive user interface and implements a robust backend architecture to manage students, dorms, rooms, and violations.

### Key Features:
- **Authentication**: Secure login for administrators.
- **Resource Management**: CRUD (Create, Read, Update, Delete) operations for Students, Dorms, and Rooms.
- **Allocation Logic**: Intelligent assignment of students to available rooms based on gender and capacity.
- **Violation Tracking**: Recording and managing student conduct.
- **Persistence**: Data is saved in JSON format for easy portability.

---

## 2. Architecture: MVVM + Repository + Service
The project follows a modular architecture to separate concerns, making the code testable and maintainable.

### The Four Layers:
1.  **View (QML)**: The frontend. It defines the UI and binds to the ViewModel. It has no "business logic."
2.  **ViewModel (C++)**: The bridge. It transforms data from models into a format the View can display and handles user interactions (commands).
3.  **Service Layer**: Coordination. Contains complex "business rules" that span multiple entities (e.g., `AllocationService` handles the logic of putting a student into a room).
4.  **Repository Layer**: Data Access. Encapsulates all logic related to storing and retrieving data (e.g., saving to JSON).
5.  **Models**: Data Definitions. Simple structures/classes representing real-world entities.

```mermaid
graph TD
    UI[QML View] <--> VM[ViewModel]
    VM <--> SVC[Service Layer]
    VM <--> REPO[Repository Layer]
    SVC <--> REPO
    REPO <--> JSON[(JSON Storage)]
```

---

## 3. Data Structures & Algorithms (DSA) Deep Dive
As a student presenting this, you should be ready to discuss why certain choices were made.

### Data Structures
- **`QList<T>` (Dynamic Array)**: Used in all repositories (e.g., `m_students`, `m_rooms`).
    - **Why?**: It provides $O(1)$ random access and efficient $O(1)$ amortized insertion at the end. Since the number of records (students/rooms) is typically in the hundreds or low thousands, the memory overhead is negligible.
- **`QString`**: Used for all string data, providing Unicode support.
- **UUIDs (Universally Unique Identifiers)**: Used as the Primary Key for every entity. This ensures that even if two students have the same name, they are distinct in the system.

### Algorithms & Performance
- **Search (Linear Search)**:
    - **Implementation**: Most lookups (e.g., `getByUuid`) use a `for` loop to check every element.
    - **Complexity**: $O(n)$ where $n$ is the number of items.
    - **Optimization Note**: If the project scaled to millions of records, we would replace `QList` with a `QHash` (Hash Map) to achieve $O(1)$ average lookup time.
- **Filtering**:
    - Used in ViewModels (e.g., searching by name or filtering by gender).
    - **Algorithm**: Iterating through the master list and creating a sub-list based on predicates.
- **Authentication (Hashing)**:
    - Uses a simple hashing algorithm (in `CryptoService`) to avoid storing passwords in plain text—a critical security best practice.

---

## 4. Detailed File-by-File Explanation

### Core & Entry Point
- **`main.cpp`**: The brain of the application setup. It initializes the repositories, services, and view models, then "injects" them into the QML engine so the UI can access them.
- **`CMakeLists.txt`**: The build configuration file. It tells the compiler which files to include and which libraries (Qt6) to link against.

### Models (`src/Models/`)
These are "Plain Old C++ Objects" (POCOs) that represent data.
- **`Student.h/cpp`**: Defines properties like `fullName`, `gender`, `department`, and `roomUuid`.
- **`Dorm.h/cpp`**: Represents a building (e.g., "Hall A").
- **`Room.h/cpp`**: Represents a specific room inside a dorm, tracking `capacity` and `occupancy`.
- **`Admin.h/cpp`**: Stores administrator credentials.
- **`Violation.h/cpp`**: Records of student incidents.

### Repositories (`src/Repositories/`)
These handle the "Persistence" (saving data).
- **`StudentRepository.h/cpp`**: Manages the list of students. Handles saving/loading from `students.json`.
- **`RoomRepository.h/cpp`**: Manages room data.
- **`DormRepository.h/cpp`**: Manages dorm data.
- **`AdminRepository.h/cpp`**: Manages admin accounts for login.

### Services (`src/Services/`)
These handle the "Logic".
- **`AllocationService.h/cpp`**: The most important service. It checks if a room has space, if the student matches the dorm's gender, and then updates both the student and the room objects.
- **`AuthService.h/cpp`**: Handles the login process, comparing hashed passwords.
- **`UuidService.h/cpp`**: Generates unique IDs for new records.
- **`CryptoService.h/cpp`**: Provides SHA-256 or similar hashing for security.

### ViewModels (`src/ViewModels/`)
These are the "Controllers" or "Bridges".
- **`StudentsViewModel.h/cpp`**: Logic for the Students screen. It handles searching, adding new students, and calling the `AllocationService`.
- **`DormsViewModel.h/cpp`**: Logic for managing dorms.
- **`RoomsViewModel.h/cpp`**: Logic for managing rooms/beds.
- **`LoginViewModel.h/cpp`**: Manages the login state and error messages for the UI.
- **`AdminsViewModel.h/cpp`**: Logic for managing other administrators (setting up the system).
- **`DashboardViewModel.h/cpp`**: Aggregates statistics (e.g., "Total Students," "Available Beds") for the home screen.

### UI / Resources (`src/Resources/`)
- **`main.qml`**: The entry point for the UI. It hosts the `StackView` that swaps between the Login screen and the Dashboard.
- **`Sidebar.qml`**: The left-hand navigation menu.
- **`Screens/`**:
    - `LoginScreen.qml`: The landing page for authentication.
    - `DashboardScreen.qml`: Displays high-level stats.
    - `StudentsScreen.qml`: The list and management interface for students.
    - `DormsScreen.qml`: The interface for managing buildings.
    - `RoomsScreen.qml`: The interface for managing room assignments.
    - `AdminsScreen.qml`: Interface for managing account settings and other admins.
- **`Components/`**:
    - `CustomButton.qml`: A styled button used throughout the app for a consistent look.
    - `CustomTextField.qml`: A styled input field with validation support.
    - `StudentCard.qml`: A reusable component to display student data.
    - `DormCard.qml` / `RoomCard.qml`: Visual representations of resources.
- **`qml.qrc`**: The Qt Resource file that bundles all QML and image files into the binary.

---

## 5. Exhaustive File-by-File Index
For your interview, if they ask about a specific file, here is a one-sentence summary for every single one:

| File | Purpose |
| :--- | :--- |
| **`CMakeLists.txt`** | Build system configuration. |
| **`src/main.cpp`** | App entry point and dependency injection. |
| **`src/Models/Student.h`** | Data structure for students. |
| **`src/Models/Dorm.h`** | Data structure for buildings. |
| **`src/Models/Room.h`** | Data structure for dorm rooms. |
| **`src/Models/Violation.h`** | Data structure for student conduct records. |
| **`src/Models/Admin.h`** | Data structure for administrator accounts. |
| **`src/Repositories/StudentRepository.h`** | Manages student persistence (JSON). |
| **`src/Repositories/DormRepository.h`** | Manages dorm persistence (JSON). |
| **`src/Repositories/RoomRepository.h`** | Manages room persistence (JSON). |
| **`src/Repositories/AdminRepository.h`** | Manages admin account persistence (JSON). |
| **`src/Services/AllocationService.h`** | Core business logic for assigning students to rooms. |
| **`src/Services/AuthService.h`** | Login and authentication logic. |
| **`src/Services/UuidService.h`** | Utility for generating unique IDs. |
| **`src/Services/CryptoService.h`** | Utility for password hashing. |
| **`src/Utils/JsonHelper.h`** | Boilerplate code for reading/writing JSON files. |
| **`src/Utils/Seeder.h`** | Fills the database with demo data on the first run. |
| **`src/ViewModels/LoginViewModel.h`** | Logic bridge for the Login UI. |
| **`src/ViewModels/DashboardViewModel.h`** | Logic bridge for the Main Dashboard UI. |
| **`src/ViewModels/StudentsViewModel.h`** | Logic bridge for the Student Management UI. |
| **`src/ViewModels/DormsViewModel.h`** | Logic bridge for the Dorm Management UI. |
| **`src/ViewModels/RoomsViewModel.h`** | Logic bridge for the Room Management UI. |
| **`src/ViewModels/AdminsViewModel.h`** | Logic bridge for the Admin Management UI. |

---

## 6. Interview "Deep Dive" Questions to Prepare For

1.  **"What happens when you click 'Save' on a new student?"**
    - *Answer*: The QML calls a function in `StudentsViewModel`. The ViewModel creates a `Student` object, uses `UuidService` to give it an ID, and tells the `StudentRepository` to `add()` it. The Repository appends it to its `QList` and then calls `save()`, which converts the list to JSON and writes it to the disk.
2.  **"Why use a Service layer instead of putting logic in the Repository?"**
    - *Answer*: Repositories should only care about *data storage*. If we put allocation logic (checking gender/capacity) in the `StudentRepository`, it would need to know too much about rooms and dorms. The `AllocationService` acts as a "mediator" that uses multiple repositories to complete a complex task.
3.  **"How does the UI update automatically when data changes?"**
    - *Answer*: This uses Qt's **Signals and Slots** mechanism. When the ViewModel changes a property (like the student list), it emits a signal (e.g., `studentsChanged`). QML is "listening" for this signal and automatically refreshes the display.

---
*End of Document*
