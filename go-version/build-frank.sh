#!/usr/bin/env sh
WITH_ARGS=""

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

# Print debug information
echo "=== Build Configuration ==="
echo "CGO_ENABLED=1"
echo "XCADDY_GO_BUILD_FLAGS=-ldflags='-w -s' -tags=nobadger,nomysql,nopgx"
echo "CGO_CFLAGS=$(php-config --includes)"
echo "CGO_LDFLAGS=-L$PHP_PATH/lib $(php-config --ldflags) $(php-config --libs)"
echo ""
echo "=== Final xcaddy command ==="
echo "xcaddy build \\"
echo "  --output frankenphp \\"
echo "  --with github.com/dunglas/frankenphp/caddy \\"
echo "  --with github.com/dunglas/mercure/caddy \\"
echo "  --with github.com/dunglas/vulcain/caddy \\"
echo "  $WITH_ARGS"
echo "==========================="
echo ""

CGO_ENABLED=1 \
XCADDY_GO_BUILD_FLAGS="-ldflags='-w -s' -tags=nobadger,nomysql,nopgx" \
xcaddy build \
--output frankenphp \
--with github.com/dunglas/frankenphp/caddy \
--with github.com/dunglas/mercure/caddy \
--with github.com/dunglas/vulcain/caddy \
$WITH_ARGS \
&& mv frankenphp /usr/local/bin/frankenphp
