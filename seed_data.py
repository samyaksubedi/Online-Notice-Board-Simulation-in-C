"""Fill data/users.csv and data/notices.csv with demo records for showcasing the app.

Safe to run more than once: the admin is created only if no admin exists, and
users/notices that are already present (same email / same title) are skipped.
"""

import argparse
import csv
import os
from datetime import datetime, timedelta
from pathlib import Path

USER_HEADER = ["id", "email", "password", "role", "first_login"]
NOTICE_HEADER = ["id", "title", "description", "created_at", "updated_at"]

DEMO_ADMIN = {"email": "admin@college.edu", "password": "admin123"}

# first_login = 1 makes the app force a password change on that student's first login.
DEMO_STUDENTS = [
    ("aarav.sharma@college.edu", "student123", 0),
    ("sita.karki@college.edu", "student123", 0),
    ("rohan.thapa@college.edu", "student123", 0),
    ("priya.gurung@college.edu", "student123", 0),
    ("new.student@college.edu", "welcome123", 1),
]

# (title, description, days ago created, days ago updated or None)
DEMO_NOTICES = [
    ("Welcome to the New Semester",
     "Classes for the new semester begin on Monday at 7:00 AM. Please check your routine on the notice board and arrive on time.",
     30, None),
    ("Library Hours Extended",
     "The central library will remain open until 8:00 PM on weekdays during the exam preparation period.",
     25, 20),
    ("Mid-Term Examination Schedule",
     "Mid-term exams start next month. The detailed subject-wise schedule, room allocation and seat plan will be published one week before the exams.",
     21, 3),
    ("Sports Week Registration Open",
     "Registrations for football, basketball, table tennis and chess are open. Submit your names to the sports coordinator by Friday.",
     14, None),
    ("Holiday Notice",
     "The college will remain closed on Friday due to a public holiday. Regular classes resume on Sunday.",
     10, None),
    ("Assignment Submission Reminder",
     "All pending lab reports and assignments must be submitted to the respective subject teachers before the end of this week.",
     7, 2),
    ("Guest Lecture: Careers in Software Engineering",
     "A guest lecture on \"Careers in Software Engineering\" will be held in the seminar hall on Wednesday at 11:00 AM. Attendance is compulsory for final-year students.",
     5, None),
    ("Fee Payment Deadline",
     "Second-installment fees must be paid by the 25th of this month. A late fine will apply after the deadline.",
     2, None),
]


def read_rows(path, header):
    if not path.exists():
        return []
    with path.open(newline="", encoding="utf-8") as f:
        rows = list(csv.reader(f))
    rows = [r for r in rows[1:] if r and any(cell.strip() for cell in r)]
    # Older users.csv files have no first_login column.
    return [r + ["0"] * (len(header) - len(r)) if len(r) < len(header) else r for r in rows]


def write_rows(path, header, rows):
    tmp = path.with_suffix(".seedtmp")
    with tmp.open("w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f, lineterminator="\n")
        writer.writerow(header)
        writer.writerows(rows)
    os.replace(tmp, path)


def next_id(rows):
    ids = [int(r[0]) for r in rows if r[0].strip().isdigit()]
    return max(ids, default=0) + 1


def seed_users(path):
    rows = read_rows(path, USER_HEADER)
    emails = {r[1].strip().lower() for r in rows}
    added = []

    if any(r[3].strip() == "admin" for r in rows):
        print("Admin already exists - skipping admin creation.")
    else:
        rows.append([str(next_id(rows)), DEMO_ADMIN["email"], DEMO_ADMIN["password"], "admin", "0"])
        emails.add(DEMO_ADMIN["email"])
        added.append(f"admin    {DEMO_ADMIN['email']} / {DEMO_ADMIN['password']}")

    for email, password, first_login in DEMO_STUDENTS:
        if email in emails:
            continue
        rows.append([str(next_id(rows)), email, password, "student", str(first_login)])
        emails.add(email)
        note = "  (must change password on first login)" if first_login else ""
        added.append(f"student  {email} / {password}{note}")

    write_rows(path, USER_HEADER, rows)
    return added


def seed_notices(path):
    rows = read_rows(path, NOTICE_HEADER)
    titles = {r[1].strip().lower() for r in rows}
    now = datetime.now().replace(microsecond=0)
    added = []

    for title, description, created_ago, updated_ago in DEMO_NOTICES:
        if title.lower() in titles:
            continue
        created = now - timedelta(days=created_ago, hours=created_ago % 5, minutes=created_ago * 7 % 60)
        updated = created if updated_ago is None else now - timedelta(days=updated_ago, hours=1)
        fmt = "%Y-%m-%d %H:%M:%S"
        rows.append([str(next_id(rows)), title, description, created.strftime(fmt), updated.strftime(fmt)])
        titles.add(title.lower())
        added.append(title)

    write_rows(path, NOTICE_HEADER, rows)
    return added


def main():
    parser = argparse.ArgumentParser(description="Add demo users and notices to the notice board data files.")
    parser.add_argument("--data-dir", default=Path(__file__).resolve().parent / "data", type=Path,
                        help="folder containing users.csv and notices.csv (default: ./data next to this script)")
    data_dir = parser.parse_args().data_dir
    data_dir.mkdir(parents=True, exist_ok=True)

    users = seed_users(data_dir / "users.csv")
    notices = seed_notices(data_dir / "notices.csv")

    print(f"\nUsers added: {len(users)}")
    for line in users:
        print("  " + line)
    print(f"Notices added: {len(notices)}")
    for title in notices:
        print("  " + title)
    if not users and not notices:
        print("Nothing new to add - demo data is already present.")


if __name__ == "__main__":
    main()
