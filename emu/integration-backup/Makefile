CC = gcc
CFLAGS = -O2 -std=c11 -Wall -Wextra -Werror -fPIC
export TMPDIR := /tmp/claude-1000/s/610426720841/scratchpad
export PYTHONDONTWRITEBYTECODE := 1
export LD_PRELOAD :=
all: libnds32.so
execute.inc: build_exec.py
	python3 -B build_exec.py
libnds32.so: nds32.c nds32.h execute.inc
	$(CC) $(CFLAGS) -shared -o $@ nds32.c
.PHONY: all test
 test: libnds32.so
	python3 -B tests/test_all.py
