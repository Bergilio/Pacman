PROG = proj

SRCS = main.c utils.c model/model.c view/view.c controller/controller.c

CFLAGS += -pedantic -I. -Igraphics -Itimer -I"mouse&keyboard" -Imodel -Iview -Icontroller

RM = rm -f

DPADD += ${LIBLCF}
LDADD += graphics.o kbc.o timer.o -llcf

.include <minix.lcom.mk>

${PROG}: graphics.o kbc.o timer.o

graphics.o: graphics/graphics.c graphics/graphics.h
	${CC} ${CFLAGS} -c graphics/graphics.c -o graphics.o

kbc.o: mouse&keyboard/kbc.c mouse&keyboard/kbc.h mouse&keyboard/i8042.h
	${CC} ${CFLAGS} -c "mouse&keyboard/kbc.c" -o kbc.o

timer.o: timer/timer.c timer/timer.h timer/i8254.h
	${CC} ${CFLAGS} -c timer/timer.c -o timer.o
