# name of the program (Minix service)
PROG=lab3

# source code files to be compiled
SRCS = lab3.c

# compilation flags
CFLAGS += -pedantic -DLAB3

# library dependencies
DPADD += ${LIBLCF} ${LIB_NAME}
LDADD += -llcf -L.
LDADD += -lkbc

# library name
LIB_NAME = libkbc.a

# library source files
LIB_SRCS = kbc.c utils.c

# object files
LIB_OBJS = ${LIB_SRCS:.c=.o}

# files to clean
CLEANFILES += ${LIB_NAME} ${LIB_OBJS}

# build library first
all: lib

lib: ${LIB_OBJS}
	ar rcs ${LIB_NAME} ${LIB_OBJS}

.include <minix.lcom.mk>