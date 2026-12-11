#include "users.h"

#include "../storage/storage.h"
#include "../utils/utils.h"
#include <stdio.h>
#include <string.h>

static int valid_role(const char *role) { return !strcmp(role, "admin") || !strcmp(role, "student"); }

int load_users(User users[], int capacity, int *count) {
    FILE *file = fopen(USERS_FILE, "r"); char line[1300], fields[5][MAX_CSV_FIELD]; int n = 0, got, id, admins = 0;
    *count = 0; if (!file) return 0; fgets(line, sizeof(line), file);
    while (fgets(line, sizeof(line), file)) {
        got = csv_parse_line(line, fields, 5);
        if (got != 4 && got != 5) continue;
        lowercase(fields[1]);
        if (n >= capacity || sscanf(fields[0], "%d", &id) != 1 || id <= 0 || !is_valid_email(fields[1]) || is_blank(fields[2]) || !valid_role(fields[3]) || find_user_by_id(users, n, id) >= 0 || find_user_by_email(users, n, fields[1]) >= 0 || (!strcmp(fields[3], "admin") && admins > 0)) continue;
        users[n].id = id;
        strncpy(users[n].email, fields[1], EMAIL_LEN - 1); users[n].email[EMAIL_LEN - 1] = 0;
        strncpy(users[n].password, fields[2], PASSWORD_LEN - 1); users[n].password[PASSWORD_LEN - 1] = 0;
        strncpy(users[n].role, fields[3], ROLE_LEN - 1); users[n].role[ROLE_LEN - 1] = 0;
        users[n].first_login = got == 5 && fields[4][0] == '1';
        if (!strcmp(users[n].role, "admin")) admins++;
        n++;
    }
    fclose(file); *count = n; return 1;
}

int save_users(const User users[], int count) {
    FILE *file = fopen("data/users.tmp", "w"); int i;
    if (!file) return 0;
    fputs("id,email,password,role,first_login\n", file);
    for (i = 0; i < count; i++) { fprintf(file, "%d,", users[i].id); csv_write_field(file, users[i].email); fputc(',', file); csv_write_field(file, users[i].password); fputc(',', file); csv_write_field(file, users[i].role); fprintf(file, ",%d\n", users[i].first_login ? 1 : 0); }
    if (fclose(file) != 0) { remove("data/users.tmp"); return 0; }
    remove("data/users.bak");
    if (rename(USERS_FILE, "data/users.bak") != 0) { remove("data/users.tmp"); return 0; }
    if (rename("data/users.tmp", USERS_FILE) != 0) { rename("data/users.bak", USERS_FILE); return 0; }
    remove("data/users.bak");
    return 1;
}

int find_user_by_email(const User users[], int count, const char *email) { int i; for (i=0;i<count;i++) if (!strcmp(users[i].email,email)) return i; return -1; }
int find_user_by_id(const User users[], int count, int id) { int i; for (i=0;i<count;i++) if (users[i].id==id) return i; return -1; }
int count_admins(void) { User users[MAX_USERS]; int count, i, admins=0; if(!load_users(users,MAX_USERS,&count)) return 0; for(i=0;i<count;i++) if(!strcmp(users[i].role,"admin")) admins++; return admins; }
int admin_exists(void) { return count_admins() > 0; }
int is_primary_admin_id(int id) { User users[MAX_USERS]; int count, i, primary=-1; if(!load_users(users,MAX_USERS,&count)) return 0; for(i=0;i<count;i++) if(!strcmp(users[i].role,"admin") && (primary < 0 || users[i].id < primary)) primary=users[i].id; return primary == id; }
int users_data_has_integrity_issues(void) { FILE *file=fopen(USERS_FILE,"r"); char line[1300],fields[5][MAX_CSV_FIELD]; User accepted[MAX_USERS]; int count=0,got,id,admins=0,bad=0; if(!file)return 0; fgets(line,sizeof(line),file); while(fgets(line,sizeof(line),file)){got=csv_parse_line(line,fields,5);if(got!=4&&got!=5){bad=1;continue;}lowercase(fields[1]);if(count>=MAX_USERS||sscanf(fields[0],"%d",&id)!=1||id<=0||!is_valid_email(fields[1])||is_blank(fields[2])||!valid_role(fields[3])||find_user_by_id(accepted,count,id)>=0||find_user_by_email(accepted,count,fields[1])>=0||(!strcmp(fields[3],"admin")&&admins>0)){bad=1;continue;}accepted[count].id=id;strcpy(accepted[count].email,fields[1]);strcpy(accepted[count].role,fields[3]);if(!strcmp(fields[3],"admin"))admins++;count++;}fclose(file);return bad; }

int create_user(const char *email, const char *password, const char *role) {
    User users[MAX_USERS]; char normalized[EMAIL_LEN]; int count, i, max = 0;
    if (!email || !password || !role || strlen(email) >= sizeof(normalized) || strlen(password) >= PASSWORD_LEN) return 0;
    strcpy(normalized, email); lowercase(normalized);
    if (!is_valid_email(normalized) || is_blank(password) || strlen(password) < 6) return 0;
    if (strcmp(role,"admin") && strcmp(role,"student")) return 0;
    if (!load_users(users, MAX_USERS, &count) || count >= MAX_USERS || find_user_by_email(users,count,normalized) >= 0) return 0;
    if (!strcmp(role,"admin") && admin_exists()) return 0;
    for(i=0;i<count;i++) if(users[i].id>max) max=users[i].id;
    users[count].id=max+1; strcpy(users[count].email,normalized); strcpy(users[count].password,password); strcpy(users[count].role,role); users[count].first_login=!strcmp(role,"student");
    return save_users(users,count+1);
}

int delete_student(int id) { User users[MAX_USERS]; int count, index, i; if(!load_users(users,MAX_USERS,&count)) return 0; index=find_user_by_id(users,count,id); if(index<0 || strcmp(users[index].role,"student")) return 0; for(i=index;i<count-1;i++) users[i]=users[i+1]; return save_users(users,count-1); }
int update_user_password(int id, const char *password) { User users[MAX_USERS]; int count,index; if(!password||is_blank(password)||strlen(password)<6||strlen(password)>=PASSWORD_LEN||!load_users(users,MAX_USERS,&count)) return 0; index=find_user_by_id(users,count,id); if(index<0) return 0; strcpy(users[index].password,password); users[index].first_login=0; return save_users(users,count); }
void display_students(void) { User users[MAX_USERS]; int count,i,found=0; if(!load_users(users,MAX_USERS,&count)) { puts("Unable to read users."); return; } puts("ID     Email"); puts("----------------------------------------"); for(i=0;i<count;i++) if(!strcmp(users[i].role,"student")){printf("%-6d %s\n",users[i].id,users[i].email);found=1;} if(!found) puts("No students registered."); }
void display_student_by_id(int id) { User users[MAX_USERS]; int count,index; if(!load_users(users,MAX_USERS,&count)){puts("Unable to read users.");return;} index=find_user_by_id(users,count,id); if(index<0 || strcmp(users[index].role,"student")){puts("Student not found.");return;} printf("Student ID: %d\nEmail: %s\n",users[index].id,users[index].email); }
