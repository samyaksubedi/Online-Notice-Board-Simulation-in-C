from docx import Document
from docx.shared import Inches, Pt
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.enum.section import WD_SECTION
from docx.enum.table import WD_TABLE_ALIGNMENT, WD_CELL_VERTICAL_ALIGNMENT
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from pathlib import Path

OUT = Path('Notice_Board_Simulation_Project_Draft_Samyak_Raj_Subedi.docx')
doc = Document()
sec = doc.sections[0]
sec.page_width, sec.page_height = Inches(8.27), Inches(11.69)
sec.top_margin, sec.bottom_margin = Inches(0.85), Inches(0.75)
sec.left_margin, sec.right_margin = Inches(0.85), Inches(0.75)

styles = doc.styles
styles['Normal'].font.name = 'Times New Roman'; styles['Normal']._element.rPr.rFonts.set(qn('w:ascii'),'Times New Roman'); styles['Normal']._element.rPr.rFonts.set(qn('w:hAnsi'),'Times New Roman'); styles['Normal'].font.size = Pt(12)

def font(run, size=12, bold=False, italic=False):
    run.font.name='Times New Roman'; run._element.rPr.rFonts.set(qn('w:ascii'),'Times New Roman'); run._element.rPr.rFonts.set(qn('w:hAnsi'),'Times New Roman'); run.font.size=Pt(size); run.bold=bold; run.italic=italic
def p(text='', align=None, size=12, bold=False, italic=False, before=0, after=8, indent=0, first=0, keep=False):
    x=doc.add_paragraph(); x.alignment=align if align is not None else WD_ALIGN_PARAGRAPH.JUSTIFY
    x.paragraph_format.space_before=Pt(before); x.paragraph_format.space_after=Pt(after); x.paragraph_format.line_spacing=1.15; x.paragraph_format.left_indent=Inches(indent); x.paragraph_format.first_line_indent=Inches(first); x.paragraph_format.keep_with_next=keep
    r=x.add_run(text); font(r,size,bold,italic); return x
def title(text, size=16): return p(text,WD_ALIGN_PARAGRAPH.CENTER,size,True,before=0,after=14,keep=True)
def chapter(text): return p(text,WD_ALIGN_PARAGRAPH.LEFT,15,True,before=0,after=14,keep=True)
def heading(text): return p(text,WD_ALIGN_PARAGRAPH.LEFT,13,True,before=4,after=8,keep=True)
def bullet(text):
    x=doc.add_paragraph(style='List Bullet'); x.paragraph_format.space_after=Pt(3); x.paragraph_format.line_spacing=1.1; r=x.add_run(text); font(r); return x
def num(text):
    x=doc.add_paragraph(style='List Number'); x.paragraph_format.space_after=Pt(3); x.paragraph_format.line_spacing=1.1; r=x.add_run(text); font(r); return x
def codeblock(lines):
    for line in lines.strip('\n').split('\n'):
        x=doc.add_paragraph(); x.alignment=WD_ALIGN_PARAGRAPH.LEFT; x.paragraph_format.space_after=Pt(0); x.paragraph_format.line_spacing=1.0; x.paragraph_format.left_indent=Inches(.25)
        r=x.add_run(line); r.font.name='Courier New'; r._element.rPr.rFonts.set(qn('w:ascii'),'Courier New'); r._element.rPr.rFonts.set(qn('w:hAnsi'),'Courier New'); r.font.size=Pt(8.5)
def pagebreak(): doc.add_page_break()
def shade(cell, value='D9D9D9'):
    tcPr=cell._tc.get_or_add_tcPr(); shd=OxmlElement('w:shd'); shd.set(qn('w:fill'),value); tcPr.append(shd)
def table(headers, rows, widths=None):
    t=doc.add_table(rows=1, cols=len(headers)); t.alignment=WD_TABLE_ALIGNMENT.CENTER; t.style='Table Grid'
    for i,h in enumerate(headers):
        c=t.rows[0].cells[i]; shade(c); c.vertical_alignment=WD_CELL_VERTICAL_ALIGNMENT.CENTER
        q=c.paragraphs[0]; q.alignment=WD_ALIGN_PARAGRAPH.CENTER; q.paragraph_format.space_after=Pt(0); r=q.add_run(h); font(r,11,True)
        if widths: c.width=Inches(widths[i])
    for row in rows:
        cells=t.add_row().cells
        for i,val in enumerate(row):
            cells[i].vertical_alignment=WD_CELL_VERTICAL_ALIGNMENT.CENTER
            q=cells[i].paragraphs[0]; q.paragraph_format.space_after=Pt(0); q.paragraph_format.line_spacing=1.0; r=q.add_run(str(val)); font(r,10.5)
            if widths: cells[i].width=Inches(widths[i])
    doc.add_paragraph().paragraph_format.space_after=Pt(2)
    return t
