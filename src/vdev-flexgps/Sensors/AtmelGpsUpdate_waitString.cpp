#include "AtmelGpsUpdate.h"

namespace Sensors {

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

}
