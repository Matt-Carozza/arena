#!/bin/sh
set -xe

# Configuration
LIB_NAME="arena"
SRC_DIR="src"
INC_DIR="include"
INSTALL_PREFIX="/ucrt64"

# 1. Clean up old builds
rm -f ${SRC_DIR}/*.o ${SRC_DIR}/lib${LIB_NAME}.a

# 2. Compile all .c files in the src directory to .o files
for file in ${SRC_DIR}/*.c; do
    gcc -I${INC_DIR} -O2 -Wall -Wextra -c "$file" -o "${file%.c}.o"
done

# 3. Package all generated .o files into the static library
ar rcs ${SRC_DIR}/lib${LIB_NAME}.a ${SRC_DIR}/*.o

# 4. Automate the global system installation (Optional)
echo "Installing library to system folders..."
cp ${SRC_DIR}/lib${LIB_NAME}.a ${INSTALL_PREFIX}/lib/
cp ${INC_DIR}/*.h ${INSTALL_PREFIX}/include/