PROG = proj

SRCS = main.c utils.c

CFLAGS += -pedantic -I. -Igraphics -Itimer -I"mouse&keyboard" -Imodel -Iview -Icontroller

RM = rm -f

DPADD += ${LIBLCF}
LDADD += graphics.o kbc.o mouse.o timer.o model.o view.o menu.o controller.o -llcf

.include <minix.lcom.mk>

${PROG}: graphics.o kbc.o mouse.o timer.o model.o view.o menu.o controller.o

graphics.o: graphics/graphics.c graphics/graphics.h
	${CC} ${CFLAGS} -c graphics/graphics.c -o graphics.o

kbc.o: mouse&keyboard/kbc.c mouse&keyboard/kbc.h mouse&keyboard/i8042.h
	${CC} ${CFLAGS} -c "mouse&keyboard/kbc.c" -o kbc.o

mouse.o: mouse&keyboard/mouse.c mouse&keyboard/mouse.h mouse&keyboard/i8042.h
	${CC} ${CFLAGS} -c "mouse&keyboard/mouse.c" -o mouse.o

timer.o: timer/timer.c timer/timer.h timer/i8254.h
	${CC} ${CFLAGS} -c timer/timer.c -o timer.o

model.o: model/model.c model/model.h
	${CC} ${CFLAGS} -c model/model.c -o model.o

view.o: view/view.c view/view.h
	${CC} ${CFLAGS} -c view/view.c -o view.o

menu.o: view/menu.c view/menu.h
	${CC} ${CFLAGS} -c view/menu.c -o menu.o

controller.o: controller/controller.c controller/controller.h
	${CC} ${CFLAGS} -c controller/controller.c -o controller.o
