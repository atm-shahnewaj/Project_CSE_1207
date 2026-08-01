# Hotel Management System

A console-based Hotel Management System written in C++. It provides staff login/registration, guest check-in/check-out, room management, guest information lookup, and reservation handling — all persisted to local text files.

## Features

- **User Authentication**
  - Staff registration with username, employee ID, phone, email, and a masked password (min. 8 characters)
  - Secure login with hidden password input (`*` masking, backspace support)

- **Guest Check-In / Check-Out**
  - Record guest details (name, phone, NID, email, address, room, check-in date)
  - Check out a guest by room number and record the check-out date

- **Room Management**
  - View all rooms
  - Check availability of a specific room
  - Add a new room (number, capacity, rent per day)
  - Delete a room

- **Guest Information**
  - View all guest records (sorted by check-in date)
  - Search guest by contact number
  - Search guest by name
  - Edit guest details (per-field skip supported)
  - Delete a guest record

- **Reservations**
  - Create a new reservation
  - View all reservations
  - Delete a reservation by room number and arrival date

## Data Storage

The application persists data in plain text files created in the working directory at runtime:

| File              | Contents                                   |
|--------------------|---------------------------------------------|
| `users.txt`        | Staff login credentials                     |
| `guest.txt`        | Checked-in guest records                    |
| `room.txt`         | Room inventory                              |
| `reservation.txt`  | Reservation records                         |

> These files are generated automatically on first use and are not included in the repository.

## Requirements

- Windows OS (uses `conio.h` for `_getch()` and `system("cls")`)
- A C++ compiler with C++11 support or later (e.g. MinGW, MSVC)

## Build & Run

Using g++ (MinGW on Windows):

```bash
g++ main.cpp -o hotel.exe
hotel.exe
```

Using an IDE such as Code::Blocks or Visual Studio, simply create a project, add `main.cpp`, and build.

> **Note:** This project relies on `conio.h`, which is Windows-specific. It will not compile out-of-the-box on Linux/macOS without modification (e.g. replacing `_getch()` and `system("cls")` with cross-platform alternatives).

## Usage

1. Launch the program.
2. Register a new staff account or log in with existing credentials.
3. From the main menu, choose an option:
   - `1` Check In a guest
   - `2` Check Out a guest
   - `3` Manage/view available rooms
   - `4` View, search, edit, or delete guest information
   - `5` Manage reservations
   - `6` Log out / exit
4. Follow the on-screen prompts for each operation.

## Project Structure

```
.
├── main.cpp     # Entire application source (classes: hotel, Guest, Room, RoomManager,
│                #   Guest_info, Reservation, ReservationManager)
└── README.md
```

## Known Limitations

- Passwords are stored in plain text (not hashed) — not suitable for production use.
- Data files use `|`-delimited plain text with no locking, so concurrent access is unsafe.
- Windows-only due to `conio.h` usage.
- Minimal input validation on user-entered data.

## License

No license specified. Add one (e.g. MIT) if you intend to share or accept contributions.
