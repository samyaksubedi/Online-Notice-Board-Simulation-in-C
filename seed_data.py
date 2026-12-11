"""Fill data/users.csv and data/notices.csv with demo records for showcasing the app.

Safe to run more than once: the admin is created only if no admin exists, and
users/notices that are already present (same email / same title) are skipped.

Run it from the project folder with:
    python seed_data.py
"""

# A text in triple quotes at the very top of a file is a "docstring":
# a description of the file that Python keeps and tools can show.

# "import" loads modules (ready-made code) that come with Python.
import argparse  # reads options typed after the script name, e.g. --data-dir
import csv  # reads and writes CSV files, including values with commas and quotes
import os  # operating-system helpers; we use os.replace() to swap files safely
from datetime import datetime, timedelta  # dates/times, and amounts of time ("3 days")
from pathlib import Path  # Path objects make working with file paths easy

# Column names (the first line) of each CSV file. Square brackets [ ] make a list.
USER_HEADER = ["id", "email", "password", "role", "first_login"]
NOTICE_HEADER = ["id", "title", "description", "created_at", "updated_at"]

# A dictionary { key: value } stores values under names.
DEMO_ADMIN = {"email": "admin@college.edu", "password": "admin123"}

# A list of tuples. A tuple ( , , ) is like a list that cannot be changed.
# Each tuple is: (email, password, first_login).
# first_login = 1 makes the app force a password change on that student's first login.
DEMO_STUDENTS = [
    ("aarav.sharma@college.edu", "student123", 0),
    ("sita.karki@college.edu", "student123", 0),
    ("rohan.thapa@college.edu", "student123", 0),
    ("priya.gurung@college.edu", "student123", 0),
    ("new.student@college.edu", "welcome123", 1),
]

# Each tuple is: (title, description, created how many days ago, updated how many days ago or None).
# None is Python's "no value"; here it means "never edited".
# Two strings written next to each other inside ( ) are joined into one string.
DEMO_NOTICES = [
    (
        "Welcome to the New Semester",
        (
            "Classes for the new semester begin on Monday at 7:00 AM. "
            "Please check your routine on the notice board and arrive on time."
        ),
        30,
        None,
    ),
    (
        "Library Hours Extended",
        "The central library will remain open until 8:00 PM on weekdays during the exam preparation period.",
        25,
        20,
    ),
    (
        "Mid-Term Examination Schedule",
        (
            "Mid-term exams start next month. The detailed subject-wise schedule, room allocation "
            "and seat plan will be published one week before the exams."
        ),
        21,
        3,
    ),
    (
        "Sports Week Registration Open",
        (
            "Registrations for football, basketball, table tennis and chess are open. "
            "Submit your names to the sports coordinator by Friday."
        ),
        14,
        None,
    ),
    (
        "Holiday Notice",
        "The college will remain closed on Friday due to a public holiday. Regular classes resume on Sunday.",
        10,
        None,
    ),
    (
        "Assignment Submission Reminder",
        (
            "All pending lab reports and assignments must be submitted to the respective "
            "subject teachers before the end of this week."
        ),
        7,
        2,
    ),
    (
        "Guest Lecture: Careers in Software Engineering",
        # A string in 'single quotes' can contain "double quotes" directly.
        (
            'A guest lecture on "Careers in Software Engineering" will be held in the seminar hall '
            "on Wednesday at 11:00 AM. Attendance is compulsory for final-year students."
        ),
        5,
        None,
    ),
    (
        "Fee Payment Deadline",
        "Second-installment fees must be paid by the 25th of this month. A late fine will apply after the deadline.",
        2,
        None,
    ),
]


# "def" defines a function. The values in ( ) are its parameters (inputs).
def read_rows(path, header):
    """Return every data row of a CSV file as a list of lists (without the header line)."""
    if not path.exists():
        return []  # no file yet -> no rows

    # "with" opens the file and closes it automatically when the block ends.
    # newline="" is what the csv module expects; encoding="utf-8" handles any characters.
    with path.open(newline="", encoding="utf-8") as f:
        rows = list(csv.reader(f))  # each row becomes a list of strings

    # A "list comprehension" builds a new list in one line:
    #   [what_to_keep for item in list if condition]
    # rows[1:] means "every row except the first" (the header).
    # This keeps only rows that have at least one non-empty value.
    rows = [r for r in rows[1:] if r and any(cell.strip() for cell in r)]

    # Older users.csv files have no first_login column, so pad short rows with "0".
    # ["0"] * 2 makes ["0", "0"]; "+" joins two lists.
    # "A if condition else B" is Python's one-line if/else.
    return [r + ["0"] * (len(header) - len(r)) if len(r) < len(header) else r for r in rows]


