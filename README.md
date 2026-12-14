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

## Build and run

The app comes in two versions that share the same data files:

- **GUI version** (`gui.c`): a normal Windows app with buttons, text boxes and lists.
- **Terminal version** (`terminal.c`): a text-menu program in the console.

You need GCC for Windows (MinGW-w64 / MSYS2). Run every command from the project folder.

### GUI version

Build:

```powershell
gcc gui.c utils/utils.c storage/storage.c users/users.c notices/notices.c -o gui.exe -mwindows
```

Run (or double-click `gui.exe`):

```powershell
.\gui.exe
```

### Terminal version

Build:

```powershell
gcc terminal.c utils/utils.c storage/storage.c users/users.c notices/notices.c auth/auth.c admin/admin.c student/student.c -o terminal.exe
```

Run:

```powershell
.\terminal.exe
```

### Why the commands are long

**`gcc gui.c -o gui.exe` on its own does not work.** The code is split across several files: `gui.c` and `terminal.c` only hold the screens and menus, and they call functions written in other files (for example `load_notices()` lives in `notices/notices.c`). GCC only compiles the files you list, so every `.c` file the program uses must be in the command. The `#include "....h"` lines are not enough: a `.h` file only *announces* a function, the real code is in the matching `.c` file.

If a file is missing, the build fails with `undefined reference to ...`, or with this GCC (MSYS2) just `collect2.exe: error: ld returned 5 exit status`.

| Part of the command | Needed? | What it does |
|---|---|---|
| `gcc` | yes | the C compiler |
| `gui.c` / `terminal.c` | yes | the file where the program starts (`WinMain()` / `main()`) |
| `utils/ storage/ users/ notices/` `.c` files | yes, both versions | shared code: helpers, CSV files, user accounts, notices |
| `auth/ admin/ student/` `.c` files | yes, terminal only | the terminal login and dashboard menus (the GUI draws its own screens) |
| `-o gui.exe` | no | names the program; without it GCC calls it `a.exe` |
| `-mwindows` | yes, GUI only | links the Windows drawing library the GUI uses, and stops a black console window from opening |

Optional extra flags: `-std=c11 -Wall -Wextra -Wpedantic` make GCC use the C11 standard and warn about suspicious code. They don't change whether it builds, but they help catch mistakes, for example:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic gui.c utils/utils.c storage/storage.c users/users.c notices/notices.c -o gui.exe -mwindows
```

### The rule: one starting file + every file it needs

Each `.exe` is built from:

1. **Exactly one starting file**, the one with `main()` or `WinMain()`.
2. **Every `.c` file whose functions it uses, directly or through other files.** For example, `terminal.c` calls `admin/admin.c`, and `admin/admin.c` in turn calls `notices/notices.c`, so both must be in the command.

```
gui.exe       = gui.c      + utils, storage, users, notices
terminal.exe  = terminal.c + utils, storage, users, notices + auth, admin, student
```

The shared folders go into both programs. `auth`, `admin` and `student` go only into the terminal version, because only `terminal.c` uses them.

**Why not just compile every `.c` file in the folder?**

- **Adding unused files to the GUI build works, but does nothing.** `gui.c` never calls `auth`, `admin` or `student`, so adding them only makes `gui.exe` bigger with code that never runs.
- **Compiling everything together (`gcc *.c */*.c`) breaks it.** That includes both starting files: `terminal.c` with `main()` and `gui.c` with `WinMain()`. A program can only start in one place, and with GCC on Windows `main()` wins, so the GUI never appears. You get the text menu instead. With `-mwindows` it is worse: there is no console either, so the program runs invisibly, waiting for input you can't see.

Both versions always use the `data` folder next to the `.exe`, creating it and the CSV headers if they are missing. An account or notice created in one version shows up in the other.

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
| `terminal.c` | Terminal version: text menus in the console |
| `storage/` | Creates the data folder and CSV files, reads and writes CSV fields |
| `users/` | Load, save, find, add, and delete user accounts |
| `notices/` | Load, save, add, update, and delete notices |
| `utils/` | Shared helpers (input, email check, timestamps) |
| `models/` | `User` and `Notice` structures |
| `auth/`, `admin/`, `student/` | Menus used only by the terminal version |
| `seed_data.py` | Fills the data files with demo records |

## Storage

`users.csv` stores `id,email,password,role,first_login`. `notices.csv` stores `id,title,description,created_at,updated_at`. Updates and deletions write a temporary CSV first and only replace the original after a successful write.

## Known limitations

Passwords are stored as plaintext to keep the CSV-based C exercise approachable. Plaintext passwords are unsafe and must never be used in production software. The app also uses fixed-size in-memory arrays (up to 500 users and 500 notices) and runs on Windows only.
