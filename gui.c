/*
 * gui.c
 * -----
 * The WINDOW (graphical) version of the notice board, built with the Win32 API,
 * which is the C library Windows itself provides for making windows and buttons.
 *
 * How a Win32 program works, in short:
 *   - We create ONE main window (g_main).
 *   - Inside it we create "controls" (child windows): labels, text boxes,
 *     buttons and list boxes.
 *   - Windows sends our program "messages" (for example "a button was
 *     clicked"). They arrive in the function wndproc(), which decides what to do.
 *   - To switch screens (login -> dashboard), we delete all controls and
 *     create new ones (see clear_ui() and the draw_...() functions).
 */

/* Tells windows.h to leave out rarely used parts, which makes compiling faster. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h> /* everything for windows, buttons, message boxes... */
#include <direct.h>  /* _chdir(): change the current folder */
#include <stdio.h>   /* snprintf(), sscanf() */
#include <string.h>  /* strcmp(), strcpy(), strlen(), strrchr() */
#include "storage/storage.h"
#include "users/users.h"
#include "notices/notices.h"
#include "utils/utils.h"

/*
 * Control IDs.
 * Every button / text box gets its own number. When a button is clicked,
 * Windows tells us its number, so we know WHICH button it was.
 * The hundreds group them by screen: 1xx login, 2xx notices, 3xx students, ...
 */
#define ID_EMAIL            101
#define ID_PASSWORD         102
#define ID_LOGIN            103
#define ID_LOGOUT           104
#define ID_NOTICE_LIST      201
#define ID_NOTICE_TITLE     202
#define ID_NOTICE_DESC      203
#define ID_ADD_NOTICE       204
#define ID_UPDATE_NOTICE    205
#define ID_DELETE_NOTICE    206
#define ID_REFRESH          207
#define ID_STUDENT_EMAIL    301
#define ID_STUDENT_PASSWORD 302
#define ID_ADD_STUDENT      303
#define ID_STUDENT_LIST     304
#define ID_STUDENT_CONFIRM  305
#define ID_DELETE_STUDENT   306
#define ID_NOTICE_DETAIL    401
#define ID_SETUP_EMAIL      501
#define ID_SETUP_PASSWORD   502
#define ID_SETUP_CONFIRM    503
#define ID_CREATE_ADMIN     504
#define ID_CHANGE_PWD_BTN   601
#define ID_OLD_PWD          602
#define ID_NEW_PWD          603
#define ID_CONFIRM_PWD      604
#define ID_SUBMIT_PWD       605
#define ID_BACK_PWD         606

/*
 * Global variables (declared outside any function, so every function here can use them).
 * "static" keeps them private to this file. The "g_" prefix is a reminder that they are global.
 *
 * HWND = "Handle to a WiNDow": a number Windows gives us to refer to a window or control.
 * We keep the handles of the controls we need to read from or write to later.
 * A handle is NULL when that control is not on the screen right now.
 */
static HWND g_main;                                                 /* the main application window */
static HWND g_login_email, g_login_password;                        /* login screen text boxes */
static HWND g_notice_list, g_title, g_desc;                         /* notice list + admin's title/description boxes */
static HWND g_student_email, g_student_password, g_student_confirm; /* admin's "create student" boxes */
static HWND g_student_list, g_detail;                               /* student list (admin), notice details (student) */
static HWND g_detail_title;                                         /* bold notice title above the details (student) */
static HWND g_notice_dates;                                         /* created/updated dates of the selected notice (admin) */
static HWND g_setup_email, g_setup_password, g_setup_confirm;       /* first-admin setup screen */
static HWND g_old_pwd, g_new_pwd, g_confirm_pwd;                    /* change-password screen */
static User g_current;                                              /* the user who is logged in right now */
static int g_logged_in = 0;                                         /* 1 while someone is logged in */
static int g_forced_change = 0; /* 1 when the password change is forced by the first-login rule */
static HFONT g_font;            /* the normal font used by every control */
static HFONT g_font_bold;       /* bold font for section headings */
static HFONT g_font_title;      /* bigger bold font for page titles and the notice title */

/*
 * Called by EnumChildWindows() once for EACH control in the main window.
 * BOOL CALLBACK: a "callback" is a function we hand to Windows so that
 * Windows can call it for us. It must return TRUE to keep going.
 * The LPARAM argument is not needed here; "(void)unused;" tells the compiler
 * we are ignoring it on purpose, so it does not warn us.
 */
static BOOL CALLBACK destroy_child(HWND h, LPARAM unused) {
    (void)unused;
    DestroyWindow(h); /* remove this control from the screen */
    return TRUE;
}

/*
 * Creates one control inside the main window and returns its handle.
 *   cls   - the kind of control: "STATIC" (label), "EDIT" (text box),
 *           "BUTTON" or "LISTBOX"
 *   text  - the text shown in it
 *   style - extra options combined with | (e.g. WS_BORDER | ES_PASSWORD)
 *   x, y  - position in pixels from the top-left corner of the window
 *   w, h  - width and height in pixels
 *   id    - the control ID (see the #define list above)
 */
