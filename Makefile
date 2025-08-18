PRJ_PATH = $(shell pwd)
HW_PATH = ${HW_DES}/${HW_NUM}/${HW_SYS}

INCLUDE = -Isrc/hw/${HW_PATH}/

HAL_LIBS = sys io

OBJ_PATH = ${PRJ_PATH}/obj/${HW_PATH}
LIB_PATH = ${PRJ_PATH}/lib/${HW_PATH}

include src/hw/${HW_PATH}/Makefile

build-dir:
	mkdir -p ${OBJ_PATH}
	mkdir -p ${LIB_PATH}

${HAL_LIBS}: build-dir
	make -C src/$@ all
	mv src/$@/obj/*.o ${OBJ_PATH}
	mv src/$@/$@.a ${LIB_PATH}

all: ${HAL_LIBS} 
	${CC} ${CFLAGS} -D_LANG_C_ ${INCLUDE} -c src/hw/${HW_PATH}/hw.c -o ${OBJ_PATH}/hw.o
	${CC} ${CFLAGS} -D_LANG_C_ ${INCLUDE} -c src/HAL.c -o ${OBJ_PATH}/HAL.o
	${AR} rcs ${LIB_PATH}/HAL.a ${OBJ_PATH}/*.o

clean:
	rm -rf ${OBJ_PATH}
	rm -rf ${LIB_PATH}

clean-all:
	rm -rf obj/
	rm -rf lib/