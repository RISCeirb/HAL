CFILES = ${wildcard *.c}
SFILES = ${wildcard *.S}
CSRCS = ${patsubst %.c, %, ${CFILES}}
SSRCS = ${patsubst %.S, %, ${SFILES}}

INCLUDE = -I../hw/${HW_DES}/${HW_NUM}/${HW_SYS}/
INCLUDE += -I../

all: ${LIB}.a

${CSRCS}: ${CFILES}
	mkdir -p obj/
	${CC} $(CFLAGS) -D_LANG_C_ ${INCLUDE} -c $@.c -o obj/${LIB}-$@.o

${SSRCS}: ${SFILES}
	mkdir -p obj/
	${CC} $(CFLAGS) -c $@.S -o obj/${LIB}-$@.o

${LIB}.a: ${CSRCS} ${SSRCS}
	${AR} rcs $@ obj/*
