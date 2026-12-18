#include <pthread.h>
#include <string.h>
#include <time.h>
#include "flexgps.h"

extern unsigned long FlexGPS_Seed __asm__("d_0808d6d8");

int GPS_GetExt_GPSAntState(int arg);
void FlexGPS_NMEA_TelegrammEmpfangen(unsigned int ts, const char *msg, int len);

void *FlexGPSExtAntennaStateThread(void *arg)
{
    char tel[64];
    struct timespec ts;
    int last;
    int cnt = 0;
    int st;

    DbgLvlOut(DbgFd, DbgLvlInfo + 1, " FlexGPSExtAntennaStateThread thread is %d\n", pthread_self());
    last = 1;
    for (;;) {
        cnt++;
        st = GPS_GetExt_GPSAntState(0);
        if (st == -1)
            g_FlexGPS.extAntState = 1;
        else
            g_FlexGPS.extAntState = st;
        st = g_FlexGPS.extAntState;
        if (st == 4)
            strcpy(tel, "GPTXT,01,01,02,ANTSTATUS=OPEN*2B");
        else if (st == 3)
            strcpy(tel, "GPTXT,01,01,02,ANTSTATUS=SHORT*6D");
        else if (st == 2)
            strcpy(tel, "GPTXT,01,01,02,ANTSTATUS=OK*3B");
        else {
            strcpy(tel, "GPTXT,01,01,02,ANTSTATUS=DONTKNOW*xx");
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, " ExtAntennestate is %s\n", tel);
        }
        st = g_FlexGPS.extAntState;
        if (last != st || cnt == 10) {
            last = st;
            cnt = 0;
            DbgLvlOut(DbgFd, DbgLvlInfo, " ExtAntennestate telegramm is %s\n", tel);
            FlexGPS_NMEA_TelegrammEmpfangen(0, tel, strlen(tel) + 1);
        }
        ts.tv_sec = 1;
        ts.tv_nsec = 0;
        nanosleep(&ts, NULL);
    }
}

unsigned long FlexGPS_rand(void)
{
    unsigned long r = FlexGPS_Seed;
    unsigned long x = (r >> 1) | (r << 31);
    unsigned long y;

    y = x + ((x & 0xff0000) >> 16);
    y -= ((y >> 8) & 0xff) << 16;
    FlexGPS_Seed = y;
    return r;
}

void FlexGPS_srand(unsigned long x)
{
    unsigned long y;

    x = (x >> 1) | (x << 31);
    y = x + ((x & 0xff0000) >> 16);
    y -= ((y >> 8) & 0xff) << 16;
    FlexGPS_Seed = y;
}
