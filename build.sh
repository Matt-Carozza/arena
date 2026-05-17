#!/bin/sh

set -xe

SOURCE="build.c"
OUTPUT="arena.exe"

CC=gcc
CFLAGS="-Wall -Wextra -g"

$CC $CFLAGS $SOURCE -o $OUTPUT