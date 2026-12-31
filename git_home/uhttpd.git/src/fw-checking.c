/*
 * Firmware checking
 *
 * According Spec v13 page 202:
 * For the FW checking frequency, use this definition.
 * 1. Check after each power cycle.
 * 2. If continue to be powered on, check once every week at 10:00pm + a random number
 *    of minutes between 0~59 (to avoid all routers hitting the auto update server at
 *    exactly the same time) on the week day determined by the last digit of S/N: 0, 1
 *    and 2 on Monday, 3 and 4 on Tuesday, 5 and 6 on Wednesday, 7 and 8 on Thursday, 9
 *    and A on Friday, B and C on Saturday, D, E and F on Sunday (again, this is to spread
 *    the time when router checks firmware). This date & time is based on the local time
 *    zone set on the Security / Schedule page.
 */

#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

#define NETGEAR_DOMAIN "www.netgear.com"
#define FWC_PING "/tmp/fwcheck_ping"

static char *check_fw_cmd = NULL;
static char *get_sn_cmd = NULL;
static char *sn_file = NULL;
static char *tz_name = NULL;

static void __nprintf(const char *fmt, ...)
{
	va_list ap;
	static FILE *filp;

	if ((filp == NULL) && (filp = fopen("/dev/console", "a")) == NULL)
		return;

	va_start(ap, fmt);
	vfprintf(filp, fmt, ap);
	fputs("\n", filp);
	va_end(ap);
}

int network_up()
{
    char cable_st[512],ppp_st[512];
    char *pro=config_get("wan_proto");
    if((strcmp(pro,"dhcp")==0) || (strcmp(pro,"static")==0))
    {
        FILE *cable_fp=fopen("/tmp/port_status","r");
        if( cable_fp !=NULL )
        {
            fgets(cable_st,sizeof(cable_st),cable_fp);
            fclose(cable_fp);
            if(strcmp(cable_st,"1")==0)
                return 1;
            else
                return 0;
        }
        else
            return 0;
    }
    if((strcmp(pro,"pptp")==0)||(strcmp(pro,"pppoe")==0)||(strcmp(pro,"l2tp")==0))
    {
        FILE *cable_fp=fopen("/tmp/port_status","r");
        FILE *ppp_fp=fopen("/tmp/ppp/ppp0-status","r");
        if(cable_fp !=NULL && ppp_fp != NULL)
        {
            fgets(cable_st,sizeof(cable_st),cable_fp);
            fgets(ppp_st,sizeof(ppp_st),ppp_fp);
            fclose(ppp_fp);
            fclose(cable_fp);
            if((strcmp(cable_st,"1")==0)&& (strcmp(ppp_st,"1")==0))
                return 1;
            else
                return 0;
        }
        else return 0;
    }
}
//if internet_ping return 0 mean network have issue,return 1 mean network is ok
int internet_check()
{
    char line[128];
    char cmd[128];
    int result=0;
    FILE *fp;
    sprintf(cmd, "ping -c 4 " NETGEAR_DOMAIN " > " FWC_PING);
    system(cmd);
    fp = fopen(FWC_PING, "r");
    if(fp == NULL)  return 0;
    while(fgets(line,sizeof(line),fp)){
        /*If string "ttl" is not exist in file  means ping fail return 0*/
        if( strstr(line,"ttl") != NULL){
            result = 1;
            break;
        }
    }
    fclose(fp);
    unlink(FWC_PING);
    if(result==1)
        fprintf(stderr, "AUTO FW CHECK: network is ok\n");
    else 
        fprintf(stderr, "AUTO FW CHECK: network is fail and please check you network\n");
    return result;
}

