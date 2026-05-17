#!/bin/sh

set -xe

SOURCE="build.c"
OUTPUT="arena.exe"

CC=gcc

INCLUDE="-I./include"
CFLAGS="-Wall -Wextra -g"

$CC $INCLUDE $CFLAGS $SRC $SOURCE -o $OUTPUT