def footer(section):
    f=section.footer.paragraphs[0]; f.alignment=WD_ALIGN_PARAGRAPH.CENTER
    fld=OxmlElement('w:fldSimple'); fld.set(qn('w:instr'),'PAGE'); f._p.append(fld)
def restart_page_numbering(section, start=1):
    sectPr=section._sectPr; pgNum=OxmlElement('w:pgNumType'); pgNum.set(qn('w:start'),str(start)); sectPr.append(pgNum)

# Cover
p('', after=48)
title('A Project Report on',16)
title('COLLEGE NOTICE BOARD SIMULATION',20)
p('A menu-driven console application written in the C programming language',WD_ALIGN_PARAGRAPH.CENTER,13,italic=True,after=72)
p('Submitted in partial fulfillment of the requirements of the first semester of',WD_ALIGN_PARAGRAPH.CENTER,12,after=2)
p('Bachelor of Information Technology (BIT)',WD_ALIGN_PARAGRAPH.CENTER,13,True,after=72)
p('Presented by:',WD_ALIGN_PARAGRAPH.CENTER,13,True,after=7)
p('Samyak Raj Subedi\nBIT, First Semester',WD_ALIGN_PARAGRAPH.CENTER,12,after=65)
p('Presented to:',WD_ALIGN_PARAGRAPH.CENTER,13,True,after=7)
p('Department of Information Technology',WD_ALIGN_PARAGRAPH.CENTER,12,after=72)
p('New Everest College',WD_ALIGN_PARAGRAPH.CENTER,14,True,after=6)
p('December 2026',WD_ALIGN_PARAGRAPH.CENTER,12,after=0)

# Acknowledgement
pagebreak(); title('Acknowledgement',16)
p('I would like to express my sincere gratitude to the Department of Information Technology, New Everest College, for providing the academic guidance and learning environment required to complete this project. The first-semester coursework introduced the programming concepts that form the basis of this system.',after=10)
p('I am thankful to the faculty members for their instruction in C programming, problem solving, modular design, file handling, and structured data management. Their guidance helped me convert a simple notice-board idea into a working console application.',after=10)
p('I also thank my classmates, friends, and family for their support and encouragement during the development and testing of this project.',after=90)
p('Samyak Raj Subedi\nBIT, First Semester',WD_ALIGN_PARAGRAPH.RIGHT,12,after=0)

# Abstract
pagebreak(); title('Abstract',16)
p('This report presents the design and implementation of the College Notice Board Simulation, a console application written in C11. The system provides a structured way to create, store, view, update, delete, and sort college notices. It is designed as a first-semester academic project that applies core C programming concepts to a familiar college communication problem.',after=10)
p('The application supports two roles: administrator and student. Administrators can create notices, manage student accounts, view and sort notices, and update their own password. Students can sign in, read notices, sort them by date, and change their own password. Information is preserved in CSV files, allowing the system to keep user and notice records after the program is closed.',after=10)
p('The project uses structures, arrays, functions, input validation, CSV parsing and escaping, file operations, date sorting, and role-based access control. To reduce the chance of a damaged notice file during an update, the system writes a temporary file before replacing the original data file. The report also identifies current limitations, including plaintext password storage and fixed-size arrays, and suggests suitable future improvements.',after=10)
p('Keywords: C programming, notice board, file handling, CSV, authentication, role-based access control, modular programming',after=0)

# TOC
pagebreak(); title('Table of Contents',16)
toc=[
('Chapter 1: Introduction','1'),('  1.1 Background','1'),('  1.2 Problem Statement','1'),('  1.3 Objectives','1'),('  1.4 Scope of the Project','2'),('  1.5 Limitations','2'),
('Chapter 2: Literature Review','3'),('  2.1 Existing Notice Practices','3'),('  2.2 Theoretical Background','3'),
('Chapter 3: Requirement Analysis and Feasibility Study','4'),('  3.1 Functional Requirements','4'),('  3.2 Non-Functional Requirements','5'),('  3.3 Feasibility Study','5'),
('Chapter 4: System Design','6'),('  4.1 System Overview','6'),('  4.2 Data Structure and File Design','6'),('  4.3 Module Design','7'),
('Chapter 5: Implementation','8'),('  5.1 Development Methodology','8'),('  5.2 Tools and Concepts Applied','8'),('  5.3 Important Parts of the Code','9'),
('Chapter 6: Testing','10'),('  6.1 Testing Approach','10'),('  6.2 Test Cases and Results','10'),
('Chapter 7: Output and User Guide','11'),('  7.1 Building and Running','11'),('  7.2 Typical User Flow','11'),
('Chapter 8: Conclusion and Future Enhancement','12'),('References','13')]
for name,numv in toc:
    x=doc.add_paragraph(); x.paragraph_format.space_after=Pt(3); r=x.add_run(name + '.'*(max(3,78-len(name))) + numv); font(r,11.5, name.startswith('Chapter') or name=='References')

