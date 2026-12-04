#include "student.h"
#include "../auth/auth.h"
#include "../notices/notices.h"
#include "../utils/utils.h"
#include <stdio.h>
void run_student_dashboard(const User *student){int ch,id,by,order;for(;;){print_header("STUDENT DASHBOARD");puts("1. View All Notices\n2. View Notice by ID\n3. Sort Notices\n4. Change Password\n5. Logout");if(!read_int("Select an option: ",&ch)){puts("Invalid selection.");continue;}switch(ch){case 1:display_all_notices();break;case 2:if(read_int("Notice ID: ",&id))display_notice_by_id(id);else puts("Invalid ID.");break;case 3:puts("1. Sort by Created Date\n2. Sort by Updated Date");if(read_int("Select an option: ",&by)&&by>=1&&by<=2){puts("1. Ascending\n2. Descending");if(read_int("Select sorting order: ",&order)&&order>=1&&order<=2)display_sorted_notices(by,order==1);else puts("Invalid selection.");}else puts("Invalid selection.");break;case 4:change_own_password(student);break;case 5:return;default:puts("Invalid selection.");}}}
