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

# this is how you generate the necessary c code from your go code.
frankenphp extension-init $EXT_PATH/stringext.go || exit 1

# as of 1.9.1, frankenphp is very experimental/buggy in respect to extension development.
# so after generating our extension, we need to fix some issues with the generated code.

# The generated code removes c preamble comments from the final build.
# this breaks our extension since we need to reference certain c functions in our go code.
# so what we're doing here is taking our c preamble, and inserting it into the generated go file.

# Get our preamble
sed -n '1,/^import "C"$/p' $EXT_PATH/stringext.go > /tmp/preamble.txt

# Remove generated preamble and prepend our preamble
sed '1,/^import "C"$/d' $EXT_PATH/build/stringext.go | cat /tmp/preamble.txt - > /tmp/stringext_fixed.go

# apply our changes
mv /tmp/stringext_fixed.go $EXT_PATH/build/stringext.go

# monky patch fix til frankenphp gets this fixed!
# There's a type mismatch in the generated stringext.c file for our SetPath method.
# frankenphp generates a wrapper function called setPath_wrapper. Its responsible for taking the argument
# from php, getting the golang object (DirectorySeparator), and calling the proper method on it (SetPath)
# the problem is in stringext.c, it typehints (int)path to the second argument for some reason. here
# we're just removing that (int) typehint so ultimately our Setpath method properly gets a *C.zend_string
sed -i 's/(int)path/path/g' $EXT_PATH/build/stringext.c

# The docs aren't super clear about this, but when working locally you need for your "build" directory to have
# a go.mod file. otherwise xcaddy will error complaining that your module path isn't actually a go module. we
# also need to copy over our c files to the build directory.
cp $EXT_PATH/go.mod $EXT_PATH/go.sum $EXT_PATH/helper.h $EXT_PATH/helper.c $EXT_PATH/build/

# another bug in frankenphp. its generated code relies on runtime/cgo, but doesn't include the import.
# here we're installing a tool to automatically include import statements and running it, then calling
# go mod tidy to make sure everything is included.
(cd $EXT_PATH/build && go install golang.org/x/tools/cmd/goimports@latest && goimports -w $EXT_PATH/build/stringext.go && go mod tidy)

# finally, build frankenphp with our fixed extension!
build-frank --with example.com/example/build=$EXT_PATH/build
