# Makefile
# --------
# A Makefile tells the "make" tool how to build (compile) the program, so you
# don't have to type the long gcc command yourself.
#   make          -> builds the terminal version  (notice_board.exe)
#   make gui      -> builds the window version    (notice_board_gui.exe)
#   make clean    -> deletes the terminal build
#   make format   -> tidies the code layout with clang-format

# Variables: NAME = value. Use them later as $(NAME).
# (Comments go on their own line here: a comment at the end of the line would
#  leave extra spaces inside the value.)

# The C compiler to use.
CC = gcc
# C11 standard + show all useful warnings.
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic
# Every .c file of the terminal version.
SOURCES = main.c utils/utils.c storage/storage.c users/users.c notices/notices.c auth/auth.c admin/admin.c student/student.c
# Names of the programs that get built.
TARGET = notice_board
GUI_TARGET = notice_board_gui

# A rule looks like:
#   target: files it depends on
#   <TAB>command that builds the target
# The FIRST rule is what plain "make" builds.
all: $(TARGET)

gui: $(GUI_TARGET)

# The GUI does not use the terminal menus (main.c, auth, admin, student).
# -mwindows makes it a window app, so no black console window opens.
# $@ is a shortcut for "the target name" (here notice_board_gui).
$(GUI_TARGET): gui_main.c utils/utils.c storage/storage.c users/users.c notices/notices.c
	$(CC) $(CFLAGS) -mwindows -o $@ gui_main.c utils/utils.c storage/storage.c users/users.c notices/notices.c

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) -o $@ $(SOURCES)

# "-i" edits the files in place using the rules in .clang-format.
format:
	clang-format -i *.c */*.c */*.h

# "2>NUL || exit 0" hides the error and does not fail if the file is already gone.
clean:
	del /Q $(TARGET).exe 2>NUL || exit 0

# These targets are command names, not files.
.PHONY: all gui format clean