def write_rows(path, header, rows):
    """Write the header and all rows to the CSV file, replacing it safely."""
    # Write to a temporary file first, so a crash half-way cannot damage the real file.
    tmp = path.with_suffix(".seedtmp")
    with tmp.open("w", newline="", encoding="utf-8") as f:
        # lineterminator="\n" ends lines the same way the C program does.
        writer = csv.writer(f, lineterminator="\n")
        writer.writerow(header)  # one row
        writer.writerows(rows)  # many rows
    os.replace(tmp, path)  # swap the finished temporary file into place


def next_id(rows):
    """Return the next free id: the biggest id in the first column + 1."""
    # .isdigit() is True if the text is only digits, so int() will not fail.
    ids = [int(r[0]) for r in rows if r[0].strip().isdigit()]
    # max(..., default=0) gives 0 when the list is empty.
    return max(ids, default=0) + 1


def seed_users(path):
    """Add the demo admin (only if no admin exists) and the demo students."""
    rows = read_rows(path, USER_HEADER)

    # A "set comprehension" { ... } builds a set: a collection with no duplicates
    # that is very fast at answering "is this in it?".
    emails = {r[1].strip().lower() for r in rows}
    added = []  # descriptions of what we add, printed at the end

    # any(...) is True if at least one row has the role "admin". r[3] is the 4th column.
    if any(r[3].strip() == "admin" for r in rows):
        print("Admin already exists - skipping admin creation.")
    else:
        rows.append([str(next_id(rows)), DEMO_ADMIN["email"], DEMO_ADMIN["password"], "admin", "0"])
        emails.add(DEMO_ADMIN["email"])
        # An f-string (f"...") replaces {expressions} with their values.
        added.append(f"admin    {DEMO_ADMIN['email']} / {DEMO_ADMIN['password']}")

    # "Unpacking": each tuple is split into the three variables email, password, first_login.
    for email, password, first_login in DEMO_STUDENTS:
        if email in emails:
            continue  # already there: skip to the next student
        rows.append([str(next_id(rows)), email, password, "student", str(first_login)])
        emails.add(email)
        note = "  (must change password on first login)" if first_login else ""
        added.append(f"student  {email} / {password}{note}")

    write_rows(path, USER_HEADER, rows)
    return added


def seed_notices(path):
    """Add the demo notices whose title is not on the board yet."""
    rows = read_rows(path, NOTICE_HEADER)
    titles = {r[1].strip().lower() for r in rows}
    now = datetime.now().replace(microsecond=0)  # the current time, without fractions of a second
    fmt = "%Y-%m-%d %H:%M:%S"  # the same date format the C program uses
    added = []

    for title, description, created_ago, updated_ago in DEMO_NOTICES:
        if title.lower() in titles:
            continue

        # timedelta is an amount of time. Subtracting it from "now" goes back in time.
        # % is the remainder after division; it just makes the hours/minutes look varied.
        created = now - timedelta(days=created_ago, hours=created_ago % 5, minutes=created_ago * 7 % 60)
        updated = created if updated_ago is None else now - timedelta(days=updated_ago, hours=1)

        # .strftime(fmt) turns a datetime into text such as "2026-12-07 09:27:29".
        rows.append([str(next_id(rows)), title, description, created.strftime(fmt), updated.strftime(fmt)])
        titles.add(title.lower())
        added.append(title)

    write_rows(path, NOTICE_HEADER, rows)
    return added


def main():
    # Describe the command-line options. "python seed_data.py --help" prints this help.
    parser = argparse.ArgumentParser(description="Add demo users and notices to the notice board data files.")
    parser.add_argument(
        "--data-dir",
        # __file__ is the path of this script; .resolve().parent is the folder it is in.
        # The "/" operator joins Path objects: folder / "data".
        default=Path(__file__).resolve().parent / "data",
        type=Path,
        help="folder containing users.csv and notices.csv (default: ./data next to this script)",
    )
    data_dir = parser.parse_args().data_dir
    # Create the folder if needed. exist_ok=True means "no error if it already exists".
    data_dir.mkdir(parents=True, exist_ok=True)

    users = seed_users(data_dir / "users.csv")
    notices = seed_notices(data_dir / "notices.csv")

    # Print a summary. "\n" starts a new line; len(list) is the number of items.
    print(f"\nUsers added: {len(users)}")
    for line in users:
        print("  " + line)
    print(f"Notices added: {len(notices)}")
    for title in notices:
        print("  " + title)
    if not users and not notices:
        print("Nothing new to add - demo data is already present.")


# __name__ is "__main__" only when this file is run directly (python seed_data.py),
# not when another file imports it. So main() runs only in the first case.
if __name__ == "__main__":
    main()