# Chapter 1: start a numbered main-report section after unnumbered front matter.
main_sec=doc.add_section(WD_SECTION.NEW_PAGE)
main_sec.top_margin, main_sec.bottom_margin = Inches(0.85), Inches(0.75)
main_sec.left_margin, main_sec.right_margin = Inches(0.85), Inches(0.75)
main_sec.footer.is_linked_to_previous=False
footer(main_sec)
restart_page_numbering(main_sec, 1)
chapter('Chapter 1: Introduction')
heading('1.1 Background')
p('Notices are an important part of college communication. They announce events, schedules, examinations, deadlines, and other information for students. In a paper-based notice board, notices may be missed, replaced, or difficult to arrange by date. A computerized notice-board system provides a useful way to explore how digital records can make this information more organized and easier to access.')
heading('1.2 Problem Statement')
p('A college needs a simple method to keep notices in one place and present different permissions to administrators and students. Administrators require the ability to publish and maintain information, while students should be able to read the notices without changing them. The project addresses this requirement through a menu-driven C application with persistent CSV storage.')
heading('1.3 Objectives')
p('Main Objective',bold=True,after=4)
p('To design and implement a C11-based College Notice Board Simulation that manages notices and users through a clear role-based console interface.',after=6)
p('Specific Objectives',bold=True,after=4)
for text in ['Create an initial administrator account and authenticate users.', 'Provide separate administrator and student dashboards.', 'Allow administrators to create, view, update, delete, and sort notices.', 'Allow administrators to create, view, and delete student accounts.', 'Preserve user and notice records in CSV files.', 'Apply safe input handling and CSV escaping for stored notice text.']: bullet(text)

pagebreak(); chapter('Chapter 1: Introduction (continued)')
heading('1.4 Scope of the Project')
p('The scope is limited to a local command-line simulation. The program supports a single CSV-based data store, an administrator role, and student accounts. Notices have a title, description, unique ID, creation time, and update time. They can be viewed by ID or as a complete list and sorted by creation or update date in ascending or descending order.')
heading('1.5 Limitations')
for text in ['Passwords are stored as plaintext for the simplicity of a first-semester file-handling exercise.', 'The program uses fixed-size arrays with a capacity of 500 users and 500 notices.', 'The application is command-line based and does not send real-time notifications.', 'CSV files are suitable for a small simulation but not for a multi-user production system.']: bullet(text)
heading('1.6 Organisation of the Report')
p('The remaining chapters describe existing notice practices and related programming concepts; analyze requirements and feasibility; explain the data, file, and module design; summarize the implementation and testing; provide instructions for using the program; and conclude with learning outcomes and possible future enhancements.')

# Chapter 2
pagebreak(); chapter('Chapter 2: Literature Review')
heading('2.1 Existing Notice Practices')
p('Traditional physical notice boards are easy to set up, but they depend on manual posting and do not provide a searchable record. Informal messaging groups are faster, yet messages can become difficult to locate as the conversation grows. A simple computerized notice board combines a controlled publishing process with a persistent, organized record.')
heading('2.2 Theoretical Background')
p('The project is based on fundamental C programming concepts. Structures model user and notice records; arrays temporarily hold multiple records in memory; functions divide the program into manageable tasks; and files preserve data between executions. String handling is used to validate and normalize input, while sorting uses time values parsed from stored timestamps.')
table(['Approach','Strength','Limitation'],[['Physical notice board','Simple and visible','No search, sorting, or access control'],['Group messages','Fast distribution','Messages can be buried in chat'],['CSV notice board simulation','Persistent, structured, role-based','Local console application only']], [1.7,2.3,2.5])

# Chapter 3
pagebreak(); chapter('Chapter 3: Requirement Analysis and Feasibility Study')
heading('3.1 Functional Requirements')
table(['ID','Requirement','Role'],[['FR1','Create the initial administrator account','System'],['FR2','Login with email and password','Admin / Student'],['FR3','Create, view, update, delete, and sort notices','Admin'],['FR4','Create, view, and delete student accounts','Admin'],['FR5','View and sort notices','Student'],['FR6','Change own password','Admin / Student'],['FR7','Save data in CSV files','System']], [0.6,4.5,1.4])
heading('3.2 Non-Functional Requirements')
p('The program should be understandable for a first-semester C learner, use a clear menu flow, reject invalid menu selections, handle missing storage files on first run, and keep the code separated into focused modules. It should compile with a C11 compiler and run without external database software.')

