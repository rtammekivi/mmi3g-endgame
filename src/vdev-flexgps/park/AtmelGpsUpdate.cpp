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
    int run() __asm__("FUN_08057820");
    int getProgress();
    void waitString(unsigned int ms, int next, const char *expect, int n);
    void waitBytes(unsigned int ms, int next, int count, int n);
    void send(const void *buf, int len);
    void command(char c, int addr, int len);
    void command(int addr);
    void writeBlock();
    void sendByte(const char &c) { send(&c, 1); }
    void sendInt(int v) { send(&v, 4); }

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

AtmelGpsUpdate::AtmelGpsUpdate()
    : m_state(ST_IDLE), m_next(ST_IDLE), m_loader(0), m_loaderLen(0), m_fw(0), m_fwLen(0),
      m_txSize(0), m_chunk(0), m_loaderPos(0), m_hw(0), m_deadline(0), m_timeout(0), m_expect(0), m_expectCount(0), m_quiet(0),
      m_pos(0), m_lastPos(-1), m_erased(0), m_cmdTime(0), m_pending(0), m_startTime(0), m_sector(0), m_sectorUsed(0), m_baudrate(115200),
      m_retries(0)
{
    m_sectors[0].count = 1;
    m_sectors[0].size = 16;
    m_sectors[1].count = 2;
    m_sectors[1].size = 8;
    m_sectors[2].count = 1;
    m_sectors[2].size = 32;
    m_sectors[3].count = 15;
    m_sectors[3].size = 64;
}

void AtmelGpsUpdate::start(const void *loader, int loaderLen, const void *fw, int fwLen, int hw)
{
    if (m_state == 0 && m_adapter) {
        m_hw = hw;
        m_startTime = m_adapter->getTime();
        if (m_dbg)
            m_dbg->print(2, "UPD:Start ,tsec %dms, GPS_HW=%d (4=ATR0620,5=ATR0621)\n", m_startTime, m_hw);
        m_loader = loader;
        m_loaderLen = loaderLen;
        m_state = ST_START;
        m_fw = fw;
        m_result = -1;
        m_pos = 0;
        m_fwLen = fwLen;
        m_lastPos = -1;
        m_txSize = m_adapter->getTxBuffSize();
        m_retries = 0;
        int s = m_txSize - 12;
        int n = 1024;
        if (n > s)
            n = s;
        m_chunk = n & ~1;
    }
}

int AtmelGpsUpdate::getProgress()
{
    if (m_state == 0 || m_fwLen == 0)
        return 0;
    return m_pos * 100 / m_fwLen;
}

void AtmelGpsUpdate::waitString(unsigned int ms, int next, const char *expect, int n)
{
    m_state = ST_WAIT;
    m_next = (State)next;
    m_timeout = ms / 10;
    m_deadline = m_adapter ? m_adapter->getTime() + m_timeout : 0;
    m_expect = expect;
    m_expectCount = 0;
    m_quiet = n;
}

void AtmelGpsUpdate::waitBytes(unsigned int ms, int next, int count, int n)
{
    m_state = ST_WAIT;
    m_next = (State)next;
    m_timeout = ms / 10;
    m_deadline = m_adapter ? m_adapter->getTime() + m_timeout : 0;
    m_expect = 0;
    m_expectCount = count;
    m_quiet = n;
}

void AtmelGpsUpdate::send(const void *buf, int len)
{
    if (m_adapter == 0 || buf == 0)
        return;
    m_adapter->setPlainMode(1);
    m_adapter->sendData((const char *)buf, len);
}

void AtmelGpsUpdate::command(char c, int addr, int len)
{
    send(&c, 1);
    send(&addr, 4);
    send(&len, 4);
}

void AtmelGpsUpdate::command(int addr)
{
    char c = 'b';
    send(&c, 1);
    send(&addr, 4);
}

}

