#ifndef NDR_GPSNORMALIZER_H
#define NDR_GPSNORMALIZER_H

#include <string.h>

class Parser;

struct UbxFrame {
    short time;
    unsigned char cls;
    unsigned char id;
    unsigned short len;
    unsigned char ckA;
    unsigned char ckB;
    unsigned char payload[256];
};

struct GpsData {
    void clear()
    {
        memset(this, 0, sizeof *this);
        for (unsigned int i = 0; i < 16; i++)
            m_snr[i] = 0;
    }

    int m_x0;
    int m_x4;
    int m_x8;
    int m_xc;
    int m_status;
    short m_timeQuality;
    int m_time;
    short m_x1c;
    short m_x1e;
    short m_x20;
    short m_hour;
    short m_minute;
    short m_second;
    short m_msec;
    short m_x2a;
    short m_x2c;
    short m_x2e;
    int m_x30;
    int m_x34;
    int m_x38;
    int m_x3c;
    int m_x40;
    int m_x44;
    short m_x48;
    short m_x4a;
    short m_x4c;
    short m_x4e;
    short m_x50;
    char m_pad52[2];
    int m_x54;
    short m_satValid;
    short m_prn[16];
    unsigned char m_used[16];
    short m_x8a[16];
    short m_xaa[16];
    short m_elevation[16];
    float m_snr[16];
    short m_resValid;
    char m_pad12e[2];
    int m_satCount;
    int m_residual[16];
    int m_resMode;
    int m_resMax;
    short m_gstValid;
    int m_gst180;
    int m_gst184;
    int m_gst188;
    short m_zdaValid;
    int m_zda190;
    int m_zda194;
    short m_velValid;
    short m_velN;
    short m_velE;
    short m_velD;
    short m_x1a0;
    short m_satQ3;
    short m_satQ4;
    short m_satQ5;
    short m_satQ7;
    short m_x1aa;
    short m_x1ac;
    char m_pad1ae[0x1b0 - 0x1ae];
};

struct GpsSats {
    short m_prn[16];
};

struct GpsbData {
    unsigned char m_b0[8];
    int m_l8[4];
    short m_s18[4];
    int m_l20[3];
    short m_s2c[3];
    unsigned char m_b32[2];
    short m_s34[2];
};

class GpsDebug {
public:
    virtual void print(int level, const char *fmt, ...);
};

class GpsNormalizer {
public:
    GpsNormalizer();
    void setTime(int quality, int time) __asm__("FUN_0807d6dc");
    void parseTime(int quality, Parser *p) __asm__("FUN_0807d74c");
    unsigned char checksum(const char *s) __asm__("FUN_0807d63c");
    void sendNmea(const char *s) __asm__("FUN_0807d660");
    void checkFrameLength(const UbxFrame *f) __asm__("FUN_0807f6c0");
    void handleMonHw(const UbxFrame *f) __asm__("FUN_0807f700");
    void handleMon(const UbxFrame *f) __asm__("FUN_0807f7b8");
    void navPosllh(const UbxFrame *f) __asm__("FUN_0807f814");
    void navDop(const UbxFrame *f) __asm__("FUN_0807f8f0");
    void navSol(const UbxFrame *f) __asm__("FUN_0807f99c");
    void navTimeutc(const UbxFrame *f) __asm__("FUN_0807fa38");
    void navVelned(const UbxFrame *f) __asm__("FUN_0807fc70");
    void navSvinfo(const UbxFrame *f) __asm__("FUN_0807fd74");
    void handleNav(const UbxFrame *f) __asm__("FUN_0808004c");
    int parseUbx(const UbxFrame *f, GpsData *out, int check) __asm__("FUN_080800f8");
    int getData(GpsData *out) __asm__("FUN_0807edac");
    void parseGst(Parser *p) __asm__("FUN_0807dfec");
    void parseFix(Parser *p, GpsData *d) __asm__("FUN_0807d810");
    int parseNmea(Parser *p, GpsData *out, short x) __asm__("FUN_0807f31c");
    void parseRmc(Parser *p) __asm__("FUN_0807dbe0");
    void parseGga(Parser *p) __asm__("FUN_0807e3bc");
    void parseGsa(Parser *p) __asm__("FUN_0807e7ec");
    void parseGsv(Parser *p) __asm__("FUN_0807e974");
    void parseGrs(Parser *p) __asm__("FUN_0807de70");
    void parseTxt(Parser *p) __asm__("FUN_0807e218");
    void parseAcc(Parser *p) __asm__("FUN_0807df80");
    void parseAccuracy(Parser *p) __asm__("FUN_0807eb10");
    void parseResiduals(Parser *p) __asm__("FUN_0807f00c");
    void parseSatCount(Parser *p) __asm__("FUN_0807f0bc");
    void parseAntenna(Parser *p) __asm__("FUN_0807ebd8");
    bool parseGpsb(Parser *p, GpsbData *d) __asm__("FUN_0807e09c");
    void sendFormat() __asm__("FUN_0807ece8");
    void parseSatellite(Parser *p) __asm__("FUN_0807f140");
    void parseSatellites(Parser *p) __asm__("FUN_0807f23c");

    GpsDebug *m_dbg;
    GpsData m_data;
    GpsSats m_sats;
    short m_satIndex;
    short m_x1d6;
    int m_quality;
    int m_prevQuality;
    unsigned int m_flags;
    int m_type;
    int m_version;
    int m_x1ec;
    int m_x1f0;
    int m_badCount;
    float m_x1f8;
    int m_x1fc;
    int m_x200;
};

#endif
