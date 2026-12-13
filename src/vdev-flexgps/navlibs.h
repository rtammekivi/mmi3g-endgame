#ifndef NAVLIBS_H
#define NAVLIBS_H

#include <string.h>

class Parser;

namespace Util {

class GenericDebugOutput {
public:
    virtual ~GenericDebugOutput() {}
    virtual void print(int lvl, const char *fmt, ...) = 0;
};

class Tokenizer {
public:
    void init(const char *s, int a, int b) __asm__("FUN_080596a0");
    void setDelimiters(const char *d) __asm__("FUN_08059560");
    int isEnd() __asm__("FUN_080597a0");
    char *getToken(char *buf, int size) __asm__("FUN_0805a1a0");
    int find(const char *key) __asm__("FUN_0805a420");
    int getInt() __asm__("FUN_08059c60");
    int skip() __asm__("FUN_08059860");
    int getHex() __asm__("FUN_08059980");
    int peek() __asm__("FUN_08059e80");
    int skipChar() __asm__("FUN_08059de0");

    char m_pad0[20];
    const char *m_cur;
    char m_pad18[32 - 24];
};

int assertFailed(const char *expr, const char *file, int x, int line) __asm__("FUN_0805ad20");

}

#define NAVLIBS_ASSERT(c) if (!(c)) Util::assertFailed(#c, __FILE__, 0, __LINE__)

namespace Sensors {

class GpsUpdateAdapter {
};

class GpsUpdater {
public:
    GpsUpdater();
    virtual void start(const void *loader, int loaderLen, const void *fw, int fwLen, int arg);
    virtual int stop();
    virtual int getResult();
    int getProgress() { return m_progress; }
    void setDebugOutput(Util::GenericDebugOutput *dbg) { m_dbg = dbg; }
    void setAdapter(GpsUpdateAdapter *adapter) { m_adapter = adapter; }
    void setBaudrate(int baud) { m_baudrate = baud; }

private:
    int m_progress;
    Util::GenericDebugOutput *m_dbg;
    GpsUpdateAdapter *m_adapter;
    char m_pad10[0x8c - 0x10];
    int m_baudrate;
    int m_x90;
};

class UbxGps {
public:
    UbxGps(const unsigned char *data, int len) : m_data(data), m_len(len) {}
    void *operator new(unsigned int, void *p) { return p; }
    void operator delete(void *) {}
    virtual ~UbxGps() {}
    virtual const char *getName() = 0;
    virtual int getClass() = 0;
    virtual int getId() = 0;
    virtual int vf5() __asm__("FUN_08054220");

    char *toString(char *buf, int size, int verbose);
    const unsigned char *getData() { return m_data; }
    int getLength() { return m_len; }

protected:
    friend class GpsConfigurator;

    const unsigned char *m_data;
    int m_len;
};

#define UBX_MESSAGE(name, cls, id) \
    class name : public UbxGps { \
    public: \
        name(const unsigned char *data, int len) : UbxGps(data, len) {} \
        virtual const char *getName(); \
        virtual int getClass() { return cls; } \
        virtual int getId() { return id; } \
    };

UBX_MESSAGE(UbxAckAck, 5, 1)
UBX_MESSAGE(UbxAckNak, 5, 0)
UBX_MESSAGE(UbxUpdUpload, 9, 1)
UBX_MESSAGE(UbxCfgNAVX5, 6, 35)
UBX_MESSAGE(UbxCfgNAV5, 6, 36)
UBX_MESSAGE(UbxCfgNAV, 6, 3)
UBX_MESSAGE(UbxCfgNAV2, 6, 26)
UBX_MESSAGE(UbxCfgSBAS, 6, 22)
UBX_MESSAGE(UbxCfgRST, 6, 4)
UBX_MESSAGE(UbxCfgINF, 6, 2)
UBX_MESSAGE(UbxCfgMSG, 6, 1)
UBX_MESSAGE(UbxCfgANT, 6, 19)
UBX_MESSAGE(UbxCfgDAT, 6, 6)
UBX_MESSAGE(UbxCfgFXN, 6, 14)
UBX_MESSAGE(UbxCfgNMEA, 6, 23)
UBX_MESSAGE(UbxCfgPRT, 6, 0)
UBX_MESSAGE(UbxCfgRATE, 6, 8)
UBX_MESSAGE(UbxCfgRXMOSC, 6, 13)
UBX_MESSAGE(UbxCfgRXM, 6, 17)
UBX_MESSAGE(UbxCfgTP, 6, 7)
UBX_MESSAGE(UbxCfgTM, 6, 16)
UBX_MESSAGE(UbxMonVER, 10, 4)
UBX_MESSAGE(UbxNavPOSLLH, 1, 2)
UBX_MESSAGE(UbxNavDOP, 1, 4)
UBX_MESSAGE(UbxNavSOL, 1, 6)
UBX_MESSAGE(UbxNavTIMEUTC, 1, 33)
UBX_MESSAGE(UbxNavVELNED, 1, 18)
UBX_MESSAGE(UbxNavSVINFO, 1, 48)
UBX_MESSAGE(UbxMonHW, 10, 9)

#undef UBX_MESSAGE

struct UbxConfigInfo {
    char name[0x20];
    unsigned short major;
    unsigned short minor;
    unsigned short patch;
    unsigned short x26;
    unsigned short x28;
    unsigned short x2a;
};

struct UbxGpsParams {
    char m_pad0[0x38];
    long altitude;
};

extern const char ubxConfigTag[];
extern const char ubxConfigDelimiters[];

const char *getDefaultConfig();

class UbxCreator {
public:
    virtual UbxGps *create(int cls, int id, const unsigned char *data, int len);
    virtual ~UbxCreator() {}

