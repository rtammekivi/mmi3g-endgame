#include "hbsystime.h"

int main(int argc, char *argv[])
{
    struct timespec ts;
    struct tm *tm;

    if (hb_clock_gettime(&ts) == 0) {
        tm = localtime(&ts.tv_sec);
        printf("%4.4d%2.2d%2.2d_%2.2d%2.2d%2.2d\n", tm->tm_year + 1900, tm->tm_mon + 1, tm->tm_mday,
               tm->tm_hour, tm->tm_min, tm->tm_sec);
    } else {
        printf("cannot get system time\n");
    }
    return 0;
}
