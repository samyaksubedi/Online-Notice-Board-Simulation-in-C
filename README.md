# College Notice Board Simulation

A C11 command-line simulation of an online college notice board. It uses only CSV files for persistent storage and is designed as an academic project demonstrating structures, modular programming, file handling, CSV escaping, authentication, and role-based access control.

## Features

- First-run creation of the single administrator account.
- Admin and student login with role-specific dashboards.
- Admin notice creation, viewing, updating, deletion, and date sorting.
- Admin student creation, viewing, and deletion.
- Student read-only notice access, sorting, and personal password changes.
- CSV persistence in `data/users.csv` and `data/notices.csv`.
- Quoted CSV fields support commas and double quotes in notice text.

## Build and run

From the project folder, compile with GCC:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -o notice_board terminal.c utils/utils.c storage/storage.c users/users.c notices/notices.c auth/auth.c admin/admin.c student/student.c
```

Or run `make` when GNU Make is available. Then start the program:

```powershell
.\notice_board.exe
```

On first launch, the application creates the `data` directory and CSV headers, then asks for the initial admin account. The admin can then create student accounts.

## Storage

`users.csv` stores `id,email,password,role`. `notices.csv` stores `id,title,description,created_at,updated_at`. Updates and deletions write a temporary CSV first and only replace the original after a successful write.

## Example workflow

1. Create the initial admin account.
2. Log in as admin and add a student from **Manage Students**.
3. Create a notice from **Manage Notices**.
4. Log out and sign in as the student to view or sort notices.

## Known limitations

This intentionally stores passwords as plaintext to keep the CSV-based C exercise approachable. Plaintext passwords are unsafe and must never be used in production software. The application also uses fixed-size in-memory arrays (up to 500 users and notices).
