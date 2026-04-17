
Dormitory Management System

Qt Quick (QML) + C++ | Encrypted JSON Storage

⸻

1. System Overview

A desktop-based dormitory management system used exclusively by admins and superadmins to manage students, dorm buildings, rooms, allocations, and violations across multiple dorm buildings.
 • No student-facing access
 • No payment handling
 • Persistent, optionally encrypted JSON storage
 • Manual room allocation only

⸻

2. User Roles & Permissions

2.1 Admin
 • Authenticate using username + password
 • Manage:
 • Students
 • Dorm buildings
 • Rooms
 • Room allocations
 • Student violations (append-only)
 • View room occupancy

2.2 Superadmin
 • All admin permissions
 • Additional capabilities:
 • Create admins
 • Update admin usernames
 • Reset admin passwords
 • Disable admins
 • Delete admins
 • Created on first application launch

⸻

3. Identification Strategy

3.1 UUID-Based Identification
 • All internal entities are identified using UUIDv4
 • No human-readable IDs used internally
 • UUIDs are generated in C++ at creation time

Example:

550e8400-e29b-41d4-a716-446655440000

Applies to:
 • Students
 • Dorm buildings
 • Rooms
 • Admins
 • Violations

⸻

4. Core Domain Models (JSON)

⸻

4.1 Student

Rules
 • A student may be unassigned
 • A student can occupy only one room at a time
 • No dorm or room history tracking
 • Violations are append-only

{
  "uuid": "uuid-v4",
  "fullName": "John Doe",
  "gender": "male",
  "department": "Computer Science",
  "year": 2,
  "phone": "+2519xxxxxxx",
  "originLocation": "Bahir Dar",
  "admissionType": "regular",
  "assignedRoomUuid": "room-uuid-or-null",
  "violations": [
    {
      "uuid": "violation-uuid",
      "timestamp": "2025-01-12T21:45:00Z",
      "note": "Returned after curfew",
      "createdByAdminUsername": "admin1"
    }
  ]
}


⸻

4.2 Dorm Building

Rules
 • Dorms may be gender-specific or mixed
 • Gender is informational only (not enforced)

{
  "uuid": "uuid-v4",
  "name": "Block A",
  "gender": "mixed",
  "location": "Main Campus"
}


⸻

4.3 Room

Rules
 • Rooms cannot be overfilled
 • Rooms cannot be unavailable or locked
 • Allocation is manual
 • UI must clearly indicate full rooms

{
  "uuid": "uuid-v4",
  "dormUuid": "dorm-uuid",
  "roomNumber": "101",
  "floor": 1,
  "numberOfBeds": 4,
  "occupiedStudentUuids": [
    "student-uuid-1",
    "student-uuid-2"
  ]
}


⸻

4.4 Admin User

{
  "uuid": "uuid-v4",
  "username": "admin1",
  "passwordHash": "sha256_hash",
  "role": "admin",
  "disabled": false
}


⸻

5. Data Storage & Security

⸻

5.1 File Layout

/data
  ├── students.json
  ├── dorms.json
  ├── rooms.json
  ├── admins.json
  └── app_config.json


⸻

5.2 Encryption

Compile-Time Toggle

constexpr bool ENCRYPT_JSON_FILES = true;

 • When enabled:
 • JSON is encrypted before writing
 • Decrypted on load
 • When disabled:
 • Plain JSON (debug / grading)

Encryption Responsibility
 • Centralized in CryptoService
 • Simple symmetric encryption acceptable for academic use

⸻

5.3 Persistence Policy
 • Auto-save on every state change
 • No manual save button
 • In-memory state is always source-of-truth

⸻

6. Authentication & Authorization

⸻

6.1 First Launch Behavior
 • If admins.json does not exist or is empty:
 • Show Create Superadmin Screen
 • Require username + password
 • Hash password before saving

⸻

6.2 Password Handling
 • Passwords are never stored or logged in plain text
 • Hash algorithm: SHA-256 via QCryptographicHash

⸻

7. UI Architecture (Qt Quick)

⸻

