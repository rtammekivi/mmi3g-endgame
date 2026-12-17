#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "flexgps.h"

struct FlexGPS_SioCfg {
    int debugOn;
    int waitMs;
    unsigned int resetMode;
};

extern char *FlexGPS_SioName __asm__("d_08092c80");
extern char *FlexGPS_DbgName __asm__("d_08092c84");
extern char *FlexGPS_CfgName __asm__("d_08092d38");
extern char *FlexGPS_ConfigFile __asm__("d_0808e634");
extern int DbgLvl __asm__("d_08092c78");
extern struct FlexGPS_SioCfg FlexGPS_SioCfg __asm__("d_08092c58");

void hb_error(const char *fmt, ...);
void hb_info(const char *fmt, ...);

int FlexGPS_ParseOptions(int argc, char *argv[]) __asm__("FUN_0804c720");

int FlexGPS_ParseOptions(int argc, char *argv[])
{
    int c;
    int ret = 0;
    register int (*go)(int, char *const *, const char *) __asm__("r12") = getopt;

    FlexGPS_SioCfg.debugOn = 0;
    DbgLvl = 0;
    FlexGPS_SioCfg.waitMs = 0;
    FlexGPS_SioCfg.resetMode = 0;
    while (optind < argc) {
        while ((c = go(argc, argv, "nvVc:r:d:t:g:D:")) != -1) {
            switch (c) {
            case 'D':
                if (optarg == NULL)
                    break;
                if (FlexGPS_ConfigFile != NULL) {
                    strcpy(FlexGPS_ConfigFile, optarg);
                    hb_info("GPS dynamic config path is %s", FlexGPS_CfgName);
                } else {
                    hb_error("Gps dynamic config path pointed to zero");
                    ret = -1;
                }
                break;
            case 'V':
                FlexGPS_SioCfg.debugOn = 1;
                break;
            case 'c':
                if (optarg == NULL)
                    break;
                if (FlexGPS_SioName != NULL) {
                    strcpy(FlexGPS_SioName, optarg);
                    hb_info("GPS sio device is set to %s", FlexGPS_SioName);
                } else {
                    hb_error("Gps sio devicename pointed to zero - use default devicename");
                    ret = -1;
                }
                break;
            case 'd':
                if (optarg == NULL)
                    break;
                if (FlexGPS_DbgName != NULL) {
                    strcpy(FlexGPS_DbgName, optarg);
                } else {
                    hb_error("Debug devicename pointed to zero - use default devicename");
                    ret = -1;
                }
                break;
            case 'g':
                if (optarg == NULL)
                    break;
                if (FlexGPS_CfgName != NULL) {
                    strcpy(FlexGPS_CfgName, optarg);
                    hb_info("GPS config path is %s", FlexGPS_CfgName);
                } else {
                    hb_error("Gps config path pointed to zero");
                    ret = -1;
                }
                break;
            case 'n':
                *(volatile int *)&g_FlexGPS.mode = 6;
                hb_info("start driver in standard NMEA mode - parameter -n");
                break;
            case 'r':
                FlexGPS_SioCfg.resetMode = atoi(optarg);
                hb_info("Driver was started with boot mode parameter -r%d (0=Flash, 1=ROM)", FlexGPS_SioCfg.resetMode);
                if (FlexGPS_SioCfg.resetMode > 1) {
                    hb_info("start driver Boot mode parameter set to %d (0=Flash, 1= ROM)", FlexGPS_SioCfg.resetMode);
                    FlexGPS_SioCfg.resetMode = 0;
                }
                break;
            case 't':
                if (optarg != NULL && atoi(optarg) > 10 && atoi(optarg) < 2000)
                    FlexGPS_SioCfg.waitMs = atoi(optarg);
                else
                    FlexGPS_SioCfg.waitMs = 50;
                hb_error("Config delay =%d", FlexGPS_SioCfg.waitMs);
                break;
            case 'v':
                DbgLvl++;
                break;
            }
        }
    }
    if (*FlexGPS_DbgName == 0)
        strcpy(FlexGPS_DbgName, "/dev/null");
    if (*FlexGPS_SioName == 0) {
        strcpy(FlexGPS_SioName, "/dev/ser2");
        hb_info("use default gps sio devicename %s", FlexGPS_SioName);
    }
    return ret;
}
