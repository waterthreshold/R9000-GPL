#!/bin/sh

OPENSSL=$(which openssl)
KEY_FILE=uhttpd.key
CRT_FILE=uhttpd.crt
CRT_CONF=./crtconfig.conf


$OPENSSL req -x509 -nodes -days 3650 -newkey rsa:2048 -keyout $KEY_FILE -out $CRT_FILE -config $CRT_CONF