7.1 Technology Stack
 • Qt Quick (QML) for UI
 • C++ for:
 • Business logic
 • Validation
 • Persistence
 • Encryption
 • UUID generation

⸻

7.2 Navigation Style
 • Side-bar navigation
 • Left-aligned persistent menu

Menu Items
 • Dashboard
 • Students
 • Dorms
 • Rooms
 • Allocations
 • Admin Management (superadmin only)

⸻

7.3 Required Screens

Euel, [12/25/25 4:58 PM]
Login Screen
 • Username field
 • Password field
 • Error feedback for:
 • Invalid credentials
 • Disabled admin

⸻

Dashboard
 • Total students
 • Total rooms
 • Number of full rooms
 • Unassigned students count

⸻

Students Screen
 • Table view
 • Create / edit / delete students
 • Assign / unassign room
 • Violations panel:
 • Append-only
 • Shows timestamp + admin username

⸻

Dorms Screen
 • Create / edit / delete dorm buildings

⸻

Rooms Screen
 • Create / edit / delete rooms
 • Occupancy indicator:
 • Full → red UI signal
 • Available → normal state

⸻

Allocations Screen
 • Select student
 • Select room
 • Validation:
 • Block if room is full
 • Show error dialog

⸻

Admin Management Screen (Superadmin)
 • Create admin
 • Edit username
 • Reset password
 • Disable / enable admin
 • Delete admin

⸻

8. Application Architecture (Beginner-Friendly)

⸻

8.1 Layered Structure

QML UI
 ↓
ViewModels (QObject + Q_PROPERTY)
 ↓
Services
 ↓
Repositories
 ↓
Encrypted JSON Files


⸻

8.2 Core C++ Components

Models
 • Student
 • Dorm
 • Room
 • Admin
 • Violation

Repositories
 • StudentRepository
 • DormRepository
 • RoomRepository
 • AdminRepository

Responsibilities:
 • Load from disk
 • Save to disk
 • Maintain in-memory collections

⸻

Services
 • AuthService
 • AllocationService
 • ValidationService
 • CryptoService
 • UuidService

⸻

9. Validation Rules
 • Room capacity must not be exceeded
 • Students cannot be assigned to multiple rooms
 • Disabled admins cannot log in
 • UUID uniqueness enforced at creation

⸻

10. Error Handling & Feedback
 • Blocking error dialogs for:
 • Full room allocation attempts
 • Invalid login
 • Missing required fields
 • Visual UI signal for full rooms

⸻

11. Step-by-Step Development Plan

⸻

Phase 1 – Project Setup
 1. Create Qt Quick application
 2. Configure QML + C++ integration
 3. Set up project directory structure

⸻

Phase 2 – Core Utilities
 4. Implement UUIDv4 generator
 5. Implement password hashing
 6. Implement encryption service
 7. Create JSON read/write helpers

⸻

Phase 3 – Persistence Layer
 8. Implement repositories
 9. Auto-save mechanism
 10. Config file handling

⸻

Phase 4 – Authentication
 11. Admin model
 12. First-launch superadmin flow
 13. Login screen + logic

⸻

Phase 5 – Domain Models
 14. Student model
 15. Dorm model
 16. Room model
 17. Violation model

⸻

Phase 6 – UI Screens
 18. Sidebar navigation
 19. Dashboard
 20. Students UI
 21. Dorms UI
 22. Rooms UI

⸻

Phase 7 – Allocation Logic
 23. AllocationService
 24. Room capacity validation
 25. Allocation UI + error feedback

⸻

Phase 8 – Violations
 26. Append-only violation creation
 27. Admin attribution
 28. UI display

⸻

Phase 9 – Superadmin Features
 29. Admin management UI
 30. Password reset logic
 31. Admin enable/disable logic

⸻

Phase 10 – Finalization
 32. Input validation
 33. Error handling polish
 34. UI consistency pass
 35. Documentation & submission prep

⸻

12. Why This Is Strong Academically
 • Clear domain modeling
 • Secure authentication
 • UUID-based identification
 • Persistent encrypted storage
 • Manual allocation with validation
 • Clean, layered architecture
 • Complexity appropriate for a university project
