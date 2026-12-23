/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "SotAcdCDRead.h"

void SotAcdCDRead::swapBytes(char *data, int size)
{
    for (int i = 0; i < size / 2; i++) {
        char first = data[i];
        data[i] = data[size - 1 - i];
        data[size - 1 - i] = first;
    }
}

int SotAcdCDRead::startReload(const SotAcdPosition *position)
{
    if (m_config && m_config->isInserted()) {
        switch (m_state) {
        case Idle:
        case NoDisc:
            m_state = Start;
            if (m_chunks)
                m_chunks->setPoint(position);
            break;
        }
    } else {
        m_state = NoDisc;
    }
    return m_state;
}
