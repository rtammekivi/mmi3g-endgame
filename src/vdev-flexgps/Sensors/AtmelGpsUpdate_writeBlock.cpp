#include "Sensors/AtmelGpsUpdate.h"

namespace Sensors {

inline void AtmelGpsUpdate::waitString(unsigned int ms, int next, const char *expect, int n)
{
    m_state = ST_WAIT;
    m_next = (State)next;
    m_timeout = ms / 10;
    m_deadline = m_adapter ? m_adapter->getTime() + m_timeout : 0;
    m_expect = expect;
    m_expectCount = 0;
    m_quiet = n;
}

inline void AtmelGpsUpdate::send(const void *buf, int len)
{
    if (m_adapter == 0 || buf == 0)
        return;
    m_adapter->setPlainMode(1);
    m_adapter->sendData((const char *)buf, len);
}

inline void AtmelGpsUpdate::command(char c, int addr, int len)
{
    send(&c, 1);
    send(&addr, 4);
    send(&len, 4);
}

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
