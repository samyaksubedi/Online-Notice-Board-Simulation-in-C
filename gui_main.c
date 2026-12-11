#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <direct.h>
#include <stdio.h>
#include <string.h>
#include "storage/storage.h"
#include "users/users.h"
#include "notices/notices.h"
#include "utils/utils.h"

#define ID_EMAIL 101
#define ID_PASSWORD 102
#define ID_LOGIN 103
#define ID_LOGOUT 104
#define ID_NOTICE_LIST 201
#define ID_NOTICE_TITLE 202
#define ID_NOTICE_DESC 203
#define ID_ADD_NOTICE 204
#define ID_UPDATE_NOTICE 205
#define ID_DELETE_NOTICE 206
#define ID_REFRESH 207
#define ID_STUDENT_EMAIL 301
#define ID_STUDENT_PASSWORD 302
#define ID_ADD_STUDENT 303
#define ID_STUDENT_LIST 304
#define ID_STUDENT_CONFIRM 305
#define ID_DELETE_STUDENT 306
#define ID_NOTICE_DETAIL 401
#define ID_SETUP_EMAIL 501
#define ID_SETUP_PASSWORD 502
#define ID_SETUP_CONFIRM 503
#define ID_CREATE_ADMIN 504
#define ID_CHANGE_PWD_BTN 601
#define ID_OLD_PWD 602
#define ID_NEW_PWD 603
#define ID_CONFIRM_PWD 604
#define ID_SUBMIT_PWD 605
#define ID_BACK_PWD 606

static HWND g_main, g_login_email, g_login_password, g_notice_list, g_title, g_desc;
static HWND g_student_email, g_student_password, g_student_confirm, g_student_list, g_detail;
static HWND g_setup_email, g_setup_password, g_setup_confirm;
static HWND g_old_pwd, g_new_pwd, g_confirm_pwd;
static User g_current;
static int g_logged_in = 0;
static int g_forced_change = 0;
static HFONT g_font;

static BOOL CALLBACK destroy_child(HWND h, LPARAM unused) { (void)unused; DestroyWindow(h); return TRUE; }

static HWND control(const char *cls, const char *text, DWORD style, int x, int y, int w, int h, int id) {
    HWND hnd = CreateWindowExA(0, cls, text, WS_CHILD | WS_VISIBLE | style, x, y, w, h, g_main, (HMENU)(INT_PTR)id, GetModuleHandleA(NULL), NULL);
    SendMessageA(hnd, WM_SETFONT, (WPARAM)g_font, TRUE);
    return hnd;
}
static void label(const char *text, int x, int y, int w) { control("STATIC", text, SS_LEFT, x, y, w, 20, 0); }
static void clear_ui(void) { EnumChildWindows(g_main, destroy_child, 0); g_notice_list=g_title=g_desc=g_student_email=g_student_password=g_student_confirm=g_student_list=g_detail=g_old_pwd=g_new_pwd=g_confirm_pwd=NULL; }
static void text(HWND h, char *out, int size) { GetWindowTextA(h, out, size); }
static int fits(HWND h, int size) { return GetWindowTextLengthA(h) < size - 1; }
static void show_error(const char *msg) { MessageBoxA(g_main, msg, "College Notice Board", MB_OK | MB_ICONWARNING); }
static void show_info(const char *msg) { MessageBoxA(g_main, msg, "College Notice Board", MB_OK | MB_ICONINFORMATION); }
static int good_password(const char *password) { return strlen(password) >= 6 && strlen(password) < PASSWORD_LEN; }
static void set_project_directory(void) { char path[MAX_PATH], *slash; GetModuleFileNameA(NULL,path,sizeof(path)); slash=strrchr(path,'\\'); if(slash){*slash='\0'; _chdir(path);} }

