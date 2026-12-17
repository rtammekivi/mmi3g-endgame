#include "AtmelGpsUpdate.h"

namespace Sensors {

int AtmelGpsUpdate::getProgress()
{
    if (m_state == 0 || m_fwLen == 0)
        return 0;
    return m_pos * 100 / m_fwLen;
}

}
