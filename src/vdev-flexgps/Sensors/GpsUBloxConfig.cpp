#include <stdio.h>
#include <string.h>
#include "navlibs.h"

namespace Sensors {

const char ubxConfigTag[] = "GPS-ATMEL-CONFIG";
const char ubxConfigDelimiters[] = "! \r\n";

const char *ubxConfig300 =
    "#!14!GPS-ATMEL-CONFIG!3.0.0 300!2008-08-27!41!11\n"
    "CFG-PRT - 06 00 14 00 00 00 00 00 C0 08 00 00 00 E1 00 00 00 00 00 00  00 00 00 00\n"
    "CFG-PRT - 06 00 14 00 02 00 00 00 D0 08 00 00 00 C2 01 00 07 00 03 00 00 00 00 00\n"
    "CFG-ANT - 06 13 04 00 07 00 00 00\n"
    "CFG-DAT - 06 06 02 00 00 00\n"
    "CFG-FXN - 06 0E 24 00 12 00 00 00 C0 D4 01 00 C0 D4 01 00 C0 27 09 00 C0 27 09 00 A0 8C 00 00 40 77 1B 00 00 00 00 00 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 01 01 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 01 02 00 01 00 00\n"
    "CFG-MSG - 06 01 06 00 01 03 00 01 01 00\n"
    "CFG-MSG - 06 01 06 00 01 04 00 01 00 00\n"
    "CFG-MSG - 06 01 06 00 01 06 00 01 01 00\n"
    "CFG-MSG - 06 01 06 00 01 08 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 01 11 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 01 12 00 01 00 00\n"
    "CFG-MSG - 06 01 06 00 01 20 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 01 21 00 01 00 00\n"
    "CFG-MSG - 06 01 06 00 01 22 00 01 01 00\n"
    "CFG-MSG - 06 01 06 00 01 30 00 01 01 00\n"
    "CFG-MSG - 06 01 06 00 01 31 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 01 32 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 02 10 00 00 01 00\n"
    "CFG-MSG - 06 01 06 00 02 11 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 02 20 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 02 21 00 01 01 00\n"
    "CFG-MSG - 06 01 06 00 0A 01 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 02 22 00 00 01 00\n"
    "CFG-MSG - 06 01 06 00 03 02 00 00 01 00\n"
    "CFG-MSG - 06 01 06 00 03 03 00 00 01 00\n"
    "CFG-MSG - 06 01 06 00 03 04 00 01 01 00\n"
    "CFG-MSG - 06 01 06 00 03 06 00 00 01 00\n"
    "CFG-MSG - 06 01 06 00 0A 01 00 01 01 00\n"
    "CFG-MSG - 06 01 06 00 0A 02 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0A 03 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0A 06 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0A 07 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0A 08 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0A 09 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0B 00 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0B 30 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0B 31 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0C 0C 00 00 01 00\n"
    "CFG-MSG - 06 01 06 00 0D 01 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0D 02 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 00 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 01 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 02 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 03 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 04 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 05 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 06 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 07 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 08 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F1 00 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F1 01 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F1 02 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F1 03 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F1 04 00 00 00 00\n"
    "CFG-NAV - 06 03 1C 00 03 03 10 18 14 05 00 3C 3C 14 E8 03 00 00 00 0F FA 00 FA 00 64 00 2C 01 0F 00 00 00\n"
    "CFG-NMEA - 06 17 04 00 00 23 00 00\n"
    "CFG-RATE - 06 08 06 00 E8 03 01 00 00 00\n"
    "CFG-RXM - 06 11 02 00 00 00\n"
    "CFG-SBAS - 06 16 08 00 00 00 01 00 00 00 00 00\n"
    "CFG-TM - 06 10 0C 00 1F 00 00 00 E8 03 00 00 00 00 00 00\n"
    "CFG-TP - 06 07 14 00 40 42 0F 00 A0 86 01 00 01 01 00 00 32 00 34 03 00 00 00 00\n"
    "CFG-RST - 06 04 04 00 00 00 02 00\n";

const char *ubxConfig304 =
    "#!14!GPS-ATMEL-CONFIG!3.1.0 304!2008-10-13!41!11\n"
    "CFG-PRT - 06 00 14 00 00 00 00 00 C0 08 00 00 00 E1 00 00 00 00 00 00  00 00 00 00\n"
    "CFG-PRT - 06 00 14 00 02 00 00 00 D0 08 00 00 00 C2 01 00 07 00 03 00 00 00 00 00\n"
    "CFG-ANT - 06 13 04 00 07 00 00 00\n"
    "CFG-DAT - 06 06 02 00 00 00\n"
    "CFG-FXN - 06 0E 24 00 12 00 00 00 C0 D4 01 00 C0 D4 01 00 C0 27 09 00 C0 27 09 00 A0 8C 00 00 40 77 1B 00 00 00 00 00 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 01 01 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 01 02 00 01 00 00\n"
    "CFG-MSG - 06 01 06 00 01 03 00 01 01 00\n"
    "CFG-MSG - 06 01 06 00 01 04 00 01 00 00\n"
    "CFG-MSG - 06 01 06 00 01 06 00 01 01 00\n"
    "CFG-MSG - 06 01 06 00 01 08 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 01 11 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 01 12 00 01 00 00\n"
    "CFG-MSG - 06 01 06 00 01 20 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 01 21 00 01 00 00\n"
    "CFG-MSG - 06 01 06 00 01 22 00 01 01 00\n"
    "CFG-MSG - 06 01 06 00 01 30 00 01 01 00\n"
    "CFG-MSG - 06 01 06 00 01 31 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 01 32 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 02 10 00 00 01 00\n"
    "CFG-MSG - 06 01 06 00 02 11 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 02 20 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 02 21 00 01 01 00\n"
    "CFG-MSG - 06 01 06 00 0A 01 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 02 22 00 00 01 00\n"
    "CFG-MSG - 06 01 06 00 03 02 00 00 01 00\n"
    "CFG-MSG - 06 01 06 00 03 03 00 00 01 00\n"
    "CFG-MSG - 06 01 06 00 03 07 00 01 01 00\n"
    "CFG-MSG - 06 01 06 00 03 06 00 00 01 00\n"
    "CFG-MSG - 06 01 06 00 0A 01 00 01 01 00\n"
    "CFG-MSG - 06 01 06 00 0A 02 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0A 03 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0A 06 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0A 07 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0A 08 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0A 09 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0B 00 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0B 30 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0B 31 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0C 0C 00 00 01 00\n"
    "CFG-MSG - 06 01 06 00 0D 01 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0D 02 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 00 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 01 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 02 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 03 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 04 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 05 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 06 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 07 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 08 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F1 00 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F1 01 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F1 02 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F1 03 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F1 04 00 00 00 00\n"
    "CFG-NAV2 - 06 1A 28 00 03 00 00 00 $InitialMinSV:%U1 03 10 02 $FixedAltitude:%U4 18 14 05 3C 00 01 00 00 FA 00 FA 00 64 00 2C 01 37 00 00 00 00 00 00 00 00 00 00 00\n"
    "CFG-NMEA - 06 17 04 00 00 23 00 00\n"
    "CFG-RATE - 06 08 06 00 E8 03 01 00 00 00\n"
    "CFG-RXM - 06 11 02 00 00 00\n"
    "CFG-RXMOSC - 06 0D 18 00 00 00 00 00 D8 59 00 00 50 C3 00 00 D0 07 F9 1E E8 03 98 3A B0 04 88 13 69 2A\n"
    "CFG-SBAS - 06 16 08 00 00 00 01 00 00 00 00 00\n"
    "CFG-TM - 06 10 0C 00 1F 00 00 00 E8 03 00 00 00 00 00 00\n"
    "CFG-TP - 06 07 14 00 40 42 0F 00 A0 86 01 00 01 01 00 00 32 00 34 03 00 00 00 00\n"
    "CFG-RST - 06 04 04 00 00 00 02 00\n";

const char *ubxConfig500 =
    "#!14!GPS-ATMEL-CONFIG!2.1.0 500!2009-10-13!41!12\n"
    "UPD-UPLOAD - 09 01 0C 00 18 80 FB FF 00 00 00 00 6F 1F 00 00\n"
    "CFG-PRT - 06 00 14 00 00 00 00 00 C0 08 00 00 00 E1 00 00 00 00 00 00  00 00 00 00\n"
    "CFG-PRT - 06 00 14 00 02 00 00 00 D0 08 00 00 00 C2 01 00 07 00 03 00 00 00 00 00\n"
    "CFG-ANT - 06 13 04 00 07 00 00 00\n"
    "CFG-DAT - 06 06 02 00 00 00\n"
    "CFG-FXN - 06 0E 24 00 12 00 00 00 C0 D4 01 00 C0 D4 01 00 C0 27 09 00 C0 27 09 00 A0 8C 00 00 40 77 1B 00 00 00 00 00 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 01 01 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 01 02 00 01 00 00\n"
    "CFG-MSG - 06 01 06 00 01 03 00 01 01 00\n"
    "CFG-MSG - 06 01 06 00 01 04 00 01 00 00\n"
    "CFG-MSG - 06 01 06 00 01 06 00 01 01 00\n"
    "CFG-MSG - 06 01 06 00 01 08 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 01 11 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 01 12 00 01 00 00\n"
    "CFG-MSG - 06 01 06 00 01 20 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 01 21 00 01 00 00\n"
    "CFG-MSG - 06 01 06 00 01 22 00 01 01 00\n"
    "CFG-MSG - 06 01 06 00 01 30 00 01 01 00\n"
    "CFG-MSG - 06 01 06 00 01 31 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 01 32 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 02 10 00 00 01 00\n"
    "CFG-MSG - 06 01 06 00 02 11 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 02 20 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 02 21 00 01 01 00\n"
    "CFG-MSG - 06 01 06 00 0A 01 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 02 22 00 00 01 00\n"
    "CFG-MSG - 06 01 06 00 03 02 00 00 01 00\n"
    "CFG-MSG - 06 01 06 00 03 03 00 00 01 00\n"
    "CFG-MSG - 06 01 06 00 03 07 00 01 01 00\n"
    "CFG-MSG - 06 01 06 00 03 06 00 00 01 00\n"
    "CFG-MSG - 06 01 06 00 0A 01 00 01 01 00\n"
    "CFG-MSG - 06 01 06 00 0A 02 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0A 03 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0A 06 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0A 07 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0A 08 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0A 09 00 01 00 00\n"
    "CFG-MSG - 06 01 06 00 0B 00 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0B 30 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0B 31 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0C 0C 00 00 01 00\n"
    "CFG-MSG - 06 01 06 00 0D 01 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 0D 02 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 00 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 01 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 02 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 03 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 04 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 05 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 06 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 07 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F0 08 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F1 00 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F1 01 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F1 02 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F1 03 00 00 00 00\n"
    "CFG-MSG - 06 01 06 00 F1 04 00 00 00 00\n"
    "CFG-NAV2 - 06 1A 28 00 03 00 00 00 $InitialMinSV:%U1 03 10 02 $FixedAltitude:%U4 18 14 05 3C 00 01 00 00 FA 00 FA 00 64 00 2C 01 37 00 00 00 00 00 00 00 00 00 00 00\n"
    "CFG-NMEA - 06 17 04 00 00 23 00 00\n"
    "CFG-RATE - 06 08 06 00 E8 03 01 00 00 00\n"
    "CFG-RXM - 06 11 02 00 00 00\n"
    "CFG-RXMOSC - 06 0D 1C 00 00 00 00 00 D8 59 00 00 50 C3 00 00 D0 07 F9 1E E8 03 98 3A B0 04 88 13 00 00 00 00\n"
    "CFG-SBAS - 06 16 08 00 00 00 01 00 00 00 00 00\n"
    "CFG-TP - 06 07 14 00 40 42 0F 00 A0 86 01 00 01 01 00 00 32 00 34 03 00 00 00 00\n"
    "CFG-RST - 06 04 04 00 00 00 02 00\n";

const char *ubxDefaultConfig =
    "InitialMinSV 4\n"
    "FixedAltitude 50000\n";

const char *getUbxConfig(int version)
{
    switch (version) {
    case 300:
        return ubxConfig300;
    case 304:
        return ubxConfig304;
    case 500:
        return ubxConfig500;
    }
    return 0;
}

const char *getDefaultConfig()
{
    return ubxDefaultConfig;
}

short getUbxConfigId(const char *config)
{
    Util::Tokenizer t;

    if (config == 0)
        return -1;
    if (*config != '#')
        return -1;
    t.init(config, 0, 0);
    t.setDelimiters(ubxConfigDelimiters);
    t.skip();
    t.skip();
    if (!t.find(ubxConfigTag))
        return -1;
    t.skip();
    t.skip();
    t.skip();
    t.skip();
    short id = t.getInt();
    if (t.m_cur == 0)
        id = -1;
    return id;
}

short getUbxConfigInfo(const char *config, UbxConfigInfo *info)
{
    char version[50];
    Util::Tokenizer t;
    int major, minor, patch;

    if (config == 0)
        return -1;
    if (*config != '#')
        return -1;
    t.init(config, 0, 0);
    t.setDelimiters(ubxConfigDelimiters);
    t.skip();
    t.skip();
    if (!t.find(ubxConfigTag))
        return -1;
    if (t.getToken(version, 50) == 0)
        return -1;
    short id = t.getInt();
    t.skip();
    t.skip();
    if (t.m_cur == 0)
        return -1;
    if (sscanf(version, "%d.%d.%d", &major, &minor, &patch) != 3)
        return -1;
    if (info != 0) {
        strcpy(info->name, ubxConfigTag);
        info->major = major;
        info->minor = minor;
        info->patch = patch;
        info->x26 = info->x28 = info->x2a = 0;
    }
    return id;
}

void getUbxInitString(const UbxGpsParams *gps, char *buf, unsigned int size)
{
#line 2685 "H:/perforce/flexgps/qnx/hb/Vdev/vdev-flexgps/release/vdev-flexgps-mmi3g/libsensors/../import/Lib/NavLibs/Sensors/private/GpsUBloxConfig.cpp"
    NAVLIBS_ASSERT(gps);
#line 2689
    NAVLIBS_ASSERT(size >= 100);
    sprintf(buf, "InitialMinSV %d\nFixedAltitude %ld\n", 3, gps->altitude * 10);
}

}
