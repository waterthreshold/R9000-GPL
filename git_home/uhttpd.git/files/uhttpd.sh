#!/bin/sh

REALM=`/bin/cat /module_name | sed 's/\n//g'`
UHTTPD_BIN="/usr/sbin/uhttpd"
FW_CHECK_BIN="/usr/sbin/fw-checking"

uhttpd_stop()
{
	kill -9 $(pidof uhttpd)
	kill -9 $(pidof fw-checking)
}

uhttpd_start()
{
	$UHTTPD_BIN -h /www -r $REALM -x /cgi-bin -t 70 -p 0.0.0.0:80 -C /tmp/secure/etc/uhttpd.crt -K /tmp/secure/etc/uhttpd.key -s 0.0.0.0:443
	$FW_CHECK_BIN -c "net-cgi -c" -g "net-cgi -s" -s /tmp/Seria_Number -t time_zone
}

case "$1" in
	stop)
		uhttpd_stop
	;;
	start)
		uhttpd_start
	;;
	restart)
		uhttpd_stop
		uhttpd_start
	;;
	*)
		logger -- "usage: $0 start|stop|restart"
	;;
esac
