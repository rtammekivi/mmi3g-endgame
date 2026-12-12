#ifndef NAVLIBS_H
#define NAVLIBS_H

namespace Util {

class GenericDebugOutput {
public:
    virtual ~GenericDebugOutput() {}
    virtual void print(int lvl, const char *fmt, ...) = 0;
};

}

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

class UbxCreator {
public:
    virtual int create();
    virtual ~UbxCreator() {}

private:
    char m_pad4[0x130 - 0x44 - 4];
};

class GpsConfigurator {
public:
    GpsConfigurator(int size);
    virtual ~GpsConfigurator();
    virtual int getTime() = 0;
    virtual int vf3() __asm__("FUN_0804e920");
    virtual int vf4() __asm__("FUN_0804ecc0");
    virtual int vf5() __asm__("FUN_0804ece0");
    virtual int vf6() __asm__("FUN_0804ed00");
    virtual int setBaudrate(short baud, int ctx) __asm__("FUN_0804ed20");
    virtual void setMode(int mode, int ctx) __asm__("FUN_0804ed80");
    virtual void configure(int full, int ctx) __asm__("FUN_0804ede0");
    virtual int vf10() __asm__("FUN_0804ef40");
    virtual int vf11() __asm__("FUN_0804ef60");
    virtual void configReady() __asm__("FUN_0804ef80");
    virtual void *vf13();

    static void setTxFunction(int (*tx)(const char *, int)) __asm__("FUN_0804efa0");
    static void sendUbx(unsigned char cls, unsigned char id, const void *data, short len) __asm__("FUN_0804f060");

private:
    char m_pad4[0x18 - 4];
    char m_x18[0x44 - 0x18];
    UbxCreator m_creator;
    char m_pad130[0x174 - 0x130];
};

class GpsStreamDecoder {
public:
    GpsStreamDecoder();
    virtual ~GpsStreamDecoder();
    virtual int getTime() = 0;
    virtual void nmeaReceived(int ts, const char *msg, int len) = 0;
    virtual void ubxReceived(int ts) = 0;
    virtual int vf5() __asm__("FUN_08054d20");
    virtual void otherReceived(int reason, const unsigned char *data, unsigned int len);

    int decode(unsigned char c) __asm__("FUN_08054680");
    int getPlainData(unsigned short *data) __asm__("FUN_08054d40");
    void setPlainMode(int on) __asm__("FUN_08054d60");
    void reset() __asm__("FUN_08054da0");

private:
    char m_pad4[0x22c - 4];
};

inline GpsConfigurator::~GpsConfigurator()
{
}

inline void *GpsConfigurator::vf13()
{
    return m_x18;
}

inline GpsStreamDecoder::~GpsStreamDecoder()
{
}

inline void GpsStreamDecoder::otherReceived(int reason, const unsigned char *data, unsigned int len)
{
}

}

#endif