namespace Sensors {

void AtmelGpsUpdate::writeBlock()
{
    if (*(void **)&m_adapter == 0 || m_fwLen == 0)
        return;
    int n = m_fwLen - m_pos;
    if (n > m_chunk)
        n = m_chunk;
    if (m_erased <= m_pos + n - 1) {
        int size = m_sectors[m_sector].size << 10;
        if (++m_sectorUsed >= m_sectors[m_sector].count) {
            m_sector++;
            m_sectorUsed = 0;
        }
        if (m_dbg)
            m_dbg->print(0, "UPD:ERASE 0x%lx %d\n", m_erased, size);
        command('c', m_erased + 0x1000000, size);
        m_erased += size;
        m_lastPos = -1;
        waitString(1000, 17, "y", 1);
    } else if (n != 0) {
        int left = m_txSize - m_adapter->getTxBuffCount();
        if (n + 12 <= left) {
            int pct = (m_pos + n) * 100 / m_fwLen;
            if (m_dbg)
                m_dbg->print(0, "UPD:WRITE 0x%lx %d %d%%\n", m_pos, n, pct);
            command('f', m_pos + 0x1000000, n);
            const unsigned char *p = (const unsigned char *)m_fw + m_pos;
            send(p, n);
            unsigned char ck[2];
            ck[0] = 0;
            ck[1] = 0;
            for (int i = 0; i < n; i++) {
                ck[0] += p[i];
                ck[1] += ck[0];
            }
            send(ck, 2);
            m_lastPos = m_pos;
            m_pos += n;
            waitString(2500, 19, "yn", 1);
        } else {
            if (m_dbg)
                m_dbg->print(0, "UPD:NOWRITE 0x%lx size = %d; left = %d\n", m_pos, n, left);
            waitString(500, 17, 0, 0);
        }
    } else {
        if (m_dbg)
            m_dbg->print(0, "UPD:WRITE MAGIC 0x%lx %d\n", 0, 16);
        command('f', 0x1000000, 16);
        const unsigned char *p = (const unsigned char *)m_fw;
        send(p, 16);
        unsigned char ck[2];
        ck[0] = 0;
        ck[1] = 0;
        for (unsigned int i = 0; i < 16; i++) {
            ck[0] += p[i];
            ck[1] += ck[0];
        }
        send(ck, 2);
        waitString(1000, 20, "y", 1);
    }
}

}

