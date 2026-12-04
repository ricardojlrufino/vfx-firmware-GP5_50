CC = gcc
CFLAGS = -O2 -g -std=c11 -Wall -Wextra -Werror -fPIC
export TMPDIR := $(CURDIR)/tests/build
export PYTHONDONTWRITEBYTECODE := 1
export LD_PRELOAD :=
.PHONY: all test clean
all: libnds32.so
libnds32.so: nds32.c nds32.h exec32.c decode.c decode.h
	mkdir -p tests/build
	$(CC) $(CFLAGS) -shared nds32.c exec32.c decode.c -o $@
test: all
	python3 tests/run_tests.py
clean:
	$(RM) libnds32.so

.PHONY: sanitize
sanitize:
	mkdir -p tests/build
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined -fno-sanitize-recover=all -static-libasan tests/decoder_safety.c decode.c -o tests/build/decoder-safety
	./tests/build/decoder-safety > tests/build/decoder-safety-report.json
	cat tests/build/decoder-safety-report.json
