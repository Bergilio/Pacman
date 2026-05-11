PROG = proj

SRCS = main.c utils.c

CFLAGS += -pedantic -Igraphics

RM = rm -f

DPADD += ${LIBLCF}
LDADD += graphics.o kbc.o -llcf

.include <minix.lcom.mk>

${PROG}: graphics.o kbc.o

graphics.o: graphics/graphics.c graphics/graphics.h
	${CC} ${CFLAGS} -c graphics/graphics.c -o graphics.o

kbc.o: mouse&keyboard/kbc.c mouse&keyboard/kbc.h mouse&keyboard/i8042.h
	${CC} ${CFLAGS} -I"mouse&keyboard" -c "mouse&keyboard/kbc.c" -o kbc.o