static void populate_notices(void) {
    Notice notices[MAX_NOTICES]; int count=0, i; char item[1300];
    if (!g_notice_list) return;
    SendMessageA(g_notice_list, LB_RESETCONTENT, 0, 0);
    if (!load_notices(notices, MAX_NOTICES, &count)) return;
    for (i=0;i<count;i++) { snprintf(item,sizeof(item),"#%d  |  %s  |  %s",notices[i].id,notices[i].title,notices[i].updated_at); SendMessageA(g_notice_list,LB_ADDSTRING,0,(LPARAM)item); SendMessageA(g_notice_list,LB_SETITEMDATA,i,notices[i].id); }
}
static void populate_students(void) {
    User users[MAX_USERS]; int count=0,i; char item[300];
    if (!g_student_list) return;
    SendMessageA(g_student_list, LB_RESETCONTENT, 0, 0);
    if (!load_users(users,MAX_USERS,&count)) return;
    for(i=0;i<count;i++) if(!strcmp(users[i].role,"student")) { snprintf(item,sizeof(item),"#%d  |  %s",users[i].id,users[i].email); SendMessageA(g_student_list,LB_ADDSTRING,0,(LPARAM)item); }
}
static void select_notice(void) {
    int selected=(int)SendMessageA(g_notice_list,LB_GETCURSEL,0,0); Notice notices[MAX_NOTICES]; int count=0,idx,id; char detail[1500];
    if(selected==LB_ERR || !load_notices(notices,MAX_NOTICES,&count)) return;
    id=(int)SendMessageA(g_notice_list,LB_GETITEMDATA,selected,0); idx=find_notice_by_id(notices,count,id); if(idx<0)return;
    if(g_title) SetWindowTextA(g_title,notices[idx].title);
    if(g_desc) SetWindowTextA(g_desc,notices[idx].description);
    if(g_detail) { snprintf(detail,sizeof(detail),"%s\r\n==============================\r\n\r\n%s\r\n\r\n------------------------------\r\nNotice ID     : #%d\r\nPosted on     : %s\r\nLast updated  : %s",notices[idx].title,notices[idx].description,notices[idx].id,notices[idx].created_at,notices[idx].updated_at); SetWindowTextA(g_detail,detail); }
}
static void draw_login(void) {
    clear_ui(); g_notice_list=g_title=g_desc=g_student_email=g_student_password=g_student_confirm=g_student_list=g_detail=NULL;
    label("COLLEGE NOTICE BOARD", 245, 75, 300); label("Sign in to continue", 285, 108, 220);
    label("Email",220,155,100); g_login_email=control("EDIT","",WS_BORDER|ES_AUTOHSCROLL,220,178,340,28,ID_EMAIL);
    label("Password",220,222,100); g_login_password=control("EDIT","",WS_BORDER|ES_PASSWORD|ES_AUTOHSCROLL,220,245,340,28,ID_PASSWORD);
    control("BUTTON","Login",BS_PUSHBUTTON,330,300,120,34,ID_LOGIN);
    label("Use your college account to access the role-specific dashboard.",220,370,400);
}
static void draw_setup_admin(void) {
    clear_ui(); g_notice_list=g_title=g_desc=g_student_email=g_student_password=g_student_confirm=g_student_list=g_detail=NULL;
    label("CREATE INITIAL ADMINISTRATOR",225,75,370); label("This is available only once.",290,108,250);
    label("Administrator email",220,150,180); g_setup_email=control("EDIT","",WS_BORDER|ES_AUTOHSCROLL,220,173,340,28,ID_SETUP_EMAIL);
    label("Password (at least 6 characters)",220,217,250); g_setup_password=control("EDIT","",WS_BORDER|ES_PASSWORD|ES_AUTOHSCROLL,220,240,340,28,ID_SETUP_PASSWORD);
    label("Confirm password",220,284,180); g_setup_confirm=control("EDIT","",WS_BORDER|ES_PASSWORD|ES_AUTOHSCROLL,220,307,340,28,ID_SETUP_CONFIRM);
    control("BUTTON","Create Administrator",BS_PUSHBUTTON,310,365,170,34,ID_CREATE_ADMIN);
}
static void draw_admin(void) {
    clear_ui();
    label("Administrator Dashboard",24,18,300); control("BUTTON","Change Password",BS_PUSHBUTTON,540,15,130,28,ID_CHANGE_PWD_BTN); control("BUTTON","Logout",BS_PUSHBUTTON,680,15,90,28,ID_LOGOUT);
    label("Notices",24,58,120); g_notice_list=control("LISTBOX","",WS_BORDER|LBS_NOTIFY|WS_VSCROLL,24,82,430,240,ID_NOTICE_LIST);
    label("Title",480,58,100); g_title=control("EDIT","",WS_BORDER|ES_AUTOHSCROLL,480,82,290,28,ID_NOTICE_TITLE);
    label("Description",480,120,100); g_desc=control("EDIT","",WS_BORDER|ES_MULTILINE|ES_AUTOVSCROLL|WS_VSCROLL,480,144,290,100,ID_NOTICE_DESC);
    control("BUTTON","Add Notice",BS_PUSHBUTTON,480,265,90,30,ID_ADD_NOTICE); control("BUTTON","Update Selected",BS_PUSHBUTTON,580,265,110,30,ID_UPDATE_NOTICE); control("BUTTON","Delete",BS_PUSHBUTTON,700,265,70,30,ID_DELETE_NOTICE);
    control("BUTTON","Refresh Notices",BS_PUSHBUTTON,24,335,140,30,ID_REFRESH);
    label("Create Student Account",24,400,210); label("Student email",24,430,110); g_student_email=control("EDIT","",WS_BORDER|ES_AUTOHSCROLL,24,452,250,28,ID_STUDENT_EMAIL);
    label("Temporary password",294,430,135); g_student_password=control("EDIT","",WS_BORDER|ES_PASSWORD|ES_AUTOHSCROLL,294,452,200,28,ID_STUDENT_PASSWORD);
    label("Confirm password",24,495,125); g_student_confirm=control("EDIT","",WS_BORDER|ES_PASSWORD|ES_AUTOHSCROLL,24,518,250,28,ID_STUDENT_CONFIRM); control("BUTTON","Add Student",BS_PUSHBUTTON,294,516,100,30,ID_ADD_STUDENT);
    label("Registered Students",24,565,200); g_student_list=control("LISTBOX","",WS_BORDER|LBS_NOTIFY|WS_VSCROLL,24,588,575,80,ID_STUDENT_LIST); control("BUTTON","Delete Selected Student",BS_PUSHBUTTON,615,612,155,30,ID_DELETE_STUDENT); populate_notices(); populate_students();
}
static void draw_student(void) {
    char profile[300];
    clear_ui();
    label("Student Dashboard",24,18,250); control("BUTTON","Change Password",BS_PUSHBUTTON,540,15,130,28,ID_CHANGE_PWD_BTN); control("BUTTON","Logout",BS_PUSHBUTTON,680,15,90,28,ID_LOGOUT);
    label("My Profile",24,55,200);
    snprintf(profile,sizeof(profile),"Student ID: %d     Email: %s     Role: %s",g_current.id,g_current.email,g_current.role); label(profile,24,78,746);
    label("Available Notices",24,115,180); g_notice_list=control("LISTBOX","",WS_BORDER|LBS_NOTIFY|WS_VSCROLL,24,139,350,450,ID_NOTICE_LIST);
    label("Notice Details",405,115,180); g_detail=control("EDIT","Select a notice from the list to read it here.",WS_BORDER|ES_MULTILINE|ES_AUTOVSCROLL|WS_VSCROLL|ES_READONLY,405,139,365,450,ID_NOTICE_DETAIL);
    control("BUTTON","Refresh Notices",BS_PUSHBUTTON,24,605,140,30,ID_REFRESH); populate_notices();
}
static void draw_dashboard(void) { if(!strcmp(g_current.role,"admin")) draw_admin(); else draw_student(); }
static void draw_change_password(void) {
    int y=155;
    clear_ui();
    label("CHANGE PASSWORD",300,75,250);
    label(g_forced_change?"First login: set a new password to continue.":"Update the password for your account.",220,108,400);
    if(!g_forced_change){ label("Current password",220,y,200); g_old_pwd=control("EDIT","",WS_BORDER|ES_PASSWORD|ES_AUTOHSCROLL,220,y+23,340,28,ID_OLD_PWD); y+=67; }
    label("New password (at least 6 characters)",220,y,300); g_new_pwd=control("EDIT","",WS_BORDER|ES_PASSWORD|ES_AUTOHSCROLL,220,y+23,340,28,ID_NEW_PWD); y+=67;
    label("Confirm new password",220,y,200); g_confirm_pwd=control("EDIT","",WS_BORDER|ES_PASSWORD|ES_AUTOHSCROLL,220,y+23,340,28,ID_CONFIRM_PWD); y+=80;
    control("BUTTON","Change Password",BS_PUSHBUTTON,260,y,140,34,ID_SUBMIT_PWD);
    if(g_forced_change) control("BUTTON","Logout",BS_PUSHBUTTON,420,y,100,34,ID_LOGOUT);
    else control("BUTTON","Back",BS_PUSHBUTTON,420,y,100,34,ID_BACK_PWD);
}
static void submit_password_change(void) {
    char old_pass[PASSWORD_LEN],new_pass[PASSWORD_LEN],confirm[PASSWORD_LEN];
    if(!fits(g_new_pwd,PASSWORD_LEN)||!fits(g_confirm_pwd,PASSWORD_LEN)||(g_old_pwd&&!fits(g_old_pwd,PASSWORD_LEN))){show_error("Password is too long.");return;}
    if(g_old_pwd){ text(g_old_pwd,old_pass,sizeof(old_pass)); if(strcmp(old_pass,g_current.password)){show_error("Current password is incorrect.");return;} }
    text(g_new_pwd,new_pass,sizeof(new_pass)); text(g_confirm_pwd,confirm,sizeof(confirm));
    if(!good_password(new_pass)){show_error("New password must contain at least 6 characters.");return;}
    if(strcmp(new_pass,confirm)){show_error("New password and confirmation do not match.");return;}
    if(!strcmp(new_pass,g_current.password)){show_error("New password must be different from the current password.");return;}
    if(!update_user_password(g_current.id,new_pass)){show_error("Could not update the password.");return;}
    strcpy(g_current.password,new_pass); g_current.first_login=0; g_forced_change=0;
    show_info("Password changed successfully."); draw_dashboard();
}
static void attempt_login(void) {
    User users[MAX_USERS]; int count=0,idx; char email[EMAIL_LEN],pass[PASSWORD_LEN]; text(g_login_email,email,sizeof(email)); text(g_login_password,pass,sizeof(pass)); lowercase(email);
    if(!fits(g_login_email,EMAIL_LEN)||!fits(g_login_password,PASSWORD_LEN)){show_error("Email or password is too long.");return;} if(!is_valid_email(email)||is_blank(pass)){show_error("Enter a valid email and password.");return;} if(!load_users(users,MAX_USERS,&count)){show_error("Unable to read user data.");return;} idx=find_user_by_email(users,count,email); if(idx<0||strcmp(users[idx].password,pass)){show_error("Invalid email or password.");return;} g_current=users[idx];g_logged_in=1; if(!strcmp(g_current.role,"admin")){ if(!is_primary_admin_id(g_current.id)){show_error("This account is a duplicate admin record and cannot access the administrator dashboard. Keep only one admin in users.csv.");return;} } else if(strcmp(g_current.role,"student")){show_error("This account has an invalid role.");return;} if(g_current.first_login){g_forced_change=1;draw_change_password();} else draw_dashboard();
}
static void add_notice(void) { char title[200],desc[1000]; text(g_title,title,sizeof(title)); text(g_desc,desc,sizeof(desc)); if(!fits(g_title,sizeof(title))||!fits(g_desc,sizeof(desc))){show_error("Notice title or description is too long.");return;} if(is_blank(title)||is_blank(desc)){show_error("Title and description are required.");return;} if(create_notice(title,desc)){SetWindowTextA(g_title,"");SetWindowTextA(g_desc,"");populate_notices();show_info("Notice created successfully.");}else show_error("Could not create the notice."); }
static void update_notice_ui(void) { int sel=(int)SendMessageA(g_notice_list,LB_GETCURSEL,0,0),id; char title[200],desc[1000]; if(sel==LB_ERR){show_error("Select a notice first.");return;} id=(int)SendMessageA(g_notice_list,LB_GETITEMDATA,sel,0); text(g_title,title,sizeof(title));text(g_desc,desc,sizeof(desc));if(update_notice(id,title,desc)){populate_notices();show_info("Notice updated successfully.");}else show_error("Could not update the notice."); }
static void delete_notice_ui(void) { int sel=(int)SendMessageA(g_notice_list,LB_GETCURSEL,0,0),id; if(sel==LB_ERR){show_error("Select a notice first.");return;} if(MessageBoxA(g_main,"Delete the selected notice?","Confirm deletion",MB_YESNO|MB_ICONQUESTION)!=IDYES)return; id=(int)SendMessageA(g_notice_list,LB_GETITEMDATA,sel,0);if(delete_notice(id)){populate_notices();SetWindowTextA(g_title,"");SetWindowTextA(g_desc,"");show_info("Notice deleted.");}else show_error("Could not delete the notice."); }
static void add_student_ui(void) {char email[EMAIL_LEN],pass[PASSWORD_LEN],confirm[PASSWORD_LEN];text(g_student_email,email,sizeof(email));text(g_student_password,pass,sizeof(pass));text(g_student_confirm,confirm,sizeof(confirm));lowercase(email);if(!fits(g_student_email,EMAIL_LEN)||!fits(g_student_password,PASSWORD_LEN)||!fits(g_student_confirm,PASSWORD_LEN)){show_error("Student email or password is too long.");return;}if(!is_valid_email(email)){show_error("Enter a valid student email address.");return;}if(!good_password(pass)){show_error("Password must contain at least 6 characters.");return;}if(strcmp(pass,confirm)){show_error("Student password and confirmation do not match.");return;}if(create_user(email,pass,"student")){SetWindowTextA(g_student_email,"");SetWindowTextA(g_student_password,"");SetWindowTextA(g_student_confirm,"");populate_students();show_info("Student account created.");}else show_error("Could not create student. The email may already exist.");}
static void delete_student_ui(void) { int sel=(int)SendMessageA(g_student_list,LB_GETCURSEL,0,0), id; char row[300]; if(sel==LB_ERR){show_error("Select a student first.");return;} if(MessageBoxA(g_main,"Delete the selected student account?","Confirm deletion",MB_YESNO|MB_ICONQUESTION)!=IDYES)return; SendMessageA(g_student_list,LB_GETTEXT,sel,(LPARAM)row); if(sscanf(row,"#%d",&id)!=1||!delete_student(id))show_error("Could not delete the selected student.");else{populate_students();show_info("Student account deleted.");} }
static void create_admin_ui(void) { char email[EMAIL_LEN],pass[PASSWORD_LEN],confirm[PASSWORD_LEN];text(g_setup_email,email,sizeof(email));text(g_setup_password,pass,sizeof(pass));text(g_setup_confirm,confirm,sizeof(confirm));lowercase(email);if(admin_exists()){show_error("An administrator already exists. The setup screen is disabled.");draw_login();return;}if(!fits(g_setup_email,EMAIL_LEN)||!fits(g_setup_password,PASSWORD_LEN)||!fits(g_setup_confirm,PASSWORD_LEN)){show_error("Administrator email or password is too long.");return;}if(!is_valid_email(email)){show_error("Enter a valid administrator email.");return;}if(!good_password(pass)){show_error("Password must contain at least 6 characters.");return;}if(strcmp(pass,confirm)){show_error("Password and confirmation do not match.");return;}if(create_user(email,pass,"admin")){show_info("Administrator account created. Please log in.");draw_login();}else show_error("Could not create the administrator account."); }
static LRESULT CALLBACK wndproc(HWND h,UINT m,WPARAM w,LPARAM l) { if(m==WM_COMMAND){int id=LOWORD(w),code=HIWORD(w); if(id==ID_LOGIN)attempt_login(); else if(id==ID_CREATE_ADMIN)create_admin_ui(); else if(id==ID_LOGOUT){g_logged_in=0;g_forced_change=0;draw_login();} else if(id==ID_CHANGE_PWD_BTN){g_forced_change=0;draw_change_password();} else if(id==ID_SUBMIT_PWD)submit_password_change(); else if(id==ID_BACK_PWD)draw_dashboard(); else if(id==ID_NOTICE_LIST&&code==LBN_SELCHANGE)select_notice(); else if(id==ID_ADD_NOTICE)add_notice(); else if(id==ID_UPDATE_NOTICE)update_notice_ui(); else if(id==ID_DELETE_NOTICE)delete_notice_ui(); else if(id==ID_ADD_STUDENT)add_student_ui(); else if(id==ID_DELETE_STUDENT)delete_student_ui(); else if(id==ID_REFRESH){populate_notices();populate_students();} return 0;} if(m==WM_DESTROY){PostQuitMessage(0);return 0;} return DefWindowProcA(h,m,w,l); }
int WINAPI WinMain(HINSTANCE inst,HINSTANCE prev,LPSTR cmd,int show){WNDCLASSA wc={0};int integrity_warning;(void)prev;(void)cmd;set_project_directory();wc.lpfnWndProc=wndproc;wc.hInstance=inst;wc.hCursor=LoadCursor(NULL,IDC_ARROW);wc.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);wc.lpszClassName="NoticeBoardGui";RegisterClassA(&wc);g_font=CreateFontA(18,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,DEFAULT_QUALITY,DEFAULT_PITCH|FF_SWISS,"Segoe UI");if(!initialize_storage())return 1;g_main=CreateWindowExA(0,wc.lpszClassName,"College Notice Board System",WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX,100,100,820,730,NULL,NULL,inst,NULL);ShowWindow(g_main,show);UpdateWindow(g_main);integrity_warning=users_data_has_integrity_issues()||notices_data_has_integrity_issues();if(integrity_warning)show_error("Data integrity warning: duplicate or invalid records were ignored. Please correct the CSV files before continuing.");if(admin_exists())draw_login();else draw_setup_admin();MSG msg;while(GetMessageA(&msg,NULL,0,0)>0){TranslateMessage(&msg);DispatchMessageA(&msg);}DeleteObject(g_font);return 0;}