    UbxGps *createFromString(const char *line, const char *config);

private:
    int lookup(const char *config, const char *name, const char *type, unsigned char *out, unsigned int size);

    char m_buf[0x130 - 0x44 - 4];
};

struct UbxMsgEntry {
    int time;
    int state;
    unsigned char cls;
    unsigned char id;
    short len;
    unsigned char data[2];
};

const char *getUbxConfig(int version);
short getUbxConfigInfo(const char *config, UbxConfigInfo *info);
short ubxPack(char *buf, int size, unsigned char cls, unsigned char id, const unsigned char *data, short len);

class GpsConfigurator {
public:
    GpsConfigurator(int version);
    virtual ~GpsConfigurator();
    virtual int getTime() = 0;
    virtual void setMessageList(UbxMsgEntry *list, int count);
    virtual int sendMessage(unsigned char cls, unsigned char id, const unsigned char *data, int len);
    virtual void print(const char *msg);
    virtual void listDone();
    virtual int setBaudrate(short baud, int ctx);
    virtual void setMode(int mode, int ctx);
    virtual void configure(int full, int ctx);
    virtual void configStart();
    virtual int filter(unsigned char cls, unsigned char id, const unsigned char *data, short len);
    virtual void configReady();
    virtual void *vf13();

    void poll();
    void ubxReceived(UbxGps *msg);

    static void setTxFunction(int (*tx)(const char *, int));
    static void setRxFunction(int (*rx)(const char *, int));
    static void tx();
    static void rx();
    static void sendUbx(unsigned char cls, unsigned char id, const void *data, short len);

    static int (*s_rx)(const char *, int);
    static int (*s_tx)(const char *, int);

private:
    UbxMsgEntry *m_list;
    int m_count;
    int m_startTime;
    const char *m_config;
    int m_lastTime;
    UbxConfigInfo m_info;
    UbxCreator m_creator;
    char m_pad130[0x174 - 0x130];
};

struct UbxFrame {
    short time;
    unsigned char cls;
    unsigned char id;
    unsigned short len;
    unsigned char ckA;
    unsigned char ckB;
    unsigned char payload[256];
};

void ubxChecksum(const unsigned char *data, short len, unsigned char *a, unsigned char *b);
unsigned char nmeaChecksum(const char *s, int type, int ver) __asm__("FUN_08054280");

enum GpsType { GPS_TYPE_NONE = 0, GPS_TYPE_MAX = 0x7fffffff };
enum GpsFix { GPS_FIX_NONE = 0, GPS_FIX_MAX = 0x7fffffff };
enum GpsAntStatus { GPS_ANT_NONE = 0, GPS_ANT_MAX = 0x7fffffff };
enum GpsSigQuality { GPS_SIG_NONE = 0, GPS_SIG_MAX = 0x7fffffff };
enum GpsTimeQuality { GPS_TQ_NONE = 0, GPS_TQ_MAX = 0x7fffffff };

struct GpsData {
    GpsData() { memset(this, 0, sizeof *this); }
    void clear()
    {
        memset(this, 0, sizeof *this);
        for (unsigned int i = 0; i < 16; i++)
            m_snr[i] = 0;
    }

