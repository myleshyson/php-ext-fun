FROM composer/composer:latest-bin AS composer_builder

FROM ubuntu:latest
COPY --from=composer_builder /composer /usr/local/bin/composer

# Install golang and PHP build dependencies
RUN set -eux; \
    apt-get update -y && apt-get install -y git curl build-essential autoconf re2c bison flex gdb libtool make pkgconf valgrind libxml2-dev libsqlite3-dev libopenblas-dev openssl libssl-dev zip unzip

WORKDIR /app

# Get PHP src files from github
RUN curl -o php-src.tar.gz https://www.php.net/distributions/php-8.4.14.tar.gz && mkdir -p php-src && tar -xvzf php-src.tar.gz -C php-src --strip-components=1 && rm php-src.tar.gz

ENV PHP_PATH=/app/php-build
ENV COMPOSER_PHP_PATH $PHP_PATH/bin/php

# Build PHP from source
RUN set -eux; \
    cd php-src; \
    ./buildconf --force; \
    ./configure --enable-debug --prefix=$PHP_PATH --with-config-file-scan-dir=$PHP_PATH/etc --enable-cli --with-openssl; \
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

extension=sdphp.so
EOF

ENV PATH $PATH:$PHP_PATH/bin

COPY sdphp /app/sdphp

# install our extension
RUN cd sdphp && ./configure && make && make install
