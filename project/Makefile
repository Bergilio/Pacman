PROG = proj

SRCS = main.c

CFLAGS += -pedantic -I. -Imodel -Iview -Icontroller -Iserial -I../lab1 -I../lab2 -I../lab3 -I../lab4 -I../lab5

RM = rm -f

DPADD += ${LIBLCF} ../lab2/libtimer.a ../lab3/libkbc.a ../lab4/libmouse.a ../lab5/libgraphics.a
LDADD += serial.o rtc.o \
         initModel.o mapModel.o entityModel.o ghostModel.o gameModel.o effectModel.o fruitModel.o serialModel.o leaderboardModel.o \
         view.o gameView.o menuView.o pauseView.o settingsView.o endView.o mpSetupView.o leaderboardView.o \
         controller.o menuController.o pauseController.o settingsController.o endController.o \
         gameController.o mpSetupController.o serialController.o uiController.o leaderboardController.o \
         -L../lab2 -ltimer -L../lab3 -lkbc -L../lab4 -lmouse -L../lab5 -lgraphics -llcf

.include <minix.lcom.mk>

# proj depends on the lab libraries, so a fresh clone (where the .a files don't
# exist yet) builds them automatically via the recursive-make rules below before
# linking — no need to `make` each lab by hand first.
${PROG}: serial.o rtc.o \
         initModel.o mapModel.o entityModel.o ghostModel.o gameModel.o effectModel.o fruitModel.o serialModel.o leaderboardModel.o \
         view.o gameView.o menuView.o pauseView.o settingsView.o endView.o mpSetupView.o leaderboardView.o \
         controller.o menuController.o pauseController.o settingsController.o endController.o \
         gameController.o mpSetupController.o serialController.o uiController.o leaderboardController.o \
         ../lab2/libtimer.a ../lab3/libkbc.a ../lab4/libmouse.a ../lab5/libgraphics.a

# Build each device library from its lab directory (only if it's missing).
../lab2/libtimer.a:
	cd ../lab2 && ${MAKE} lib

../lab3/libkbc.a:
	cd ../lab3 && ${MAKE} libkbc.a

../lab4/libmouse.a:
	cd ../lab4 && ${MAKE} libmouse.a

../lab5/libgraphics.a:
	cd ../lab5 && ${MAKE} libgraphics.a

serial.o: serial/serial.c serial/serial.h serial/uart.h
	${CC} ${CFLAGS} -c serial/serial.c -o serial.o

rtc.o: ../lab1/rtc.c ../lab1/rtc.h
	${CC} ${CFLAGS} -c ../lab1/rtc.c -o rtc.o

serialController.o: controller/serialController.c controller/serialController.h serial/serial.h serial/uart.h model/model.h
	${CC} ${CFLAGS} -c controller/serialController.c -o serialController.o

uiController.o: controller/uiController.c controller/controllerInternal.h model/model.h view/layout.h
	${CC} ${CFLAGS} -c controller/uiController.c -o uiController.o

initModel.o: model/initModel.c model/model.h
	${CC} ${CFLAGS} -c model/initModel.c -o initModel.o

mapModel.o: model/mapModel.c model/model.h
	${CC} ${CFLAGS} -c model/mapModel.c -o mapModel.o

entityModel.o: model/entityModel.c model/entityModel.h model/model.h
	${CC} ${CFLAGS} -c model/entityModel.c -o entityModel.o

ghostModel.o: model/ghostModel.c model/model.h
	${CC} ${CFLAGS} -c model/ghostModel.c -o ghostModel.o

gameModel.o: model/gameModel.c model/model.h
	${CC} ${CFLAGS} -c model/gameModel.c -o gameModel.o

effectModel.o: model/effectModel.c model/model.h model/effects.h
	${CC} ${CFLAGS} -c model/effectModel.c -o effectModel.o

fruitModel.o: model/fruitModel.c model/model.h model/fruits.h
	${CC} ${CFLAGS} -c model/fruitModel.c -o fruitModel.o

serialModel.o: model/serialModel.c model/serialModel.h model/model.h
	${CC} ${CFLAGS} -c model/serialModel.c -o serialModel.o

leaderboardModel.o: model/leaderboardModel.c model/model.h
	${CC} ${CFLAGS} -c model/leaderboardModel.c -o leaderboardModel.o

view.o: view/view.c view/view.h view/viewInternal.h sprites/wall_tiles.h
	${CC} ${CFLAGS} -c view/view.c -o view.o

gameView.o: view/gameView.c view/viewInternal.h
	${CC} ${CFLAGS} -c view/gameView.c -o gameView.o

menuView.o: view/menuView.c view/viewInternal.h
	${CC} ${CFLAGS} -c view/menuView.c -o menuView.o

pauseView.o: view/pauseView.c view/viewInternal.h
	${CC} ${CFLAGS} -c view/pauseView.c -o pauseView.o

settingsView.o: view/settingsView.c view/viewInternal.h
	${CC} ${CFLAGS} -c view/settingsView.c -o settingsView.o

endView.o: view/endView.c view/viewInternal.h
	${CC} ${CFLAGS} -c view/endView.c -o endView.o

mpSetupView.o: view/mpSetupView.c view/viewInternal.h
	${CC} ${CFLAGS} -c view/mpSetupView.c -o mpSetupView.o

leaderboardView.o: view/leaderboardView.c view/viewInternal.h
	${CC} ${CFLAGS} -c view/leaderboardView.c -o leaderboardView.o

controller.o: controller/controller.c controller/controller.h controller/controllerInternal.h
	${CC} ${CFLAGS} -c controller/controller.c -o controller.o

menuController.o: controller/menuController.c controller/controllerInternal.h controller/controller.h model/model.h
	${CC} ${CFLAGS} -c controller/menuController.c -o menuController.o

pauseController.o: controller/pauseController.c controller/controllerInternal.h controller/controller.h model/model.h
	${CC} ${CFLAGS} -c controller/pauseController.c -o pauseController.o

settingsController.o: controller/settingsController.c controller/controllerInternal.h model/model.h
	${CC} ${CFLAGS} -c controller/settingsController.c -o settingsController.o

endController.o: controller/endController.c controller/controllerInternal.h model/model.h
	${CC} ${CFLAGS} -c controller/endController.c -o endController.o

gameController.o: controller/gameController.c controller/controller.h controller/controllerInternal.h model/model.h
	${CC} ${CFLAGS} -c controller/gameController.c -o gameController.o

mpSetupController.o: controller/mpSetupController.c controller/controllerInternal.h model/model.h
	${CC} ${CFLAGS} -c controller/mpSetupController.c -o mpSetupController.o

leaderboardController.o: controller/leaderboardController.c controller/controllerInternal.h model/model.h
	${CC} ${CFLAGS} -c controller/leaderboardController.c -o leaderboardController.o