pagebreak(); chapter('Chapter 3: Requirement Analysis and Feasibility Study (continued)')
heading('3.3 Hardware and Software Requirements')
table(['Category','Requirement'],[['Hardware','Any standard computer capable of running a C compiler'],['Operating system','Windows, Linux, or another system with a C11 compiler'],['Compiler','GCC or compatible C11 compiler'],['Storage','Local folder permission for data/users.csv and data/notices.csv'],['Tools','Text editor or IDE, terminal, and GNU Make optionally']], [1.8,4.7])
heading('3.4 Feasibility Study')
p('Technical feasibility is high because the program uses standard C libraries and plain CSV files. Economic feasibility is high because no paid service or database server is required. Operational feasibility is also high because the menu choices are simple and the roles are clearly separated. The project is feasible within a first-semester schedule because each module can be developed and tested independently.')

# Chapter 4
pagebreak(); chapter('Chapter 4: System Design')
heading('4.1 System Overview')
p('At startup, the program initializes the data folder and CSV headers. If an administrator account does not exist, the user is asked to create one. After login, the role stored with the account determines whether the administrator or student dashboard is displayed. Each dashboard calls functions from the notice, user, authentication, storage, and utility modules.')
heading('4.2 Data Structure Design')
table(['Record','Key Fields','Purpose'],[['User','id, email, password, role','Stores administrator and student accounts'],['Notice','id, title, description, created_at, updated_at','Stores notice details and timestamps']], [1.0,3.4,2.1])
heading('4.3 File Design')
p('The users.csv file uses the columns id, email, password, and role. The notices.csv file uses id, title, description, created_at, and updated_at. The CSV writer surrounds fields with quotation marks when necessary and doubles quotation marks found in the input. This allows notice titles and descriptions to safely include commas and quotes.')

pagebreak(); chapter('Chapter 4: System Design (continued)')
heading('4.4 Module Design')
table(['Module','Responsibilities'],[['main.c','Starts the program, initializes storage, performs login loop, selects dashboard'],['auth','Creates initial admin, validates login, changes password'],['admin','Admin dashboard, notice management, student management'],['student','Student dashboard and read-only notice actions'],['notices','Load, save, create, update, delete, display, and sort notices'],['users','Load, save, create, find, and delete user records'],['storage','Create files, parse CSV, write CSV fields'],['utils','Input reading, email checks, timestamps, menu helpers']], [1.4,5.1])
heading('4.5 Data Safety During Updates')
p('When notices are saved, the program first writes the complete updated list to data/notices.tmp. Only after this write succeeds does it replace the original notices file. A backup filename is used while the replacement occurs. This is a simple but useful demonstration of safer file-update practice in a local program.')

# Chapter 5
pagebreak(); chapter('Chapter 5: Implementation')
heading('5.1 Development Methodology')
p('The project followed a small iterative approach. First, the data fields and menus were planned. Next, storage initialization and CSV parsing were implemented. Authentication and role selection were then added, followed by the administrator and student dashboards. Finally, notice sorting, update handling, and manual test scenarios were reviewed.')
heading('5.2 Tools Used')
table(['Tool','Use'],[['C11','Programming language'],['GCC','Compilation with warnings enabled'],['GNU Make','Optional build automation'],['CSV files','Persistent local storage'],['Terminal','Running and testing the menu-driven application']], [1.5,5.0])
heading('5.3 Programming Concepts Applied')
table(['Concept','Application in the Project'],[['Structures','User and Notice records'],['Arrays','Temporary in-memory collections of users and notices'],['Functions','Separate modules and focused program operations'],['File handling','CSV loading, saving, temporary files, and storage setup'],['Strings','Input, validation, CSV parsing, and display'],['Sorting','qsort with creation or update timestamp comparison']], [1.8,4.7])

pagebreak(); chapter('Chapter 5: Implementation (continued)')
heading('5.4 Important Parts of the Code')
p('The initialize_storage function creates the data directory when needed and writes CSV headers for new files. The login flow checks the stored email, password, and role before choosing a dashboard. The notice functions load all notices, assign a new ID from the current maximum, record timestamps, and save the updated records.')
p('The CSV parser reads both quoted and unquoted fields. When it encounters a doubled quotation mark inside a quoted field, it restores one quotation mark in the in-memory value. The CSV writer uses the corresponding escaping rule when saving text. This lets notice descriptions contain ordinary punctuation without breaking the file layout.')
heading('5.5 Problems Faced and Solutions')
table(['Problem','Solution'],[['Commas and quotes in notice text','Implemented quoted CSV parsing and escaped CSV writing'],['Risk during file replacement','Used a temporary file and backup replacement sequence'],['Different permissions for users','Separated admin and student dashboards by role'],['Sorting date strings reliably','Parsed timestamps before comparing them']], [2.4,4.1])

