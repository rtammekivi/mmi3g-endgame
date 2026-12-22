/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: _ZN11SPosMessageC1Eis=0x08edf1b4 */
#include "CSopTask.h"

enum { MESSAGE_DATA = 1, MESSAGE_TIMEOUT, MESSAGE_RESET, MESSAGE_OFFSET, MESSAGE_MODE, MESSAGE_FACTOR };

SPosMessage::SPosMessage(int kind, short cycle)
{
    m_kind = kind;
    m_cycle = cycle;
    m_count = 0;
}

void CPosSensors::setFactor(float factor)
{
    m_gyro.setFactor(factor);
}

void CPosSensors::receive(const SPosMessage *message)
{
    switch (message->m_kind) {
    case MESSAGE_DATA:
        receiveData(message->m_data, message->m_count);
        break;
    case MESSAGE_TIMEOUT:
        receiveTimeout(message->m_cycle);
        break;
    case MESSAGE_RESET:
        receiveReset(message->m_cycle, message->m_value);
        break;
    case MESSAGE_OFFSET:
        setOffset(message->m_value);
        break;
    case MESSAGE_MODE:
        setMode(message->m_value);
        break;
    case MESSAGE_FACTOR:
        setFactor(message->m_factor);
        break;
    }
}
