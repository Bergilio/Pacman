PROG = lab4

SRCS = lab4.c

CFLAGS += -pedantic -DLAB4 -I../lab2

DPADD += ${LIBLCF} ${LIB_NAME} ${LIBTIMER}
LDADD += -llcf ${LIB_NAME} -L../lab2 -ltimer

LIB_NAME = libmouse.a

LIB_SRCS = mouse.c utils.c

LIB_OBJS = ${LIB_SRCS:.c=.o}

CLEANFILES += ${LIB_NAME} ${LIB_OBJS}

all: ${LIB_NAME}

${LIB_NAME}: ${LIB_OBJS}
	ar rcs ${LIB_NAME} ${LIB_OBJS}

.include <minix.lcom.mk>