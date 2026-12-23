#include "AtmelGpsUpdate.h"

void swap32(unsigned long *p);

static inline bool isLittleEndian()
{
    int one = 1;
    return *(char *)&one == 1;
}

static inline void toLittleEndian(void *p)
{
    if (!isLittleEndian())
        swap32((unsigned long *)p);
}

namespace Sensors {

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
    if (m_state == ST_IDLE && m_adapter) {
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
    if (m_state == ST_IDLE || m_fwLen == 0)
        return 0;
    return m_pos * 100 / m_fwLen;
}

void AtmelGpsUpdate::waitString(unsigned int ms, State next, const char *expect, int n)
{
    m_state = ST_WAIT;
    m_next = next;
    m_timeout = ms / 10;
    m_deadline = m_adapter ? m_adapter->getTime() + m_timeout : 0;
    m_expect = expect;
    m_expectCount = 0;
    m_quiet = n;
}

void AtmelGpsUpdate::waitBytes(unsigned int ms, State next, int count, int n)
{
    m_state = ST_WAIT;
    m_next = next;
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
    toLittleEndian(&addr);
    toLittleEndian(&len);
    send(&c, 1);
    send(&addr, 4);
    send(&len, 4);
}

void AtmelGpsUpdate::command(int addr)
{
    char c = 'b';
    toLittleEndian(&addr);
    send(&c, 1);
    send(&addr, 4);
}

inline void AtmelGpsUpdate::sendByte(const char &c)
{
    send(&c, 1);
}

inline void AtmelGpsUpdate::sendInt(int v)
{
    toLittleEndian(&v);
    send(&v, 4);
}

void AtmelGpsUpdate::writeBlock()
{
    if (m_adapter == 0 || m_fwLen == 0)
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
        waitString(1000, ST_QUERY_QUEUE, "y", 1);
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
            waitString(2500, ST_BLOCK_WRITTEN, "yn", 1);
        } else {
            if (m_dbg)
                m_dbg->print(0, "UPD:NOWRITE 0x%lx size = %d; left = %d\n", m_pos, n, left);
            waitString(500, ST_QUERY_QUEUE, 0, 0);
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
        waitString(1000, ST_FLUSH, "y", 1);
    }
}

