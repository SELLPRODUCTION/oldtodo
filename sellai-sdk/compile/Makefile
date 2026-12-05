CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -Isrc -O2 -MMD -MP
OBJ = $(SRC:%.c=out/obj/%.o)
-include $(OBJ:.o=.d)
ifeq ($(OS),Windows_NT)
LDLIBS = -lws2_32
EXE = .exe
else
LDLIBS =
EXE =
endif
lib: out/libsellai.a
out/libsellai.a: $(OBJ)
	ar rcs $@ $(OBJ)
out/obj/%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
host: out/sellai-host$(EXE)
out/sellai-host$(EXE): main.c out/libsellai.a
	$(CC) $(CFLAGS) main.c out/libsellai.a $(LDLIBS) -o $@
test: out/sdk-tests$(EXE)
out/sdk-tests$(EXE): $(TESTSRC) out/libsellai.a
	$(CC) $(CFLAGS) $(TESTSRC) out/libsellai.a $(LDLIBS) -o $@
clean:
	rm -rf out
.PHONY: lib host test clean