    int m_x0;
    GpsType m_x4;
    GpsFix m_x8;
    int m_xc;
    GpsAntStatus m_status;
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
    GpsSigQuality m_x54;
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
    short m_speed;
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

class GpsNormalizer {
public:
    GpsNormalizer();
    void init();
    static void ubxChecksum(const unsigned char *data, short len, unsigned char *a, unsigned char *b);
    void sendUbx(unsigned char cls, unsigned char id, const void *data, short len);
    void pollUbx(unsigned char cls, unsigned char id);
    unsigned char checksum(const char *s);
    void sendNmea(const char *s);
    void setTime(int quality, int time);
    void parseTime(int quality, Parser *p);
    void parseFix(Parser *p, GpsData *d) __asm__("FUN_0804f5c0");
    void parseRmc(Parser *p);
    void parseZda(Parser *p);
    void parseGst(Parser *p);
    int parseVersion(Parser *p, short *major, short *minor);
    void parseTxt(Parser *p);
    void parseGga(Parser *p);
    void parseGsa(Parser *p);
    void parseGsv(Parser *p);
    void parseAccuracy(Parser *p);
    void parseAntenna(Parser *p);
    void sendFormat();
    void parseResiduals(Parser *p);
    void parseSatCount(Parser *p);
    void parseSatellite(Parser *p);
    void parseSatellites(Parser *p);
    void checkFrameLength(const UbxFrame *f);
    void handleMonHw(const UbxFrame *f);
    void handleMon(const UbxFrame *f);
    void handleNav(const UbxFrame *f);
    void navPosllh(const UbxFrame *f);
    void navDop(const UbxFrame *f);
    void navSol(const UbxFrame *f);
    void navTimeutc(const UbxFrame *f) __asm__("FUN_080525e0");
    void navVelned(const UbxFrame *f);
    void navSvinfo(const UbxFrame *f) __asm__("FUN_08052e20");
    bool parseUbx(const UbxFrame *f, GpsData *out, int check);
    int median(int *a, int n);
    void parseResidualStats(Parser *p);
    bool getData(GpsData *out);
    bool parseNmea(Parser *p, GpsData *out, short x);

private:
    Util::GenericDebugOutput *m_dbg;
    GpsData m_data;
    GpsSats m_sats;
    short m_satIndex;
    short m_x1d6;
    GpsTimeQuality m_quality;
    GpsTimeQuality m_prevQuality;
    unsigned int m_flags;
    GpsType m_type;
    int m_version;
    int m_x1ec;
    int m_x1f0;
    int m_badCount;
    float m_x1f8;
    int m_x1fc;
    int m_x200;
    int m_x204;
};
bool ubxFrameOk(const UbxFrame *f);

class GpsStreamDecoder {
public:
    GpsStreamDecoder();
    virtual ~GpsStreamDecoder();
    virtual int getTime() = 0;
    virtual void nmeaReceived(int ts, const char *msg, int len) = 0;
    virtual void ubxReceived(int ts) = 0;
    virtual int frameLengthOk();
    virtual void otherReceived(int reason, const unsigned char *data, unsigned int len);

    void decode(unsigned char c) __asm__("FUN_08054680");
    int getPlainData(unsigned short *data);
    void setPlainMode(int on);
    void reset();

protected:
    int m_state;
    int m_x08;
    int m_time;
    unsigned short m_plainLen;
    UbxFrame m_frame;
    unsigned char m_plain[0x108];
    int m_x224;
    int m_x228;
    short m_on;
    unsigned short m_plainMode;
};

inline GpsConfigurator::~GpsConfigurator()
{
}

inline void *GpsConfigurator::vf13()
{
    return &m_info;
}

inline GpsStreamDecoder::~GpsStreamDecoder()
{
}

inline void GpsStreamDecoder::otherReceived(int reason, const unsigned char *data, unsigned int len)
{
}

}

#endif