int AtmelGpsUpdate::run()
{
    if (m_adapter == 0 || m_fw == 0)
        return 0;
    switch (m_state) {
    case ST_START:
        if (m_dbg)
            m_dbg->print(0, "UPD:RESTART ROM\n");
        m_adapter->enableFlash(0);
        m_adapter->resetGps();
        waitString(1000, ST_ENTER_STUB, 0, 0);
        break;
    case ST_ENTER_STUB: {
        if (m_dbg)
            m_dbg->print(0, "UPD:enable flash\n");
        m_adapter->enableFlash(1);
        if (m_dbg)
            m_dbg->print(0, "UPD:Enter PROD STUB\n");
        const unsigned char payload[] = {0x20, 0x00, 0x10, 0x00, 0x09, 0x00, 0x00, 0x00};
        char buf[18];
        short len = ubxPack(buf, 18, 9, 3, payload, 8);
        send(buf, len);
        waitString(1000, ST_ROM_BAUDRATE, 0, 0);
        break;
    }
    case ST_ROM_BAUDRATE:
        if (m_dbg)
            m_dbg->print(0, "UPD:Change Baudrate\n");
        m_adapter->setPlainMode(1);
        m_adapter->changeBaudrate(9600, 'N');
        waitString(10, ST_SET_BAUDRATE, 0, 0);
        break;
    case ST_SET_BAUDRATE:
        command(m_baudrate);
        waitString(50, ST_SYNC, 0, 0);
        break;
    case ST_SYNC:
        m_adapter->changeBaudrate(m_baudrate, 'N');
        sendByte('i');
        waitString(1000, ST_LOADER_HEADER, "p", 0);
        break;
    case ST_LOADER_HEADER: {
        if (m_dbg)
            m_dbg->print(0, "UPD:Write Loader\n");
        const char cmd[] = {'w', 0, 0, 0, 0};
        send(cmd, 5);
        sendInt(m_loaderLen);
        m_loaderPos = 0;
        waitString(0, ST_LOADER_DATA, 0, 0);
        break;
    }
    case ST_LOADER_DATA: {
        bool done = false;
        while (!done && m_chunk < m_txSize - m_adapter->getTxBuffCount()) {
            int n = m_loaderLen - m_loaderPos;
            if (n > m_chunk)
                n = m_chunk;
            if (n > 0) {
                const char *p = (const char *)m_loader;
                if (p)
                    send(p + m_loaderPos, n);
                m_loaderPos += n;
            } else {
                done = true;
            }
        }
        if (m_loaderLen == m_loaderPos && m_adapter->getTxBuffCount() == 0) {
            if (m_dbg)
                m_dbg->print(0, "UPD:Write loader completed\n");
            if (m_hw == 5)
                waitString(500, ST_LOADER_SYNC, "w", 0);
            else
                waitString(500, ST_LOADER_SYNC, 0, 0);
        }
        break;
    }
    case ST_LOADER_SYNC:
        if (m_dbg)
            m_dbg->print(0, "Start Loader:\n");
        sendByte('i');
        waitString(500, ST_LOADER_EXEC, "p", 0);
        break;
    case ST_LOADER_EXEC: {
        if (m_dbg)
            m_dbg->print(0, "Start Loader2:\n");
        const char cmd[] = {'e', 0, 0, 0, 0};
        send(cmd, 5);
        if (m_hw == 5)
            waitString(500, ST_LOADER_BAUDRATE, "e", 0);
        else
            waitString(500, ST_LOADER_BAUDRATE, 0, 0);
        break;
    }
    case ST_LOADER_BAUDRATE:
        m_adapter->changeBaudrate(9600, 'N');
        waitString(500, ST_LOGIN_SYNC, 0, 0);
        break;
    case ST_LOGIN_SYNC:
        if (m_dbg)
            m_dbg->print(0, "Login Loader:\n");
        sendByte('i');
        waitString(500, ST_LOGIN, "tf", 0);
        break;
    case ST_LOGIN: {
        if (m_dbg)
            m_dbg->print(0, "Login Loader2:\n");
        const char login[] = {'L', 'O', 'G', 'I', 'N'};
        send(login, 5);
        command(m_baudrate);
        waitString(500, ST_FAST_BAUDRATE, "y", 0);
        break;
    }
    case ST_FAST_BAUDRATE:
        m_adapter->changeBaudrate(m_baudrate, 'N');
        waitString(100, m_lastPos >= 0 ? ST_QUERY_QUEUE : ST_DETECT_FLASH, 0, 0);
        m_lastPos = -1;
        break;
    case ST_DETECT_FLASH: {
        if (m_dbg)
            m_dbg->print(0, "UPD:Detect Flash\n");
        const char cmd[] = {'D', 0, 0, 0, 1};
        send(cmd, 5);
        waitBytes(500, ST_FLASH_DETECTED, 7, 0);
        break;
    }
    case ST_FLASH_DETECTED: {
        unsigned short len;
        const unsigned char *data = m_adapter->getPlainData(&len);
        if (data[0] == 'D') {
            int mid = data[2] << 8 | data[1];
            int did = data[4] << 8 | data[3];
            int size = 1 << data[5];
            int count = data[6];
            if (m_dbg)
                m_dbg->print(0, "UPD:Detected Flash MID=%d DID=%d s=%d c=%d\n", mid, did, size, count);
        } else if (m_dbg) {
            m_dbg->print(0, "UPD:Detected Flash?:");
            for (int i = 0; i < len; i++)
                m_dbg->print(1, " %02x", data[i]);
            m_dbg->print(1, "\n");
        }
        waitString(0, ST_WRITE_START, 0, 0);
        break;
    }
    case ST_WRITE_START:
        if (m_dbg)
            m_dbg->print(0, "UPD:Write Firmware length=%d\n", m_fwLen);
        m_pos = 16;
        m_erased = 0;
        m_cmdTime = m_adapter->getTime();
        m_pending = 32;
        m_sector = 0;
        m_sectorUsed = 0;
        waitString(0, ST_QUERY_QUEUE, 0, 0);
        break;
    case ST_QUERY_QUEUE:
        sendByte('E');
        waitBytes(1000, ST_WRITE_BLOCK, 1, 1);
        break;
    case ST_WRITE_BLOCK: {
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
                waitString(0, ST_ABORTED, 0, 0);
            } else {
                waitString(0, ST_QUERY_QUEUE, 0, 0);
            }
        }
        break;
    }
    case ST_BLOCK_WRITTEN: {
        unsigned short len;
        const unsigned char *data = m_adapter->getPlainData(&len);
        if (data[0] == 'y') {
            waitString(0, ST_QUERY_QUEUE, 0, 0);
        } else {
            if (m_dbg)
                m_dbg->print(0, "UPD:CRC-Error\n");
            if (m_retries++ < 10) {
                if (m_dbg)
                    m_dbg->print(0, "UPD:Retry\n");
                m_pos = m_lastPos;
                waitString(0, ST_LOADER_EXEC, 0, 0);
            } else {
                waitString(0, ST_ABORTED, 0, 0);
            }
        }
        break;
    }
    case ST_FLUSH:
        if (m_dbg)
            m_dbg->print(0, "UPD:check crc wait\n");
        sendByte('F');
        waitBytes(1000, ST_CHECK_CRC, 1, 0);
        break;
    case ST_CHECK_CRC: {
        if (m_dbg)
            m_dbg->print(0, "UPD:check crc\n");
        const unsigned char *p = (const unsigned char *)m_fw;
        unsigned char ck[2];
        ck[0] = 0;
        ck[1] = 0;
        for (int i = 0; i < m_fwLen; i++) {
            ck[0] += p[i];
            ck[1] += ck[0];
        }
        command('C', 0x1000000, m_fwLen);
        send(ck, 2);
        waitString(1000, ST_QUERY_PENDING, "y", 0);
        break;
    }
    case ST_QUERY_PENDING:
        sendByte('E');
        waitBytes(1000, ST_CHECK_PENDING, 1, 0);
        break;
    case ST_CHECK_PENDING: {
        unsigned short len;
        const unsigned char *data = m_adapter->getPlainData(&len);
        if (len != 0) {
            int n = data[0];
            if (n == 0) {
                if (m_dbg)
                    m_dbg->print(0, "UPD:succesful\n");
                waitString(0, ST_COMPLETED, 0, 0);
            } else if (m_pending > n) {
                if (m_dbg)
                    m_dbg->print(0, "UPD:cmd pending %d\n", n);
                m_pending = n;
                m_cmdTime = m_adapter->getTime();
                waitString(0, ST_QUERY_PENDING, 0, 0);
            } else if (m_pending < n) {
                if (m_dbg)
                    m_dbg->print(0, "UPD:cmd increasing %d\n", n);
                m_pending = n;
                waitString(0, ST_ABORTED, 0, 0);
            } else {
                if (m_adapter->getTime() - m_cmdTime > 300) {
                    if (m_dbg)
                        m_dbg->print(0, "UPD:Completion timeout\n");
                    waitString(0, ST_ABORTED, 0, 0);
                } else {
                    waitString(0, ST_QUERY_PENDING, 0, 0);
                }
            }
        } else {
            if (m_dbg)
                m_dbg->print(0, "UPD:Completion abort\n");
            waitString(0, ST_ABORTED, 0, 0);
        }
        break;
    }
    case ST_WAIT:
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
                m_next = ST_COMPLETED;
            }
        } else if (m_expect) {
            unsigned short len;
            const unsigned char *data = m_adapter->getPlainData(&len);
            if (len) {
                int i;
                for (i = 0; m_expect[i]; i++) {
                    if (data[0] == m_expect[i]) {
                        if (m_quiet == 0 && m_dbg)
                            m_dbg->print(0, "UPD:WAIT '%s' OK\n", m_expect);
                        m_state = m_next;
                        m_next = ST_COMPLETED;
                        break;
                    }
                }
                if (m_expect[i] == 0) {
                    if (m_dbg)
                        m_dbg->print(0, "UPD:WAIT '%s' NOK 0x%02x\n", m_expect, data[0]);
                    m_state = ST_ABORTED;
                    m_next = ST_COMPLETED;
                }
            }
        }
        if ((unsigned int)m_adapter->getTime() >= (unsigned int)m_deadline) {
            if (m_expectCount) {
                unsigned short len;
                m_adapter->getPlainData(&len);
                if (m_dbg)
                    m_dbg->print(0, "UPD:WAIT Timeout %d(%d) Bytes\n", len, m_expectCount);
                m_state = ST_ABORTED;
            } else if (m_expect) {
                if (m_dbg)
                    m_dbg->print(0, "UPD:WAIT '%s' Timeout\n", m_expect);
                m_state = ST_ABORTED;
            } else {
                m_state = m_next;
                m_next = ST_COMPLETED;
            }
        } else if (m_adapter->getTxBuffCount()) {
            m_deadline = m_adapter->getTime() + m_timeout;
        }
        break;
    case ST_ABORTED:
        if (m_dbg)
            m_dbg->print(2, "UPD:Aborted\n");
        m_adapter->setPlainMode(0);
        m_state = ST_IDLE;
        m_result = 0;
        break;
    case ST_COMPLETED:
        if (m_dbg)
            m_dbg->print(2, "UPD:Completed , total %dmsec\n", m_adapter->getTime() - m_startTime);
        m_adapter->setPlainMode(0);
        m_state = ST_IDLE;
        m_result = 1;
        break;
    default:
        return 0;
    }
    return 1;
}

}
