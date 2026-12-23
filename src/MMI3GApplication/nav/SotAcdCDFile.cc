/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "SotAcdCDConfig.h"

int copyText(char *to, const char *from, unsigned int size) __asm__("FUN_08edb6a0");

void SotAcdCDFile::setMode(int mode)
{
    switch (mode) {
    case 1:
    case 2:
        if (m_mode != 3 && m_mode != 4)
            m_mode = mode;
        break;
    case 3:
    case 4:
        m_mode = mode;
        break;
    }
}

void SotAcdCDFile::set(const char *name, int kind, int mode, const char *title, int source, int priority)
{
    copyText(m_name, name, NameSize);
    setMode(mode);
    if (!title)
        title = name;
    copyText(m_title, title, TitleSize);
    m_36 = 0;
    m_source = source;
    m_priority = priority;
    m_kind = kind;
}
