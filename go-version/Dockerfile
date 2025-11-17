FROM composer/composer:latest-bin AS composer_builder

FROM ubuntu:latest

COPY --from=composer_builder /composer /usr/local/bin/composer

# Install golang and PHP build dependencies.
RUN set -eux; \
    apt update -y && apt install -y git curl build-essential autoconf re2c bison flex gdb libtool make pkgconf valgrind libxml2-dev libsqlite3-dev libopenblas-dev openssl libssl-dev zip unzip cmake

# Install golang
RUN set -eux; \
    curl -L -o go.tar.gz https://go.dev/dl/go1.25.4.linux-arm64.tar.gz; \
    rm -rf /usr/local/go; \
    tar -C /usr/local -xzf go.tar.gz; \
    rm go.tar.gz

ENV PATH=$PATH:/usr/local/go/bin
ENV GOPATH=/root/go
ENV PATH=$PATH:$GOPATH/bin

# Install xcaddy
# @link https://github.com/caddyserver/xcaddy
RUN set -eux; \
    apt install -y debian-keyring debian-archive-keyring apt-transport-https; \
    curl -1sLf 'https://dl.cloudsmith.io/public/caddy/xcaddy/gpg.key' | gpg --dearmor -o /usr/share/keyrings/caddy-xcaddy-archive-keyring.gpg; \
    curl -1sLf 'https://dl.cloudsmith.io/public/caddy/xcaddy/debian.deb.txt' | tee /etc/apt/sources.list.d/caddy-xcaddy.list; \
    apt update -y; \
    apt install -y xcaddy


WORKDIR /app

# Get PHP src files from github
RUN curl -o php-src.tar.gz https://www.php.net/distributions/php-8.4.14.tar.gz && mkdir -p php-src && tar -xvzf php-src.tar.gz -C php-src --strip-components=1 && rm php-src.tar.gz

ENV PHP_PATH=/app/php-build
ENV COMPOSER_PHP_PATH $PHP_PATH/bin/php

# Build PHP from source
RUN set -eux; \
    cd php-src; \
    ./buildconf --force; \
    ./configure --enable-debug --prefix=$PHP_PATH --with-config-file-scan-dir=$PHP_PATH/etc --enable-embed --enable-opcache --enable-zts --disable-zend-signals --enable-zend-max-execution-timers --with-openssl; \
    make -j$(nproc); \
    make install; \
    mkdir -p $PHP_PATH/etc; \
    touch $PHP_PATH/etc/php.ini; \
    cat <<EOF > $PHP_PATH/etc/php.ini
date.timezone=GMT
max_execution_time=30
memory_limit=128M

error_reporting=E_ALL | E_STRICT ; catch all error and warnings
display_errors=1
log_errors=1

zend_extension=opcache.so
opcache.enable=1
opcache.enable_cli=1
opcache.protect_memory=1
EOF

ENV PATH=$PATH:$PHP_PATH/bin:/usr/local/bin
ENV LD_LIBRARY_PATH=$PHP_PATH/lib:/usr/local/lib:$LD_LIBRARY_PATH
ENV GEN_STUB_SCRIPT=/app/php-src/build/gen_stub.php

# Include watcher. this is necessary to build frankenphp unless you pass an option to not worry about it.
RUN set -eux; \
    git clone https://github.com/e-dant/watcher.git; \
    cd watcher; \
    cmake -S . -B out; \
    cmake --build out --config Release; \
    cmake --install out; \
    ldconfig

# docker "hack" to allow dynamic env values
COPY ./envwrapper /usr/local/bin/envwrapper

# helper to build franken php since its a lot to type out each time
COPY ./build-frank.sh /usr/local/bin/build-frank
RUN chmod +x /usr/local/bin/envwrapper /usr/local/bin/build-frank

# helper to build our php extension. mainly because frankenPHP extension development is very experimental/buggy as of 1.9.1
COPY ./build-ext.sh /usr/local/bin/build-ext
RUN chmod +x /usr/local/bin/build-ext

COPY sdphp /app/sdphp

RUN envwrapper build-frank

RUN envwrapper build-ext /app/sdphp

ENTRYPOINT ["envwrapper"]