static HWND control(const char *cls, const char *text, DWORD style, int x, int y, int w, int h, int id) {
    /* WS_CHILD = lives inside g_main, WS_VISIBLE = shown immediately.
       The "|" operator combines option flags into one number.
       "(HMENU)(INT_PTR)id" is a double CAST: Windows expects the ID in a
       parameter of type HMENU, so we convert our int to that type. */
    HWND hnd = CreateWindowExA(0, cls, text, WS_CHILD | WS_VISIBLE | style, x, y, w, h, g_main, (HMENU)(INT_PTR)id,
                               GetModuleHandleA(NULL), NULL);
    /* Send the control a WM_SETFONT message so it uses our font. */
    SendMessageA(hnd, WM_SETFONT, (WPARAM)g_font, TRUE);
    return hnd;
}

/* Shortcut for a simple, non-clickable text label (20 pixels tall, ID 0). */
static void label(const char *text, int x, int y, int w) {
    control("STATIC", text, SS_LEFT, x, y, w, 20, 0);
}

/* Big bold page title, e.g. "Administrator Dashboard". */
static void page_title(const char *text, int x, int y, int w) {
    HWND h = control("STATIC", text, SS_LEFT, x, y, w, 28, 0);
    SendMessageA(h, WM_SETFONT, (WPARAM)g_font_title, TRUE); /* swap to the title font */
}

/*
 * A "group box": a frame with a bold heading that visually groups the controls
 * inside it, so each part of a dashboard is clearly separated from the others.
 * (In Win32 a group box is a kind of BUTTON that cannot be clicked.)
 * Draw it BEFORE the controls that go inside it.
 */