static void fw_checking()
{
	FILE *fp;
	char buf[64];
	int i;
	long sn=0;
	long expect_time = 0, important_time = 0;
	long current_time = 0;
	long diff_time = 0;
	int important_check = 0;

	time_t now;
	struct tm *tm;
	char *p;
	char save_time[64];

	enum weekday{sunday, monday, tuesday, wednesday, thursday, friday, saturday};
	enum weekday week_day;

	if( fork() != 0)
	{
		return;
	}

	/*1. Check after each power cycle */
	for(i=0; i<9; i++)
	{//for bug58012 Auto upgrade detect when DUT boot up did not work
		if(network_up())
		{
			if(strcmp(config_get("dns_hijack"),"1")==0)
			{
				fprintf(stderr, "AUTO FW CHECK: power cycle\n");
				system("touch /tmp/bootup_auto_check");
                		system("net-cgi -c");
		                break;
            		}else{
				int net_c=internet_check();
                		if(net_c==1)
		                {
					fprintf(stderr, "AUTO FW CHECK: power cycle\n");
					system("touch /tmp/bootup_auto_check");
		                        system("net-cgi -c");
		                        break;
		                }
		        }
		}
		sleep(15);
	}
	__nprintf("AUTO FW CHECK: power cycle");
	//system(check_fw_cmd);

	/* 2 if continuing to be powered on, check once every week at 10:00 pm + 
	   a random number of minutes between 0~59 on the week day determined 
	   by the last digit of S/N */

	// get week day
	buf[0]='\0';
	if ( sn_file != NULL )
	{
		if ((fp = fopen(sn_file, "r")) == NULL && get_sn_cmd != NULL)
		{
			if ((fp = popen(get_sn_cmd, "r"))!= NULL)
			{
				fgets(buf, sizeof(buf)-1, fp);
				pclose(fp);
			}
		}
		else
		{
			fgets(buf, sizeof(buf)-1, fp);
			fclose(fp);
		}
	}

	for(i = strlen(buf)-1; i>=0; i--)
	{//get the last digit
		if( buf[i] >= '0' && buf[i] <= '9')
		{
			sn=buf[i]-48;
			break;
		}
		else if( buf[i] >= 'A' && buf[i] <= 'F')
		{
			sn=buf[i]-55;
			break;
		}
		else if( buf[i] >= 'a' && buf[i] <= 'f')
		{
			sn=buf[i]-87;
			break;
		}

	}

	switch(sn){
		case 0:
		case 1:
		case 2: week_day=monday; break;
		case 3:
		case 4: week_day=tuesday; break;
		case 5:
		case 6: week_day=wednesday; break;
		case 7:
		case 8: week_day=thursday; break;
		case 9:
		case 10: week_day=friday; break;
		case 11:
		case 12: week_day=saturday; break;
		case 13:
		case 14:
		case 15:
		default:week_day=sunday;
	}
	__nprintf("week_day == %d", week_day);
	//expect time is 10:00(pm) + random number between 0-59
	srand((int)time(0));

	while(1)
	{/* check current time every half hour. */
		#define HALF_HOUR	30*60
		#define TWO_HOUR	120*60
		sleep(HALF_HOUR);

		p = config_get(tz_name);
		time(&now);
		setenv("TZ", p, 1);
		tm = localtime(&now);
		//fprintf(stderr, "tm->tm_wday == %d\n", tm->tm_wday);
		if(tm->tm_wday == week_day)
		{
			//fprintf(stderr, "tm_wday == week_day\n");
			current_time = (long)tm->tm_hour*60*60+(long)tm->tm_min*60+(long)tm->tm_sec;
			expect_time = 22*60*60+ (rand()%60)*60;
			important_time = 1*60*60 + (rand()%60)*180;

			sprintf(save_time, "%ld", expect_time);
			config_set("fw_weekly_check_time", save_time);
			sprintf(save_time, "%ld", important_time);
			config_set("fw_weekly_important_time", save_time);

			if((expect_time - current_time) < (important_time - current_time)) {
				diff_time = expect_time - current_time;
				important_check = 0;
			}
			else {
				diff_time = important_time - current_time;
				important_check = 1;
			}//printf(stedrr, "diff_time ==%ld\n", diff_time);

			if(diff_time == 0)
			{
				__nprintf("AUTO FW checking: once a week");
				if(important_check == 1)
					system("net-cgi -i");
				else
					system("net-cgi -c");
			}
			else if(diff_time < TWO_HOUR && diff_time > 0 )
			{
				__nprintf("AUTO FW will check after %ld seconds", diff_time);
				sleep(diff_time);
				__nprintf("AUTO FW checking: once a week");
				if(important_check == 1)
					system("net-cgi -i");
				else
					system("net-cgi -c");

			}
		}
	}
}

static void usage(void)
{
	__nprintf("Usage: fw-checking <option> ...\n"
			"<options>:\n"
			"	-c <cmd>	The command of checking new firmware\n"
			"	-g <cmd>	The command of get serial number\n"
			"	-s <file>	The serial file\n"
			"	-t <name>	The config name of time zone\n"
			"       -h              printf this message.\n"
	       );
}

int main (int argc, char **argv)
{

	int opt;

	while ((opt = getopt(argc, argv, "f:c:g:s:t:h")) != -1) {
		switch (opt) {
			case 'c':
				check_fw_cmd = strdup(optarg);
				break;
			case 'g':
				get_sn_cmd = strdup(optarg);
				break;
			case 's':
				sn_file = strdup(optarg);
				break;
			case 't':
				tz_name = strdup(optarg);
				break;
			case 'h':
			default:
				usage();
		}
	}

	if (!check_fw_cmd || (!get_sn_cmd && !sn_file) || !tz_name) {
		__nprintf("Must spully all compulsory arguments, exit!");
		return -1;
	}
	__nprintf("check new firmware comand:	%s\n"
		"get serial number command:	%s\n"
		"serial number file:		%s\n"
		"time zone name:		%s\n",
		check_fw_cmd, get_sn_cmd, sn_file, tz_name);

	fw_checking();
	return 1;
}