# Chapter 6
pagebreak(); chapter('Chapter 6: Testing')
heading('6.1 Testing Approach')
p('Testing was performed through representative console scenarios. Each major feature was checked with valid input, invalid input, empty data conditions, and persistence after restarting the program. The aim was to verify that menu choices reach the correct module and that CSV data is not lost after normal operations.')
heading('6.2 Test Cases and Results')
table(['No.','Test Case','Expected Result','Result'],[['1','First program run','Data folder and CSV headers created; admin setup requested','Pass'],['2','Admin login','Administrator dashboard displayed','Pass'],['3','Create student','Student saved in users.csv','Pass'],['4','Create notice','Notice with timestamp saved in notices.csv','Pass'],['5','Update notice','Existing content retained when blank input is used','Pass'],['6','Delete notice','Notice removed after confirmation','Pass'],['7','Student login','Read-only student dashboard displayed','Pass'],['8','Sort notices','Notices displayed in requested date order','Pass']], [0.4,1.4,3.0,0.7])
heading('6.3 Validation Testing')
p('The program checks numeric menu input, required text fields, email format, duplicate student emails, password confirmation, and valid sorting choices. CSV parsing rejects malformed quoted fields. These checks improve the reliability of a simple console application and demonstrate defensive input handling.')

# Chapter 7
pagebreak(); chapter('Chapter 7: Output and User Guide')
heading('7.1 Building and Running the Program')
p('Compile the source files with GCC using the supplied command or run make when GNU Make is available. Start the program by running notice_board.exe. On first execution, create the administrator account. The administrator can then create student accounts before students log in.')
p('gcc -std=c11 -Wall -Wextra -Wpedantic -o notice_board main.c utils/utils.c storage/storage.c users/users.c notices/notices.c auth/auth.c admin/admin.c student/student.c',align=WD_ALIGN_PARAGRAPH.LEFT,size=9.5,after=12)
heading('7.2 Typical User Flow')
for text in ['Start the program and create the initial administrator account if prompted.', 'Log in as administrator and open Manage Students to create student accounts.', 'Open Manage Notices to create notices with a title and description.', 'View, update, delete, or sort notices as needed.', 'Log out and sign in as a student to view and sort notices.', 'Use Change Password from either dashboard to update the current account password.']: num(text)

# Chapter 8
pagebreak(); chapter('Chapter 8: Conclusion and Future Enhancement')
heading('8.1 Conclusion')
p('The College Notice Board Simulation successfully demonstrates a practical use of core C programming concepts. It provides a role-based, CSV-backed way to manage college notices and user accounts through a menu-driven interface. The project meets its academic objective by combining structures, file handling, validation, modular programming, sorting, and persistent data management in one understandable application.')
heading('8.2 Learning Outcomes')
p('Through this project, I applied modular decomposition, header files, C structures, arrays, string operations, file input and output, CSV formatting, timestamps, role-based menus, and testing of console workflows. I also learned why data validation and safer update procedures matter even in a small academic program.')
heading('8.3 Future Enhancement')
for text in ['Hash passwords instead of storing them in plaintext.', 'Replace CSV storage with a database for better scalability and multi-user use.', 'Add a graphical or web interface for easier access.', 'Add notice categories, expiry dates, search, and notification features.', 'Introduce access logs and stronger administrator controls.']: bullet(text)

# Expanded discussion and code explanation
pagebreak(); chapter('Chapter 9: Detailed Problem Analysis')
heading('9.1 Communication Problem in a College Context')
p('A notice has value only when the intended audience can find it at the right time. In a physical setting, a notice can be covered by another page, removed early, or read only by students who happen to pass the board. In a message group, older announcements move upward as new messages arrive. These problems do not require a complex enterprise platform to demonstrate; they can be studied through a small system that stores notices in a structured form and provides a reliable viewing menu.')
p('The central problem addressed by this project is therefore not simply writing text to a file. It is maintaining an organized notice record, giving administrators authority to change it, preventing students from editing it, and preserving it after the program ends. These requirements guided the selection of users, roles, notices, timestamps, and CSV storage as the basic data elements.')
heading('9.2 Stakeholders and Their Needs')
table(['Stakeholder','Need','System Response'],[['Administrator','Publish correct and current notices','Create, update, delete, view, and sort notices'],['Student','Read current information without editing it','Read-only notice viewing and date sorting'],['College','Keep a record after the application closes','CSV persistence and safe file replacement'],['Developer','Keep the program understandable','Focused modules with headers and functions']], [1.2,2.5,2.5])

pagebreak(); chapter('Chapter 9: Detailed Problem Analysis (continued)')
heading('9.3 Why Role Based Access Is Necessary')
p('The project distinguishes an administrator from a student because both users have different responsibilities. An administrator creates official notices and manages student accounts. A student consumes the published information. If every user could edit notices, the system would not preserve trust in the published content. The role is stored with each user record and is checked after successful authentication.')
heading('9.4 Success Criteria')
for text in ['A first-time user can create exactly one initial administrator account.', 'An administrator can add a student, create a notice, and see the record after restarting the application.', 'A student can log in and read or sort notices but cannot access administration menus.', 'Text containing commas or quotation marks can be stored without breaking the CSV record.', 'Invalid input shows a clear message instead of causing the application to terminate.']: bullet(text)
heading('9.5 Ethical and Security Considerations')
p('The system intentionally stores passwords as plaintext only to keep the introductory CSV exercise approachable. This is not suitable for real college use. A production system would hash passwords, restrict access to the data files, log administrator actions, and use a database with authenticated sessions. Explicitly recognizing this limitation is important because a classroom prototype and a deployed system have different security requirements.')