static void group(const char *text, int x, int y, int w, int h) {
    HWND g = control("BUTTON", text, BS_GROUPBOX, x, y, w, h, 0);
    SendMessageA(g, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
}

/* A thin sunken horizontal line, used under the top bar of each dashboard. */
static void separator(int x, int y, int w) {
    control("STATIC", "", SS_ETCHEDHORZ, x, y, w, 2, 0);
}

/* Removes every control from the window, so a new screen can be drawn. */
static void clear_ui(void) {
    /* Calls destroy_child() for each control. */
    EnumChildWindows(g_main, destroy_child, 0);
    /* The old controls no longer exist, so forget their handles.
       "a = b = c = NULL;" sets all of them to NULL in one statement (chained assignment). */
    g_notice_list = g_title = g_desc = g_student_email = g_student_password = g_student_confirm = g_student_list =
        g_detail = g_detail_title = g_notice_dates = g_old_pwd = g_new_pwd = g_confirm_pwd = NULL;
}

/* Copies the text typed in control h into out (at most size-1 characters). */
static void text(HWND h, char *out, int size) {
    GetWindowTextA(h, out, size);
}

/* Returns 1 if the text in control h fits into a buffer of "size" characters. */
static int fits(HWND h, int size) {
    return GetWindowTextLengthA(h) < size - 1;
}

/* Pop-up boxes. MB_OK = one "OK" button; the MB_ICON... flag picks the icon. */
static void show_error(const char *msg) {
    MessageBoxA(g_main, msg, "College Notice Board", MB_OK | MB_ICONWARNING);
}
static void show_info(const char *msg) {
    MessageBoxA(g_main, msg, "College Notice Board", MB_OK | MB_ICONINFORMATION);
}

/* A password is acceptable if it has at least 6 characters and fits in our array. */
static int good_password(const char *password) {
    return strlen(password) >= 6 && strlen(password) < PASSWORD_LEN;
}

/*
 * Makes the folder that contains the .exe the "current folder", so the
 * relative path "data/users.csv" always points next to the program,
 * even when it is started from a shortcut somewhere else.
 */
static void set_project_directory(void) {
    char path[MAX_PATH]; /* MAX_PATH = the longest file path Windows normally allows */
    char *slash;
    GetModuleFileNameA(NULL, path, sizeof(path)); /* full path of this .exe */
    slash = strrchr(path, '\\');                  /* strrchr finds the LAST '\' ('\\' is how we write one backslash) */
    if (slash) {
        *slash = '\0'; /* cut the text at the last '\', leaving only the folder */
        _chdir(path);  /* change the current folder to it */
    }
}

/* Fills the notice list box with every notice from the file. */
static void populate_notices(void) {
    Notice notices[MAX_NOTICES];
    int count = 0, i;
    char item[1300]; /* the text of one row in the list */

    if (!g_notice_list)
        return; /* the list is not on screen right now */

    /* Controls are driven by sending them messages:
       LB_RESETCONTENT = "list box: remove all rows". */
    SendMessageA(g_notice_list, LB_RESETCONTENT, 0, 0);
    /* No row is selected after refilling the list, so clear the admin's date line. */
    if (g_notice_dates)
        SetWindowTextA(g_notice_dates, "Select a notice to see when it was created and updated.");
    if (!load_notices(notices, MAX_NOTICES, &count))
        return;

    for (i = 0; i < count; i++) {
        /* snprintf works like printf but writes into a char array instead of the screen,
           and never writes more than sizeof(item) characters. */
        /* "%.10s" prints only the first 10 characters of the date: "YYYY-MM-DD" without the time. */
        snprintf(item, sizeof(item), "#%d  |  %s  |  %.10s", notices[i].id, notices[i].title, notices[i].updated_at);
        /* LB_ADDSTRING adds a row. (LPARAM) casts our text pointer to the type Windows expects. */
        SendMessageA(g_notice_list, LB_ADDSTRING, 0, (LPARAM)item);
        /* LB_SETITEMDATA hides the notice id "behind" row i, so later we can tell
           which notice a clicked row belongs to. */
        SendMessageA(g_notice_list, LB_SETITEMDATA, i, notices[i].id);
    }
}

/* Fills the admin's student list box with every student account. */
static void populate_students(void) {
    User users[MAX_USERS];
    int count = 0, i;
    char item[300];

    if (!g_student_list)
        return;
    SendMessageA(g_student_list, LB_RESETCONTENT, 0, 0);
    if (!load_users(users, MAX_USERS, &count))
        return;

    for (i = 0; i < count; i++) {
        if (!strcmp(users[i].role, "student")) { /* skip the admin */
            snprintf(item, sizeof(item), "#%d  |  %s", users[i].id, users[i].email);
            SendMessageA(g_student_list, LB_ADDSTRING, 0, (LPARAM)item);
        }
    }
}

/* Runs when a row in the notice list is clicked: shows that notice's text. */
static void select_notice(void) {
    /* LB_GETCURSEL = "which row is selected?" It returns LB_ERR if none.
       "(int)" casts the result (a big LRESULT number) to a normal int. */
    int selected = (int)SendMessageA(g_notice_list, LB_GETCURSEL, 0, 0);
    Notice notices[MAX_NOTICES];
    int count = 0, idx, id;
    char detail[1500]; /* the formatted text for the details box */

    if (selected == LB_ERR || !load_notices(notices, MAX_NOTICES, &count))
        return;

    /* Read back the notice id we stored behind this row, then find that notice. */
    id = (int)SendMessageA(g_notice_list, LB_GETITEMDATA, selected, 0);
    idx = find_notice_by_id(notices, count, id);
    if (idx < 0)
        return;

    /* Admin screen: put the text in the editable boxes so it can be changed,
       and show when the notice was created and last updated. */
    if (g_title)
        SetWindowTextA(g_title, notices[idx].title);
    if (g_desc)
        SetWindowTextA(g_desc, notices[idx].description);
    if (g_notice_dates) {
        snprintf(detail, sizeof(detail), "Notice #%d     Created: %s     Updated: %s", notices[idx].id,
                 notices[idx].created_at, notices[idx].updated_at);
        SetWindowTextA(g_notice_dates, detail);
    }

    /* Student screen: the title goes in its own label with the bold title font
       (a text box can only use one font), and the rest goes in the details box.
       Windows text boxes need "\r\n" (carriage return + new line) to start a new line. */
    if (g_detail_title)
        SetWindowTextA(g_detail_title, notices[idx].title);
    if (g_detail) {
        snprintf(detail, sizeof(detail),
                 "%s\r\n\r\n"
                 "------------------------------\r\n"
                 "Notice ID     : #%d\r\n"
                 "Posted on     : %s\r\n"
                 "Last updated  : %s",
                 notices[idx].description, notices[idx].id, notices[idx].created_at, notices[idx].updated_at);
        SetWindowTextA(g_detail, detail);
    }
}

/* Screen: login form. */
static void draw_login(void) {
    clear_ui();
    label("COLLEGE NOTICE BOARD", 245, 75, 300);
    label("Sign in to continue", 285, 108, 220);

    label("Email", 220, 155, 100);
    /* ES_AUTOHSCROLL lets the text scroll sideways when it is longer than the box. */
    g_login_email = control("EDIT", "", WS_BORDER | ES_AUTOHSCROLL, 220, 178, 340, 28, ID_EMAIL);

    label("Password", 220, 222, 100);
    /* ES_PASSWORD shows dots instead of the typed characters. */
    g_login_password = control("EDIT", "", WS_BORDER | ES_PASSWORD | ES_AUTOHSCROLL, 220, 245, 340, 28, ID_PASSWORD);

    control("BUTTON", "Login", BS_PUSHBUTTON, 330, 300, 120, 34, ID_LOGIN);
    label("Use your college account to access the role-specific dashboard.", 220, 370, 400);
}

/* Screen: create the very first admin (only shown when no admin exists). */
static void draw_setup_admin(void) {
    clear_ui();
    label("CREATE INITIAL ADMINISTRATOR", 225, 75, 370);
    label("This is available only once.", 290, 108, 250);

    label("Administrator email", 220, 150, 180);
    g_setup_email = control("EDIT", "", WS_BORDER | ES_AUTOHSCROLL, 220, 173, 340, 28, ID_SETUP_EMAIL);

    label("Password (at least 6 characters)", 220, 217, 250);
    g_setup_password =
        control("EDIT", "", WS_BORDER | ES_PASSWORD | ES_AUTOHSCROLL, 220, 240, 340, 28, ID_SETUP_PASSWORD);

    label("Confirm password", 220, 284, 180);
    g_setup_confirm =
        control("EDIT", "", WS_BORDER | ES_PASSWORD | ES_AUTOHSCROLL, 220, 307, 340, 28, ID_SETUP_CONFIRM);

    control("BUTTON", "Create Administrator", BS_PUSHBUTTON, 310, 365, 170, 34, ID_CREATE_ADMIN);
}

/* Screen: admin dashboard. Three framed sections: notices, create student, registered students. */
static void draw_admin(void) {
    char signed_in[200];
    clear_ui();

    /* Top bar: page title, who is signed in, buttons, and a line underneath. */
    page_title("Administrator Dashboard", 24, 12, 320);
    snprintf(signed_in, sizeof(signed_in), "Signed in as %s", g_current.email);
    label(signed_in, 24, 40, 400);
    control("BUTTON", "Change Password", BS_PUSHBUTTON, 540, 18, 130, 28, ID_CHANGE_PWD_BTN);
    control("BUTTON", "Logout", BS_PUSHBUTTON, 680, 18, 90, 28, ID_LOGOUT);
    separator(16, 66, 772);

    /* Section 1: notices. List on the left, editor on the right.
       LBS_NOTIFY makes the list tell us when a row is clicked; WS_VSCROLL adds a scroll bar. */
    group("Notices", 16, 76, 772, 300);
    g_notice_list = control("LISTBOX", "", WS_BORDER | LBS_NOTIFY | WS_VSCROLL, 28, 102, 430, 220, ID_NOTICE_LIST);
    control("BUTTON", "Refresh Notices", BS_PUSHBUTTON, 28, 334, 140, 30, ID_REFRESH);

    /* ES_MULTILINE allows several lines of text; ES_AUTOVSCROLL scrolls down while typing. */
    label("Title", 474, 100, 100);
    g_title = control("EDIT", "", WS_BORDER | ES_AUTOHSCROLL, 474, 120, 302, 28, ID_NOTICE_TITLE);
    label("Description", 474, 154, 100);
    g_desc =
        control("EDIT", "", WS_BORDER | ES_MULTILINE | ES_AUTOVSCROLL | WS_VSCROLL, 474, 174, 302, 110, ID_NOTICE_DESC);
    control("BUTTON", "Add Notice", BS_PUSHBUTTON, 474, 292, 92, 30, ID_ADD_NOTICE);
    control("BUTTON", "Update Selected", BS_PUSHBUTTON, 574, 292, 120, 30, ID_UPDATE_NOTICE);
    control("BUTTON", "Delete", BS_PUSHBUTTON, 702, 292, 74, 30, ID_DELETE_NOTICE);

    /* Created / updated dates of the selected notice (filled in by select_notice). */
    g_notice_dates = control("STATIC", "", SS_LEFT, 180, 340, 596, 20, 0);

    /* Section 2: create a student account, all on one row. */
    group("Create Student Account", 16, 388, 772, 96);
    label("Student email", 28, 412, 120);
    g_student_email = control("EDIT", "", WS_BORDER | ES_AUTOHSCROLL, 28, 434, 240, 28, ID_STUDENT_EMAIL);
    label("Temporary password", 280, 412, 160);
    g_student_password =
        control("EDIT", "", WS_BORDER | ES_PASSWORD | ES_AUTOHSCROLL, 280, 434, 175, 28, ID_STUDENT_PASSWORD);
    label("Confirm password", 467, 412, 160);
    g_student_confirm =
        control("EDIT", "", WS_BORDER | ES_PASSWORD | ES_AUTOHSCROLL, 467, 434, 175, 28, ID_STUDENT_CONFIRM);
    control("BUTTON", "Add Student", BS_PUSHBUTTON, 654, 433, 122, 30, ID_ADD_STUDENT);

    /* Section 3: list of existing students. */
    group("Registered Students", 16, 496, 772, 178);
    g_student_list = control("LISTBOX", "", WS_BORDER | LBS_NOTIFY | WS_VSCROLL, 28, 522, 580, 140, ID_STUDENT_LIST);
    control("BUTTON", "Delete Selected Student", BS_PUSHBUTTON, 620, 522, 156, 30, ID_DELETE_STUDENT);

    /* Fill both lists with data from the files. */
    populate_notices();
    populate_students();
}

/* Screen: student dashboard. Three framed sections: profile, notice list, notice details. */
static void draw_student(void) {
    char profile[300];
    clear_ui();

    /* Top bar: page title, buttons, and a line underneath. */
    page_title("Student Dashboard", 24, 12, 320);
    label("Read the latest notices from your college.", 24, 40, 400);
    control("BUTTON", "Change Password", BS_PUSHBUTTON, 540, 18, 130, 28, ID_CHANGE_PWD_BTN);
    control("BUTTON", "Logout", BS_PUSHBUTTON, 680, 18, 90, 28, ID_LOGOUT);
    separator(16, 66, 772);

    /* Section 1: profile line, built with snprintf. */
    group("My Profile", 16, 76, 772, 58);
    snprintf(profile, sizeof(profile), "Student ID: %d     Email: %s     Role: %s", g_current.id, g_current.email,
             g_current.role);
    label(profile, 28, 102, 748);

    /* Section 2: notice list on the left. */
    group("Available Notices", 16, 146, 360, 516);
    g_notice_list = control("LISTBOX", "", WS_BORDER | LBS_NOTIFY | WS_VSCROLL, 28, 172, 336, 440, ID_NOTICE_LIST);
    control("BUTTON", "Refresh Notices", BS_PUSHBUTTON, 28, 620, 140, 30, ID_REFRESH);

    /* Section 3: details on the right. The title is a separate label in the bold
       title font (2 lines tall, so long titles wrap); the text box below is read-only.
       ES_READONLY = cannot be typed in. */
    group("Notice Details", 388, 146, 400, 516);
    g_detail_title = control("STATIC", "No notice selected", SS_LEFT, 400, 172, 376, 52, 0);
    SendMessageA(g_detail_title, WM_SETFONT, (WPARAM)g_font_title, TRUE);
    g_detail = control("EDIT", "Select a notice from the list to read it here.",
                       WS_BORDER | ES_MULTILINE | ES_AUTOVSCROLL | WS_VSCROLL | ES_READONLY, 400, 228, 376, 422,
                       ID_NOTICE_DETAIL);

    populate_notices();
}

/* Shows the right dashboard for the logged-in user's role. */
static void draw_dashboard(void) {
    if (!strcmp(g_current.role, "admin"))
        draw_admin();
    else
        draw_student();
}

/*
 * Screen: change password.
 * Normal mode asks for the current password and has a Back button.
 * Forced mode (first login) skips the current password, because the user just
 * typed it to log in, and offers only Logout instead of Back.
 */
static void draw_change_password(void) {
    int y = 155; /* vertical position of the next row; grows as rows are added */
    clear_ui();

    label("CHANGE PASSWORD", 300, 75, 250);
    /* The ternary "?:" chooses which sentence to show. */
    label(g_forced_change ? "First login: set a new password to continue." : "Update the password for your account.",
          220, 108, 400);

    if (!g_forced_change) {
        label("Current password", 220, y, 200);
        g_old_pwd = control("EDIT", "", WS_BORDER | ES_PASSWORD | ES_AUTOHSCROLL, 220, y + 23, 340, 28, ID_OLD_PWD);
        y += 67; /* "y += 67" means "y = y + 67": move the next row down */
    }

    label("New password (at least 6 characters)", 220, y, 300);
    g_new_pwd = control("EDIT", "", WS_BORDER | ES_PASSWORD | ES_AUTOHSCROLL, 220, y + 23, 340, 28, ID_NEW_PWD);
    y += 67;

    label("Confirm new password", 220, y, 200);
    g_confirm_pwd = control("EDIT", "", WS_BORDER | ES_PASSWORD | ES_AUTOHSCROLL, 220, y + 23, 340, 28, ID_CONFIRM_PWD);
    y += 80;

    control("BUTTON", "Change Password", BS_PUSHBUTTON, 260, y, 140, 34, ID_SUBMIT_PWD);
    if (g_forced_change)
        control("BUTTON", "Logout", BS_PUSHBUTTON, 420, y, 100, 34, ID_LOGOUT);
    else
        control("BUTTON", "Back", BS_PUSHBUTTON, 420, y, 100, 34, ID_BACK_PWD);
}

/* Runs when "Change Password" is clicked on the change-password screen. */
static void submit_password_change(void) {
    char old_pass[PASSWORD_LEN], new_pass[PASSWORD_LEN], confirm[PASSWORD_LEN];

    /* Reject text that is too long. "(g_old_pwd && ...)" only checks the old-password
       box if it exists (it does not exist in forced mode). */
    if (!fits(g_new_pwd, PASSWORD_LEN) || !fits(g_confirm_pwd, PASSWORD_LEN) ||
        (g_old_pwd && !fits(g_old_pwd, PASSWORD_LEN))) {
        show_error("Password is too long.");
        return;
    }

    /* Normal mode: the current password must be correct. */
    if (g_old_pwd) {
        text(g_old_pwd, old_pass, sizeof(old_pass));
        if (strcmp(old_pass, g_current.password)) {
            show_error("Current password is incorrect.");
            return;
        }
    }

    text(g_new_pwd, new_pass, sizeof(new_pass));
    text(g_confirm_pwd, confirm, sizeof(confirm));

    if (!good_password(new_pass)) {
        show_error("New password must contain at least 6 characters.");
        return;
    }
    if (strcmp(new_pass, confirm)) {
        show_error("New password and confirmation do not match.");
        return;
    }
    if (!strcmp(new_pass, g_current.password)) {
        show_error("New password must be different from the current password.");
        return;
    }

    /* Save to the file (this also sets first_login to 0 in the file). */
    if (!update_user_password(g_current.id, new_pass)) {
        show_error("Could not update the password.");
        return;
    }

    /* Keep the in-memory copy of the user in sync with the file. */
    strcpy(g_current.password, new_pass);
    g_current.first_login = 0;
    g_forced_change = 0;

    show_info("Password changed successfully.");
    draw_dashboard();
}

/* Runs when the Login button is clicked. */
static void attempt_login(void) {
    User users[MAX_USERS];
    int count = 0, idx;
    char email[EMAIL_LEN], pass[PASSWORD_LEN];

    text(g_login_email, email, sizeof(email));
    text(g_login_password, pass, sizeof(pass));
    lowercase(email);

    /* Check the input before looking anything up. */
    if (!fits(g_login_email, EMAIL_LEN) || !fits(g_login_password, PASSWORD_LEN)) {
        show_error("Email or password is too long.");
        return;
    }
    if (!is_valid_email(email) || is_blank(pass)) {
        show_error("Enter a valid email and password.");
        return;
    }
    if (!load_users(users, MAX_USERS, &count)) {
        show_error("Unable to read user data.");
        return;
    }

    /* Find the account and compare the password. */
    idx = find_user_by_email(users, count, email);
    if (idx < 0 || strcmp(users[idx].password, pass)) {
        show_error("Invalid email or password.");
        return;
    }

    g_current = users[idx]; /* copies the whole User struct into g_current */
    g_logged_in = 1;

    /* Role checks: block duplicate admins and unknown roles. */
    if (!strcmp(g_current.role, "admin")) {
        if (!is_primary_admin_id(g_current.id)) {
            show_error("This account is a duplicate admin record and cannot access the administrator dashboard. Keep "
                       "only one admin in users.csv.");
            return;
        }
    } else if (strcmp(g_current.role, "student")) {
        show_error("This account has an invalid role.");
        return;
    }

    /* First login: force a new password before showing the dashboard. */
    if (g_current.first_login) {
        g_forced_change = 1;
        draw_change_password();
    } else
        draw_dashboard();
}

/* Admin: "Add Notice" button. */
static void add_notice(void) {
    char title[200], desc[1000];
    text(g_title, title, sizeof(title));
    text(g_desc, desc, sizeof(desc));

    if (!fits(g_title, sizeof(title)) || !fits(g_desc, sizeof(desc))) {
        show_error("Notice title or description is too long.");
        return;
    }
    if (is_blank(title) || is_blank(desc)) {
        show_error("Title and description are required.");
        return;
    }

    if (create_notice(title, desc)) {
        /* Empty the boxes, reload the list and confirm. */
        SetWindowTextA(g_title, "");
        SetWindowTextA(g_desc, "");
        populate_notices();
        show_info("Notice created successfully.");
    } else
        show_error("Could not create the notice.");
}

/* Admin: "Update Selected" button. */
static void update_notice_ui(void) {
    int sel = (int)SendMessageA(g_notice_list, LB_GETCURSEL, 0, 0); /* selected row */
    int id;
    char title[200], desc[1000];

    if (sel == LB_ERR) {
        show_error("Select a notice first.");
        return;
    }
    id = (int)SendMessageA(g_notice_list, LB_GETITEMDATA, sel, 0); /* the notice id behind that row */
    text(g_title, title, sizeof(title));
    text(g_desc, desc, sizeof(desc));

    if (update_notice(id, title, desc)) {
        populate_notices();
        /* Select the same row again so its new "Updated" date is shown. */
        SendMessageA(g_notice_list, LB_SETCURSEL, sel, 0);
        select_notice();
        show_info("Notice updated successfully.");
    } else
        show_error("Could not update the notice.");
}

/* Admin: "Delete" button for notices. */
static void delete_notice_ui(void) {
    int sel = (int)SendMessageA(g_notice_list, LB_GETCURSEL, 0, 0);
    int id;

    if (sel == LB_ERR) {
        show_error("Select a notice first.");
        return;
    }
    /* MB_YESNO shows Yes/No buttons; MessageBoxA returns IDYES if Yes was clicked. */
    if (MessageBoxA(g_main, "Delete the selected notice?", "Confirm deletion", MB_YESNO | MB_ICONQUESTION) != IDYES)
        return;

    id = (int)SendMessageA(g_notice_list, LB_GETITEMDATA, sel, 0);
    if (delete_notice(id)) {
        populate_notices();
        SetWindowTextA(g_title, "");
        SetWindowTextA(g_desc, "");
        show_info("Notice deleted.");
    } else
        show_error("Could not delete the notice.");
}

/* Admin: "Add Student" button. */
static void add_student_ui(void) {
    char email[EMAIL_LEN], pass[PASSWORD_LEN], confirm[PASSWORD_LEN];

    text(g_student_email, email, sizeof(email));
    text(g_student_password, pass, sizeof(pass));
    text(g_student_confirm, confirm, sizeof(confirm));
    lowercase(email);

    if (!fits(g_student_email, EMAIL_LEN) || !fits(g_student_password, PASSWORD_LEN) ||
        !fits(g_student_confirm, PASSWORD_LEN)) {
        show_error("Student email or password is too long.");
        return;
    }
    if (!is_valid_email(email)) {
        show_error("Enter a valid student email address.");
        return;
    }
    if (!good_password(pass)) {
        show_error("Password must contain at least 6 characters.");
        return;
    }
    if (strcmp(pass, confirm)) {
        show_error("Student password and confirmation do not match.");
        return;
    }

    /* New students get first_login = 1, so they must change this temporary password. */
    if (create_user(email, pass, "student")) {
        SetWindowTextA(g_student_email, "");
        SetWindowTextA(g_student_password, "");
        SetWindowTextA(g_student_confirm, "");
        populate_students();
        show_info("Student account created.");
    } else
        show_error("Could not create student. The email may already exist.");
}

/* Admin: "Delete Selected Student" button. */
static void delete_student_ui(void) {
    int sel = (int)SendMessageA(g_student_list, LB_GETCURSEL, 0, 0);
    int id;
    char row[300];

    if (sel == LB_ERR) {
        show_error("Select a student first.");
        return;
    }
    if (MessageBoxA(g_main, "Delete the selected student account?", "Confirm deletion", MB_YESNO | MB_ICONQUESTION) !=
        IDYES)
        return;

    /* LB_GETTEXT copies the text of the selected row, e.g. "#5  |  name@x.com".
       sscanf with "#%d" then reads the number after '#', which is the student id. */
    SendMessageA(g_student_list, LB_GETTEXT, sel, (LPARAM)row);
    if (sscanf(row, "#%d", &id) != 1 || !delete_student(id))
        show_error("Could not delete the selected student.");
    else {
        populate_students();
        show_info("Student account deleted.");
    }
}

/* Setup screen: "Create Administrator" button. */
static void create_admin_ui(void) {
    char email[EMAIL_LEN], pass[PASSWORD_LEN], confirm[PASSWORD_LEN];

    text(g_setup_email, email, sizeof(email));
    text(g_setup_password, pass, sizeof(pass));
    text(g_setup_confirm, confirm, sizeof(confirm));
    lowercase(email);

    /* Someone may have created an admin in the meantime (e.g. in the terminal version). */
    if (admin_exists()) {
        show_error("An administrator already exists. The setup screen is disabled.");
        draw_login();
        return;
    }
    if (!fits(g_setup_email, EMAIL_LEN) || !fits(g_setup_password, PASSWORD_LEN) ||
        !fits(g_setup_confirm, PASSWORD_LEN)) {
        show_error("Administrator email or password is too long.");
        return;
    }
    if (!is_valid_email(email)) {
        show_error("Enter a valid administrator email.");
        return;
    }
    if (!good_password(pass)) {
        show_error("Password must contain at least 6 characters.");
        return;
    }
    if (strcmp(pass, confirm)) {
        show_error("Password and confirmation do not match.");
        return;
    }

    if (create_user(email, pass, "admin")) {
        show_info("Administrator account created. Please log in.");
        draw_login();
    } else
        show_error("Could not create the administrator account.");
}

/*
 * The "window procedure": Windows calls this function for EVERY message sent to
 * our main window (clicks, closing the window, ...).
 *   h - the window that got the message
 *   m - which message it is (WM_COMMAND, WM_DESTROY, ...)
 *   w, l - extra information; its meaning depends on the message
 * LRESULT CALLBACK: the return type and calling style Windows requires here.
 */
static LRESULT CALLBACK wndproc(HWND h, UINT m, WPARAM w, LPARAM l) {
    /* WM_COMMAND = a control did something (a button was clicked, a list row was chosen...). */
    if (m == WM_COMMAND) {
        /* For WM_COMMAND, the low 16 bits of w hold the control ID and the high 16 bits
           hold the kind of event. LOWORD/HIWORD are macros that pull those parts out. */
        int id = LOWORD(w);
        int code = HIWORD(w);

        /* Call the right function for the control that was used. */
        if (id == ID_LOGIN)
            attempt_login();
        else if (id == ID_CREATE_ADMIN)
            create_admin_ui();
        else if (id == ID_LOGOUT) {
            g_logged_in = 0;
            g_forced_change = 0;
            draw_login();
        } else if (id == ID_CHANGE_PWD_BTN) {
            g_forced_change = 0; /* opened by the user, so it is not forced */
            draw_change_password();
        } else if (id == ID_SUBMIT_PWD)
            submit_password_change();
        else if (id == ID_BACK_PWD)
            draw_dashboard();
        /* LBN_SELCHANGE = "the selected row of a list box changed". */
        else if (id == ID_NOTICE_LIST && code == LBN_SELCHANGE)
            select_notice();
        else if (id == ID_ADD_NOTICE)
            add_notice();
        else if (id == ID_UPDATE_NOTICE)
            update_notice_ui();
        else if (id == ID_DELETE_NOTICE)
            delete_notice_ui();
        else if (id == ID_ADD_STUDENT)
            add_student_ui();
        else if (id == ID_DELETE_STUDENT)
            delete_student_ui();
        else if (id == ID_REFRESH) {
            populate_notices();
            populate_students();
        }
        return 0; /* 0 = "we handled this message" */
    }

    /* WM_CTLCOLORSTATIC = a label, group box or read-only text box asks which colours
       to draw with. We give it the normal white window colour, so labels don't show
       grey boxes on the white background. w holds the control's drawing context (HDC). */
    if (m == WM_CTLCOLORSTATIC) {
        SetBkColor((HDC)w, GetSysColor(COLOR_WINDOW));
        return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
    }

    /* WM_DESTROY = the window is being closed. PostQuitMessage ends the message loop in WinMain. */
    if (m == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }

    /* Let Windows handle every other message the normal way (moving, resizing, painting...). */
    return DefWindowProcA(h, m, w, l);
}

/*
 * WinMain is the starting point of a Windows GUI program (it replaces main()).
 * WINAPI is the calling style Windows uses for it.
 *   inst - a handle to this running program
 *   prev - always NULL on modern Windows (not used)
 *   cmd  - the command-line text (not used)
 *   show - how the window should first appear (normal, minimised, ...)
 */
int WINAPI WinMain(HINSTANCE inst, HINSTANCE prev, LPSTR cmd, int show) {
    /* WNDCLASSA describes a "kind" of window. "= {0}" sets every field to zero first. */
    WNDCLASSA wc = {0};
    int integrity_warning;
    MSG msg; /* holds one message taken from the message queue */

    (void)prev; /* tell the compiler these inputs are unused on purpose */
    (void)cmd;

    set_project_directory();

    /* Describe and register our window class. */
    wc.lpfnWndProc = wndproc; /* the function that receives this window's messages */
    wc.hInstance = inst;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);      /* the normal arrow mouse pointer */
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1); /* the standard window background colour */
    wc.lpszClassName = "NoticeBoardGui";           /* the name we use to create windows of this class */
    RegisterClassA(&wc);

    /* Create the font: 18 pixels tall, normal weight, "Segoe UI". The many other
       arguments are left at their default values. */
    g_font = CreateFontA(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                         CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    /* Same font, but bold (FW_BOLD), for section headings ... */
    g_font_bold = CreateFontA(18, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                              CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    /* ... and bigger and bold (24 pixels) for page titles and the notice title. */
    g_font_title = CreateFontA(24, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                               CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

    if (!initialize_storage())
        return 1;

    /* Create the main window (820 x 730 pixels, placed at 100,100 on the screen).
       "WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX" = a normal window WITHOUT the maximise button:
       "~" flips every bit of WS_MAXIMIZEBOX, and "&" then removes that one flag. */
    g_main = CreateWindowExA(0, wc.lpszClassName, "College Notice Board System", WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX,
                             100, 100, 820, 730, NULL, NULL, inst, NULL);
    ShowWindow(g_main, show);
    UpdateWindow(g_main);

    /* Warn if either CSV file contained broken or duplicate lines. */
    integrity_warning = users_data_has_integrity_issues() || notices_data_has_integrity_issues();
    if (integrity_warning)
        show_error("Data integrity warning: duplicate or invalid records were ignored. Please correct the CSV files "
                   "before continuing.");

    /* First screen: login if an admin exists, otherwise the one-time admin setup. */
    if (admin_exists())
        draw_login();
    else
        draw_setup_admin();

    /* The message loop: wait for the next message, translate keyboard input,
       and hand the message to wndproc(). GetMessageA returns 0 after
       PostQuitMessage(), which ends the loop and the program. */
    while (GetMessageA(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    DeleteObject(g_font); /* free the fonts before exiting */
    DeleteObject(g_font_bold);
    DeleteObject(g_font_title);
    return 0;
}
