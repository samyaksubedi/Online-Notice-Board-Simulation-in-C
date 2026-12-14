# College Notice Board Simulation

A C11 Windows desktop app that simulates an online college notice board. It is built with the Win32 API, stores everything in CSV files, and is an academic project demonstrating structures, modular programming, file handling, CSV escaping, authentication, and role-based access control.

## Features

- **First-run setup:** if no administrator exists, the app opens a screen to create one.
- **Login** with email and password, leading to an admin or student dashboard.
- **Admin dashboard**
  - Add, update, and delete notices (select a notice in the list to edit it).
  - Create student accounts with a temporary password, view registered students, and delete them.
  - Change their own password.
- **Student dashboard**
  - Profile line showing student ID, email, and role.
  - Notice list; selecting one shows its full details.
  - Change their own password.
- **Forced first-login reset:** new students must change their temporary password before they can use the dashboard.
- Passwords must be at least 6 characters.
- CSV persistence in `data/users.csv` and `data/notices.csv`; quoted fields allow commas and double quotes in notice text.

## Build

Requires GCC for Windows (MinGW-w64 / MSYS2). From the project folder:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -mwindows -o notice_board.exe gui.c utils/utils.c storage/storage.c users/users.c notices/notices.c
```

`-mwindows` makes it a window app, so no console window opens. With GNU Make installed, `make gui` builds the same program as `notice_board_gui.exe`.

## Run

Double-click `notice_board.exe` or run:

```powershell
.\notice_board.exe
```

The app always uses the `data` folder next to the `.exe`, creating it and the CSV headers if they are missing.

## Demo data

To fill the app with sample accounts and notices, run:

```powershell
python seed_data.py
```

| Role | Email | Password |
|---|---|---|
| Admin | admin@college.edu | admin123 |
| Student | aarav.sharma@college.edu (and sita.karki, rohan.thapa, priya.gurung) | student123 |
| New student | new.student@college.edu | welcome123 (must change on first login) |

The script is safe to run more than once: existing users and notices are skipped. To start completely fresh, delete the files in `data/` first.

## Project structure

| Path | Purpose |
|---|---|
| `gui.c` | Window version: screens, buttons, and event handling |
| `terminal.c` | Alternative text-menu version (see below) |
| `storage/` | Creates the data folder and CSV files, reads and writes CSV fields |
| `users/` | Load, save, find, add, and delete user accounts |
| `notices/` | Load, save, add, update, and delete notices |
| `utils/` | Shared helpers (input, email check, timestamps) |
| `models/` | `User` and `Notice` structures |
| `auth/`, `admin/`, `student/` | Menus used only by the terminal version |
| `seed_data.py` | Fills the data files with demo records |

## Storage

`users.csv` stores `id,email,password,role,first_login`. `notices.csv` stores `id,title,description,created_at,updated_at`. Updates and deletions write a temporary CSV first and only replace the original after a successful write.

## Terminal version

The same app also exists as a text-menu program sharing the same data files:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -o notice_board_cli.exe terminal.c utils/utils.c storage/storage.c users/users.c notices/notices.c auth/auth.c admin/admin.c student/student.c
```

## Known limitations

Passwords are stored as plaintext to keep the CSV-based C exercise approachable. Plaintext passwords are unsafe and must never be used in production software. The app also uses fixed-size in-memory arrays (up to 500 users and 500 notices) and runs on Windows only.
