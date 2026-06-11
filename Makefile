# fdo-c89 - C89 FDO codec for A/UX and modern hosts
#
# Host (Mac/Linux):
#   make test        - build and run host tests (uses modern cc)
#   make clean
#
# On A/UX (SE/30 or QEMU guest):
#   Use the native cc or gcc 2.7.2.3.
#   Example:
#     cc -I. -o fdo_test fdo_test.c fdo.c
#     ./fdo_test
#
# The codec is pure computation (no sockets, no syscalls in the core).
# It follows the K&R-in-.c / ANSI-prototypes-in-.h pattern from
# se30/auxagent so it builds with the old compiler while remaining
# readable.
#
# "Compiler" here means fdo_compile_frames (encode list of frames to bytes).
# "Decompiler" means fdo_decode (bytes to list of frames).
# 1:1 byte parity is verified for full-style outputs against the Java
# reference (and logical roundtrips for any style).

CC      ?= cc
CFLAGS  ?= -O -Wall -Werror
# For very old cc drop -Werror and maybe -Wall.

.PHONY: test clean selftest

test: fdo_test
	./fdo_test

fdo_test: fdo_test.c fdo.c fdo.h
	$(CC) $(CFLAGS) -I. fdo_test.c fdo.c -o $@

# Quick smoke without the full test driver
selftest: fdo_test
	@echo "Selftest is included in the normal test run."

clean:
	rm -f fdo_test *.o
