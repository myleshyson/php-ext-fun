#!/usr/bin/env sh
EXT_PATH=$1

if [ -z "$EXT_PATH" ]; then
    echo "Error: EXT_PATH argument is required"
    echo "Usage: $0 /path/to/extension"
    exit 1
fi

if [ -d "$EXT_PATH/build" ]
then
    rm -rf "$EXT_PATH/build"
fi

frankenphp extension-init $EXT_PATH/stringext.go || exit 1

# Get our preamble
sed -n '1,/^import "C"$/p' $EXT_PATH/stringext.go > /tmp/preamble.txt

# Remove generated preamble and prepend our preamble
sed '1,/^import "C"$/d' $EXT_PATH/build/stringext.go | cat /tmp/preamble.txt - > /tmp/stringext_fixed.go

# the file dawg
mv /tmp/stringext_fixed.go $EXT_PATH/build/stringext.go

cp $EXT_PATH/go.mod $EXT_PATH/go.sum $EXT_PATH/helper.h $EXT_PATH/helper.c $EXT_PATH/build/

(cd $EXT_PATH/build && go mod tidy)

build-frank --with example.com/example/build=$EXT_PATH/build
