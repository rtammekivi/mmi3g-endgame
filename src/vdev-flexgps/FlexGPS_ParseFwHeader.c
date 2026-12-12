#include <arpa/inet.h>
#include "flexgps.h"

struct FlexGPS_FwHeader {
    char magic[4];
    char ver[2];
    char pad6[20 - 6];
    unsigned long loaderOff;
    unsigned long loaderLen;
    char pad1c[36 - 28];
    unsigned long fwOff;
    unsigned long fwLen;
};

int FlexGPS_ParseFwHeader(const struct FlexGPS_FwHeader *hdr, struct FlexGPS_UpdateInfo *u)
{
    const char *p;

    if (hdr == NULL || u == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "illegal header");
        return -1;
    }
    p = (const char *)hdr;
    if (p[0] != 'G' || p[1] != 'P' || p[2] != 'S' || p[3] != '3') {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "illegal header");
        return -1;
    }
    if (p[4] != 0 || p[5] != 1) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "illegal version");
        return -1;
    }
    u->pLoader = (const char *)hdr + ntohl(hdr->loaderOff);
    u->loaderLen = ntohl(hdr->loaderLen);
    u->pFirmware = (const char *)hdr + ntohl(hdr->fwOff);
    u->firmwareLen = ntohl(hdr->fwLen);
    return 0;
}
