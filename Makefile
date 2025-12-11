CC=gcc
AR=ar
CFLAGS=-Wall -Wextra -g -Iinclude
LDFLAGS=
BUILDDIR=build

LIB_STATIC=$(BUILDDIR)/libmyshell.a
LIB_SHARED=$(BUILDDIR)/libmyshell.so
SHELL_BIN=$(BUILDDIR)/myshell

SRC_LIB=lib/myshell.c
OBJ_LIB_STATIC=$(BUILDDIR)/myshell.o
OBJ_LIB_SHARED=$(BUILDDIR)/myshell.pic.o
SRC_SHELL=src/shell.c
OBJ_SHELL=$(BUILDDIR)/shell.o

all: dirs shared shell

dirs:
	mkdir -p $(BUILDDIR)

static: dirs $(LIB_STATIC)

shared: dirs $(LIB_SHARED)

shell: $(OBJ_SHELL) $(LIB_SHARED)
	$(CC) $(CFLAGS) -o $(SHELL_BIN) $(OBJ_SHELL) -L$(BUILDDIR) -lmyshell $(LDFLAGS)

$(OBJ_SHELL): $(SRC_SHELL) include/myshell.h
	$(CC) $(CFLAGS) -c $(SRC_SHELL) -o $(OBJ_SHELL)

$(OBJ_LIB_STATIC): $(SRC_LIB) include/myshell.h
	$(CC) $(CFLAGS) -c $(SRC_LIB) -o $(OBJ_LIB_STATIC)

$(OBJ_LIB_SHARED): $(SRC_LIB) include/myshell.h
	$(CC) $(CFLAGS) -fPIC -c $(SRC_LIB) -o $(OBJ_LIB_SHARED)

$(LIB_STATIC): $(OBJ_LIB_STATIC)
	$(AR) rcs $(LIB_STATIC) $(OBJ_LIB_STATIC)

$(LIB_SHARED): $(OBJ_LIB_SHARED)
	$(CC) -shared -o $(LIB_SHARED) $(OBJ_LIB_SHARED)

run: all
	LD_LIBRARY_PATH=$(BUILDDIR) $(SHELL_BIN)

clean:
	rm -rf $(BUILDDIR)

.PHONY: all dirs static shared shell run clean