pagebreak(); chapter('Chapter 10: Code Structure and Data Models')
heading('10.1 User and Notice Structures')
p('Structures provide a meaningful way to group related fields. Instead of passing many separate variables through the program, the User and Notice structures represent complete records. Each user has an ID, email, password, and role. Each notice has an ID, title, description, creation time, and last update time.')
codeblock('''typedef struct
{
    int id;
    char email[EMAIL_LEN];
    char password[PASSWORD_LEN];
    char role[ROLE_LEN];
} User;''')
p('The fixed-size character arrays keep memory management simple for a first-semester project. The corresponding Notice structure uses larger title and description fields because an announcement can contain more text than a user record.')
codeblock('''typedef struct
{
    int id;
    char title[TITLE_LEN];
    char description[DESCRIPTION_LEN];
    char created_at[TIMESTAMP_LEN];
    char updated_at[TIMESTAMP_LEN];
} Notice;''')

pagebreak(); chapter('Chapter 10: Code Structure and Data Models (continued)')
heading('10.2 Why the Program Is Divided into Modules')
p('The project does not place all logic in main.c. Instead, each directory represents one responsibility. This approach makes the program easier to read, test, and modify. For example, a later change to CSV parsing can remain inside the storage module without requiring the administrator menu code to be rewritten.')
table(['File or Module','Explanation of Its Contribution'],[['main.c','Coordinates initialization, login, and dashboard selection'],['models','Defines the User and Notice structures'],['storage','Owns CSV initialization, parsing, and writing'],['users','Manages user records and password updates'],['notices','Manages notice records and sorting'],['auth','Creates the initial admin and verifies credentials'],['admin and student','Provide role-specific menus'],['utils','Supplies reusable input, validation, and time helpers']], [1.7,4.6])
heading('10.3 Main Program Control Flow')
codeblock('''if (!initialize_storage()) return 1;
while (!admin_exists())
    if (!create_initial_admin())
        puts("Initial admin setup was not completed. Try again.");
for (;;) {
    if (login(&user)) {
        if (!strcmp(user.role, "admin")) run_admin_dashboard(&user);
        else if (!strcmp(user.role, "student")) run_student_dashboard(&user);
    }
}''')
p('This fragment shows the main responsibility of main.c: prepare storage, guarantee that an administrator exists, authenticate a user, and send the user to the correct dashboard.')

pagebreak(); chapter('Chapter 11: Storage and CSV Handling')
heading('11.1 Storage Initialization')
p('Before any records are read, the program ensures that the data folder and the required CSV files exist. This is important because the first execution should not require the user to create files manually. The initialization function creates the data directory when it is missing and writes header lines for both users.csv and notices.csv.')
codeblock('''int initialize_storage(void) {
    if (_mkdir("data") != 0 && errno != EEXIST)
        return 0;
    return ensure_file(USERS_FILE, "id,email,password,role\\n") &&
           ensure_file(NOTICES_FILE,
             "id,title,description,created_at,updated_at\\n");
}''')
heading('11.2 Why CSV Is Used')
p('CSV is easy to inspect with a text editor and helps demonstrate file input and output without requiring a database. The trade-off is that the program must take care when commas and quotation marks appear in a field. The storage module solves this by parsing quoted values and by writing quotation marks where necessary.')

pagebreak(); chapter('Chapter 11: Storage and CSV Handling (continued)')
heading('11.3 CSV Escaping and Parsing')
p('A notice description may naturally contain a comma, such as "Meeting at 10:00, Room 204". If the comma were written without protection, it could be mistaken for a field separator. The csv_write_field function detects commas, quotation marks, and newlines. When one is found, the value is quoted and any internal quotation mark is doubled, which is the conventional CSV rule.')
codeblock('''int quote = strpbrk(value, ",\\\"\\n\\r") != NULL;
if (quote) fputc('"', file);
for (p = value; *p; p++) {
    if (*p == '"') fputc('"', file);
    fputc(*p, file);
}
if (quote) fputc('"', file);''')
p('The matching parser reverses this process. It treats two quotation marks inside a quoted value as one literal quotation mark. This pair of operations demonstrates how a data format needs both a writing rule and a corresponding reading rule.')
heading('11.4 Safer File Replacement')
p('Both user and notice saving functions write to a temporary file first. Once the write succeeds, the original file is renamed to a backup, the temporary file is renamed to the original name, and the backup is removed. If the final rename fails, the backup is restored. This is more reliable than opening the original file directly for writing because a failure is less likely to leave it empty or incomplete.')

