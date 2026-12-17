#include "AtmelGpsUpdate.h"

namespace Sensors {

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
