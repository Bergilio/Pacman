# name of the program (Minix service)
PROG = lab3

# source code files
SRCS = lab3.c

# compilation flags
CFLAGS += -pedantic -DLAB3 -I../lab2

# libraries
DPADD += ${LIBLCF} ${LIB_NAME} ${LIBTIMER}
LDADD += -llcf ${LIB_NAME} -L../lab2 -ltimer

# keyboard library
LIB_NAME = libkbc.a

LIB_SRCS = kbc.c utils.c

LIB_OBJS = ${LIB_SRCS:.c=.o}

# files to remove when cleaning
CLEANFILES += ${LIB_NAME} ${LIB_OBJS}

# build keyboard library first
all: ${LIB_NAME}

${LIB_NAME}: ${LIB_OBJS}
	ar rcs ${LIB_NAME} ${LIB_OBJS}

.include <minix.lcom.mk>