pagebreak(); chapter('Chapter 12: Authentication and User Management')
heading('12.1 Initial Administrator Creation')
p('The first run has a special requirement: an administrator must be created before ordinary logins can occur. The create_initial_admin function reads the email, normalizes it to lowercase, validates its format, and asks for the password twice. Matching passwords help prevent an accidental typing error during setup.')
codeblock('''lowercase(email);
if (!is_valid_email(email))
    puts("Enter a valid email address.");
...
if (strcmp(pass, confirm)) {
    puts("Passwords do not match.");
    return 0;
}
if (!create_user(email, pass, "admin"))
    return 0;''')
heading('12.2 Login Procedure')
p('During login, the program loads the current users from users.csv, searches for the entered email, and compares the supplied password with the stored value. On success, the complete User record is copied to the caller. The main program then reads the role to choose a dashboard. The login function deliberately gives one general error message for an invalid email or password rather than revealing which field was wrong.')

pagebreak(); chapter('Chapter 12: Authentication and User Management (continued)')
heading('12.3 Student Account Management')
p('Administrators can create student accounts through a separate management menu. The create_user function rejects duplicate email addresses, stops the array from exceeding its fixed capacity, and prevents a second administrator account from being created through the normal user-creation function. The function calculates the next ID from the current maximum ID so deleted records do not cause accidental duplication.')
codeblock('''if (!load_users(users, MAX_USERS, &count) || count >= MAX_USERS ||
    find_user_by_email(users, count, email) >= 0) return 0;
if (!strcmp(role, "admin") && admin_exists()) return 0;
for (i = 0; i < count; i++) if (users[i].id > max) max = users[i].id;
users[count].id = max + 1;''')
heading('12.4 Password Change')
p('A logged-in user can change only their own password. The function first checks the current password, then compares the new password with its confirmation. It finally calls update_user_password, which reloads the CSV records, modifies only the matching ID, and saves the full collection. This approach keeps the change operation consistent with the other file-based updates.')

pagebreak(); chapter('Chapter 13: Notice Management and Sorting')
heading('13.1 Creating and Updating Notices')
p('When an administrator creates a notice, the program loads the existing list, finds the largest current ID, assigns the next value, copies the title and description, and creates a timestamp. Updating a notice finds its existing index and changes only the fields that were given nonblank input. The updated_at field is always refreshed when an update succeeds.')
codeblock('''n[c].id = max + 1;
strcpy(n[c].title, t);
strcpy(n[c].description, d);
current_timestamp(n[c].created_at);
strcpy(n[c].updated_at, n[c].created_at);
return save_notices(n, c + 1);''')
heading('13.2 Deleting Notices')
p('Deletion is implemented by finding the target position and shifting every following Notice record one place to the left. The shortened list is then saved. This simple array technique is appropriate because the maximum number of notices is small and the project is designed to demonstrate basic data-structure operations.')

pagebreak(); chapter('Chapter 13: Notice Management and Sorting (continued)')
heading('13.3 Date Sorting')
p('The system supports sorting by either creation date or update date and allows both oldest-first and newest-first order. A timestamp string is converted to a struct tm before comparison. This is safer than relying only on text order because it makes the intent clear and allows a time_t value to represent the actual chronological time.')
codeblock('''static int compare_time(const char *left, const char *right) {
    struct tm a, b; time_t ta, tb;
    if (!parse_timestamp(left, &a) || !parse_timestamp(right, &b))
        return strcmp(left, right);
    ta = mktime(&a); tb = mktime(&b);
    return (ta > tb) - (ta < tb);
}''')
heading('13.4 Role Specific Menus')
p('The administrator dashboard includes notice management, student management, viewing, sorting, password change, and logout. The student dashboard has viewing, sorting, password change, and logout only. Presenting different menus is a visible implementation of role-based access control and makes the system behavior easier for the user to understand.')

pagebreak(); chapter('Chapter 14: Algorithms and Program Logic')
heading('14.1 Algorithm for Login')
for text in ['Start the login operation.', 'Read a nonempty email and password.', 'Convert the email to lowercase.', 'Load all users from users.csv.', 'Search the users by email.', 'If no user is found or the password differs, display an invalid-login message and stop.', 'Copy the matching user record and return success.']: num(text)
heading('14.2 Algorithm for Creating a Notice')
for text in ['Load notices from notices.csv.', 'Stop if storage cannot be read or the maximum capacity is reached.', 'Find the largest existing notice ID.', 'Read a required title and description.', 'Create a new Notice with the next ID and current timestamp.', 'Append the record to the in-memory array.', 'Save the complete array through the temporary-file replacement process.']: num(text)

