#!/usr/bin/env sh
WITH_ARGS=""

#
while [ $# -gt 0 ]; do
    case "$1" in
        --with)
            WITH_ARGS="$WITH_ARGS --with $2"
            shift 2
            ;;
        *)
            echo "Unknown argument: $1"
            echo "Usage: $0 [--with module1 --with module2=/path/to-module"
            exit 1
            ;;
    esac
done

# some notes:
#
# Saying we want to compile with cgo enabled. frankenphp is a cgo package so we need to build it with this option.
# CGO_ENABLED=1
#
# -ldflags='-w -s': omits some debug information in the final binary.
# -tags=nobadger,nomysql,nopgx: go specific flags to exclude database driver code from the binary.
# XCADDY_GO_BUILD_FLAGS="-ldflags='-w -s' -tags=nobadger,nomysql,nopgx" \

CGO_ENABLED=1 \
XCADDY_GO_BUILD_FLAGS="-ldflags='-w -s' -tags=nobadger,nomysql,nopgx" \
xcaddy build \
--output frankenphp \
--with github.com/dunglas/frankenphp/caddy \
--with github.com/dunglas/mercure/caddy \
--with github.com/dunglas/vulcain/caddy \
$WITH_ARGS \
&& mv frankenphp /usr/local/bin/frankenphp
