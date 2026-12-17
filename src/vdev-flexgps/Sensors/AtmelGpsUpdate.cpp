#include "AtmelGpsUpdate.h"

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

}