pagebreak(); chapter('Chapter 14: Algorithms and Program Logic (continued)')
heading('14.3 Algorithm for CSV Field Writing')
for text in ['Inspect the value for comma, quotation mark, newline, or carriage return characters.', 'If any are present, write an opening quotation mark.', 'Write each character of the value.', 'Before writing an internal quotation mark, write one extra quotation mark.', 'If the field was quoted, write the closing quotation mark.', 'Continue with the separator or end-of-line character.']: num(text)
heading('14.4 Input Validation Logic')
p('Input validation is concentrated in the utility module. read_line safely accepts a line and discards remaining characters if the supplied buffer is full. read_required_line repeats the prompt for an empty value. read_int uses strtol and checks that no unexpected characters remain. These helpers prevent the menu modules from duplicating the same validation code.')

pagebreak(); chapter('Chapter 15: Extended Testing and Evaluation')
heading('15.1 Boundary and Negative Tests')
table(['Scenario','Reason for Test','Expected Behaviour'],[['Blank required title','Avoid empty notice records','Show required-field message'],['Duplicate student email','Avoid ambiguous login identity','Reject account creation'],['Malformed menu value','Avoid invalid switch selection','Show invalid selection message'],['Unknown notice ID','Avoid changing wrong record','Show not-found result'],['Notice text with comma','Verify CSV field protection','Save and reload correct text'],['Wrong current password','Protect password change','Reject update']], [1.8,2.3,2.3])
heading('15.2 Evaluation of Results')
p('The manual scenarios confirm that the main system workflow is consistent: an administrator can set up accounts and notices, a student can read the published records, and both roles can maintain their own password. The CSV-focused tests are especially valuable because they test whether data remains usable after the program closes and later opens the files again.')

pagebreak(); chapter('Chapter 16: Learning Outcomes and Reflection')
heading('16.1 What I Learned from This Project')
p('This project helped me move from small standalone C exercises to a program with multiple connected files and responsibilities. I learned that a useful application needs more than a menu: it needs a clear data model, validation, storage rules, and predictable behavior when something goes wrong. Writing headers and source modules also made it clear how larger programs can remain organized.')
for text in ['How structures represent real-world data such as users and notices.', 'How arrays can hold multiple records temporarily while a program is running.', 'How to read from and write to a file without losing existing records.', 'Why quoted CSV fields require careful parsing and escaping.', 'How functions reduce repetition and improve readability.', 'How role checks change the actions available to different users.', 'Why validation and error messages are part of good user experience.', 'Why production software needs stronger security than a classroom prototype.']: bullet(text)
heading('16.2 Personal Reflection')
p('The most challenging parts were keeping the data safe during updates and handling CSV text correctly. These tasks showed that file handling is not only about calling fopen and fprintf; it also requires planning for malformed input, partial failure, and special characters. Completing the project increased my confidence in using C for structured problem solving.')

pagebreak(); chapter('Chapter 17: Future Roadmap')
heading('17.1 Technical Improvements')
p('The next version of the system could improve both security and usability. Passwords should be hashed with a modern password-hashing function, and a relational database such as SQLite could replace the CSV files. A graphical desktop or web interface could allow students to search by category, filter notices by date, and receive an alert when an important notice is posted.')
heading('17.2 Feature Roadmap')
table(['Priority','Future Feature','Benefit'],[['High','Password hashing','Protect account credentials'],['High','Database storage','Improve reliability and concurrent access'],['Medium','Notice categories and expiry','Help users find relevant active notices'],['Medium','Search by title or keyword','Improve retrieval from larger collections'],['Medium','Audit log','Record administrative actions'],['Long term','Web or mobile interface','Provide wider access and notifications']], [0.8,2.5,3.1])
heading('17.3 Closing Statement')
p('The current project provides a strong foundation because it already separates responsibilities and preserves data in a structured format. Future work can build on these modules without changing the core idea of controlled publishing and accessible notice reading.')

pagebreak(); chapter('References')
refs=['Kernighan, B. W., & Ritchie, D. M. (1988). The C Programming Language (2nd ed.). Prentice Hall.', 'Balagurusamy, E. (2019). Programming in ANSI C (8th ed.). McGraw Hill Education.', 'Gottfried, B. S. (2018). Programming with C. McGraw Hill.', 'ISO/IEC 9899:2011. Programming Languages - C.', 'Sommerville, I. (2016). Software Engineering (10th ed.). Pearson.', 'The project source code: main.c, auth, users, notices, storage, admin, student, and utils modules.']
for i,rtext in enumerate(refs,1): p(f'{i}.    {rtext}',after=8,indent=.22,first=-.22)

doc.core_properties.title='College Notice Board Simulation Project Draft'
doc.core_properties.author='Samyak Raj Subedi'
doc.save(OUT)
print(OUT)
