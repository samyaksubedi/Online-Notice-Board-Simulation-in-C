CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic
SOURCES = main.c utils/utils.c storage/storage.c users/users.c notices/notices.c auth/auth.c admin/admin.c student/student.c
TARGET = notice_board
GUI_TARGET = notice_board_gui

all: $(TARGET)

gui: $(GUI_TARGET)

$(GUI_TARGET): gui_main.c utils/utils.c storage/storage.c users/users.c notices/notices.c
	$(CC) $(CFLAGS) -mwindows -o $@ gui_main.c utils/utils.c storage/storage.c users/users.c notices/notices.c

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) -o $@ $(SOURCES)

clean:
	del /Q $(TARGET).exe 2>NUL || exit 0
