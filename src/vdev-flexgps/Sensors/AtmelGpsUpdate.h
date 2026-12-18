#ifndef ATMELGPSUPDATE_H
#define ATMELGPSUPDATE_H

namespace Util {

class GenericDebugOutput {
public:
    virtual ~GenericDebugOutput() {}
    virtual void print(int lvl, const char *fmt, ...) = 0;
};

}

namespace Sensors {

short ubxPack(char *buf, int size, unsigned char cls, unsigned char id, const unsigned char *data, short len);

class GpsUpdateAdapter {
public:
    virtual unsigned long getTime() = 0;
    virtual void setPlainMode(int on) = 0;
    virtual const unsigned char *getPlainData(unsigned short *len) = 0;
    virtual int getTxBuffCount() = 0;
    virtual int getTxBuffSize() = 0;
    virtual void changeBaudrate(int baud, char parity) = 0;
    virtual void resetGps() = 0;
    virtual void enableFlash(int on) = 0;
    virtual void sendData(const char *buf, int len) = 0;
};

class GpsUpdate {
public:
    GpsUpdate() : m_result(-1), m_dbg(0), m_adapter(0) {}
    virtual void start(const void *loader, int loaderLen, const void *fw, int fwLen, int hw) = 0;
    virtual int run() = 0;
    virtual int getProgress() = 0;

protected:
    int m_result;
    Util::GenericDebugOutput *m_dbg;
    GpsUpdateAdapter *m_adapter;
};

struct FlashSector {
    FlashSector() : count(0), size(0) {}
    int count;
    int size;
};

class AtmelGpsUpdate : public GpsUpdate {
public:
    enum State { ST_IDLE = 0, ST_START = 1, ST_WAIT = 24 };
    AtmelGpsUpdate();
    void start(const void *loader, int loaderLen, const void *fw, int fwLen, int hw);
    int run();
    int getProgress();
    void waitString(unsigned int ms, int next, const char *expect, int n);
    void waitBytes(unsigned int ms, int next, int count, int n);
    void send(const void *buf, int len);
    void command(char c, int addr, int len);
    void command(int addr);
    void writeBlock();

    State m_state;
    State m_next;
    const void *m_loader;
    long m_loaderLen;
    const void *m_fw;
    long m_fwLen;
    int m_txSize;
    int m_chunk;
    int m_loaderPos;
    int m_hw;
    unsigned long m_deadline;
    unsigned long m_timeout;
    const char *m_expect;
    int m_expectCount;
    int m_quiet;
    long m_pos;
    long m_lastPos;
    long m_erased;
    unsigned long m_cmdTime;
    int m_pending;
    unsigned long m_startTime;
    FlashSector m_sectors[4];
    int m_sector;
    int m_sectorUsed;
    int m_baudrate;
    int m_retries;
};

}

#endif