namespace Sensors {

int AtmelGpsUpdate::run()
{
    if (m_adapter == 0 || m_fw == 0)
        return 0;
    switch (m_state) {
    case 1:
        if (m_dbg)
            m_dbg->print(0, "UPD:RESTART ROM\n");
        m_adapter->enableFlash(0);
        m_adapter->resetGps();
        waitString(1000, 2, 0, 0);
        break;
    case 2: {
        if (m_dbg)
            m_dbg->print(0, "UPD:enable flash\n");
        m_adapter->enableFlash(1);
        if (m_dbg)
            m_dbg->print(0, "UPD:Enter PROD STUB\n");
        const unsigned char payload[8] = {0x20, 0x00, 0x10, 0x00, 0x09, 0x00, 0x00, 0x00};
        char buf[18];
        short len = ubxPack(buf, 18, 9, 3, payload, 8);
        send(buf, len);
        waitString(1000, 3, 0, 0);
        break;
    }
    case 3:
        if (m_dbg)
            m_dbg->print(0, "UPD:Change Baudrate\n");
        m_adapter->setPlainMode(1);
        m_adapter->changeBaudrate(9600, 'N');
        waitString(10, 4, 0, 0);
        break;
    case 4:
        command(m_baudrate);
        waitString(50, 5, 0, 0);
        break;
    case 5:
        m_adapter->changeBaudrate(m_baudrate, 'N');
        sendByte('i');
        waitString(1000, 6, "p", 0);
        break;
    case 6: {
        if (m_dbg)
            m_dbg->print(0, "UPD:Write Loader\n");
        const char cmd[5] = {'w', 0, 0, 0, 0};
        send(cmd, 5);
        sendInt(m_loaderLen);
        m_loaderPos = 0;
        waitString(0, 7, 0, 0);
        break;
    }
    case 7:
        for (;;) {
            int n = m_txSize - m_adapter->getTxBuffCount();
            if (m_chunk >= n)
                break;
            n = m_loaderLen - m_loaderPos;
            if (n > m_chunk)
                n = m_chunk;
            if (n <= 0)
                break;
            if (m_loader)
                send((const char *)m_loader + m_loaderPos, n);
            m_loaderPos += n;
        }
        if (m_loaderPos == m_loaderLen && m_adapter->getTxBuffCount() == 0) {
            if (m_dbg)
                m_dbg->print(0, "UPD:Write loader completed\n");
            if (m_hw == 5)
                waitString(500, 8, "w", 0);
            else
                waitString(500, 8, 0, 0);
        }
        break;
    case 8:
        if (m_dbg)
            m_dbg->print(0, "Start Loader:\n");
        sendByte('i');
        waitString(500, 9, "p", 0);
        break;
    case 9: {
        if (m_dbg)
            m_dbg->print(0, "Start Loader2:\n");
        const char cmd[5] = {'e', 0, 0, 0, 0};
        send(cmd, 5);
        if (m_hw == 5)
            waitString(500, 10, "e", 0);
        else
            waitString(500, 10, 0, 0);
        break;
    }
    case 10:
        m_adapter->changeBaudrate(9600, 'N');
        waitString(500, 11, 0, 0);
        break;
    case 11:
        if (m_dbg)
            m_dbg->print(0, "Login Loader:\n");
        sendByte('i');
        waitString(500, 12, "tf", 0);
        break;
    case 12: {
        if (m_dbg)
            m_dbg->print(0, "Login Loader2:\n");
        const char login[5] = {'L', 'O', 'G', 'I', 'N'};
        send(login, 5);
        command(m_baudrate);
        waitString(50, 13, "y", 0);
        break;
    }
    case 13:
        m_adapter->changeBaudrate(m_baudrate, 'N');
        waitString(100, m_lastPos >= 0 ? 17 : 14, 0, 0);
        m_lastPos = -1;
        break;
    case 14: {
        if (m_dbg)
            m_dbg->print(0, "UPD:Detect Flash\n");
        const char cmd[5] = {'D', 0, 0, 0, 1};
        send(cmd, 5);
        waitBytes(50, 15, 7, 0);
        break;
    }
    case 15: {
        unsigned short len;
        const unsigned char *data = m_adapter->getPlainData(&len);
        if (data[0] == 'D') {
            if (m_dbg)
                m_dbg->print(0, "UPD:Detected Flash MID=%d DID=%d s=%d c=%d\n", data[1] | data[2] << 8,
                             data[3] | data[4] << 8, 1 << data[5], data[6]);
        } else if (m_dbg) {
            m_dbg->print(0, "UPD:Detected Flash?:");
            for (int i = 0; i < len; i++)
                m_dbg->print(1, " %02x", data[i]);
            m_dbg->print(1, "\n");
        }
        waitString(0, 16, 0, 0);
        break;
    }
    case 16:
        if (m_dbg)
            m_dbg->print(0, "UPD:Write Firmware length=%d\n", m_fwLen);
        m_pos = 16;
        m_erased = 0;
        m_cmdTime = m_adapter->getTime();
        m_pending = 32;
        m_sector = 0;
        m_sectorUsed = 0;
        waitString(0, 17, 0, 0);
        break;
    case 17:
        sendByte('E');
        waitBytes(1000, 18, 1, 1);
        break;
    case 18: {
        unsigned short len;
        const unsigned char *data = m_adapter->getPlainData(&len);
        if (data[0] == 0) {
            writeBlock();
            m_cmdTime = m_adapter->getTime();
        } else {
            unsigned int t = m_adapter->getTime() - m_cmdTime;
            if (m_lastPos >= 0 ? t > 300 : t > 1000) {
                if (m_dbg)
                    m_dbg->print(0, "UPD:Timeout, command queue still full\n");
                waitString(0, 25, 0, 0);
            } else {
                waitString(0, 17, 0, 0);
            }
        }
        break;
    }
    case 19: {
        unsigned short len;
        const unsigned char *data = m_adapter->getPlainData(&len);
        if (data[0] == 'y') {
            waitString(0, 17, 0, 0);
        } else {
            if (m_dbg)
                m_dbg->print(0, "UPD:CRC-Error\n");
            if (m_retries++ > 9) {
                waitString(0, 25, 0, 0);
            } else {
                if (m_dbg)
                    m_dbg->print(0, "UPD:Retry\n");
                m_pos = m_lastPos;
                waitString(0, 9, 0, 0);
            }
        }
        break;
    }
    case 20:
        if (m_dbg)
            m_dbg->print(0, "UPD:check crc wait\n");
        sendByte('F');
        waitBytes(1000, 21, 1, 0);
        break;
    case 21: {
        if (m_dbg)
            m_dbg->print(0, "UPD:check crc\n");
        const unsigned char *p = (const unsigned char *)m_fw;
        unsigned char ck[2];
        ck[0] = ck[1] = 0;
        for (int i = 0; i < m_fwLen; i++) {
            ck[0] += p[i];
            ck[1] += ck[0];
        }
        command('C', 0x1000000, m_fwLen);
        send(ck, 2);
        waitString(1000, 22, "y", 0);
        break;
    }
    case 22:
        sendByte('E');
        waitBytes(1000, 23, 1, 0);
        break;
    case 23: {
        unsigned short len;
        const unsigned char *data = m_adapter->getPlainData(&len);
        if (len == 0) {
            if (m_dbg)
                m_dbg->print(0, "UPD:Completion abort\n");
            waitString(0, 25, 0, 0);
        } else if (data[0] == 0) {
            if (m_dbg)
                m_dbg->print(0, "UPD:succesful\n");
            waitString(0, 26, 0, 0);
        } else {
            int n = data[0];
            if (m_pending > n) {
                if (m_dbg)
                    m_dbg->print(0, "UPD:cmd pending %d\n", n);
                m_pending = n;
                m_cmdTime = m_adapter->getTime();
                waitString(0, 22, 0, 0);
            } else if (m_pending == n) {
                if ((unsigned int)(m_adapter->getTime() - m_cmdTime) > 300) {
                    if (m_dbg)
                        m_dbg->print(0, "UPD:Completion timeout\n");
                    waitString(0, 25, 0, 0);
                } else {
                    waitString(0, 22, 0, 0);
                }
            } else {
                if (m_dbg)
                    m_dbg->print(0, "UPD:cmd increasing %d\n", n);
                m_pending = n;
                waitString(0, 25, 0, 0);
            }
        }
        break;
    }
    case 24:
        if (m_expectCount) {
            unsigned short len;
            const unsigned char *data = m_adapter->getPlainData(&len);
            if (len >= m_expectCount) {
                if (m_quiet == 0 && m_dbg) {
                    m_dbg->print(0, "UPD:WAIT Bytes %d(%d):", len, m_expectCount);
                    for (int i = 0; i < len; i++)
                        m_dbg->print(1, " %02x", data[i]);
                    m_dbg->print(1, "\n");
                }
                m_state = m_next;
                m_next = 26;
            }
        } else if (m_expect) {
            unsigned short len;
            const unsigned char *data = m_adapter->getPlainData(&len);
            if (len) {
                int i;
                for (i = 0; m_expect[i]; i++) {
                    if (m_expect[i] == data[0]) {
                        if (m_quiet == 0 && m_dbg)
                            m_dbg->print(0, "UPD:WAIT '%s' OK\n", m_expect);
                        m_state = m_next;
                        m_next = 26;
                        break;
                    }
                }
                if (m_expect[i] == 0) {
                    if (m_dbg)
                        m_dbg->print(0, "UPD:WAIT '%s' NOK 0x%02x\n", m_expect, data[0]);
                    m_state = 25;
                    m_next = 26;
                }
            }
        }
        if ((unsigned int)m_adapter->getTime() >= (unsigned int)m_deadline) {
            if (m_expectCount) {
                unsigned short len;
                m_adapter->getPlainData(&len);
                if (m_dbg)
                    m_dbg->print(0, "UPD:WAIT Timeout %d(%d) Bytes\n", len, m_expectCount);
                m_state = 25;
            } else if (m_expect == 0) {
                m_state = m_next;
                m_next = 26;
            } else {
                if (m_dbg)
                    m_dbg->print(0, "UPD:WAIT '%s' Timeout\n", m_expect);
                m_state = 25;
            }
        } else if (m_adapter->getTxBuffCount()) {
            m_deadline = m_adapter->getTime() + m_timeout;
        }
        break;
    case 25:
        if (m_dbg)
            m_dbg->print(2, "UPD:Aborted\n");
        m_adapter->setPlainMode(0);
        m_state = 0;
        m_result = 0;
        break;
    case 26:
        if (m_dbg)
            m_dbg->print(2, "UPD:Completed , total %dmsec\n", m_adapter->getTime() - m_startTime);
        m_adapter->setPlainMode(0);
        m_result = 1;
        m_state = 0;
        break;
    default:
        return 0;
    }
    return 1;
}

}
