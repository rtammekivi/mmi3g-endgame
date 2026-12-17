#include "AtmelGpsUpdate.h"

namespace Sensors {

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

}
