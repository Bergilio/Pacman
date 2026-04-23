PROG = lab5

SRCS = lab5.c

CFLAGS += -pedantic -DLAB5 -I../lab2 -I../lab3

DPADD += ${LIBLCF} ${LIB_NAME} ${LIBTIMER} ../lab3/libkbc.a
LDADD += -llcf ${LIB_NAME} -L../lab2 -ltimer -L../lab3 -lkbc

LIB_NAME = libgraphics.a

LIB_SRCS = graphics.c

LIB_OBJS = ${LIB_SRCS:.c=.o}

CLEANFILES += ${LIB_NAME} ${LIB_OBJS}

all: ${LIB_NAME}

${LIB_NAME}: ${LIB_OBJS}
	ar rcs ${LIB_NAME} ${LIB_OBJS}

.include <minix.lcom.mk>
