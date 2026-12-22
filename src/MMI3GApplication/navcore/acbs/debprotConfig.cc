/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _ZN8SDebprotC1EiPKccsccic=0x08e833b0 _ZN14CDebprotOutputC1EPK8SDebprot=0x08e83614 _ZN14CDebprotOutputD1Ev=0x08e83698 memcpy=0x08049910 memset=0x0804b7cc strlen=0x0804cc08 strncpy=0x0804b1ac __movstr_i4_even=0x0804d19c */
#include "debprot.h"

extern "C" char *strncpy(char *target, const char *source, unsigned size);

extern int g_debprotTimeMode __asm__("d_09a5b6b4");

int getDebprotTimeMode(const SDebprot *config)
{
    switch (g_debprotTimeMode) {
    case 1:
        return config && config->m_showsTime ? 3 : -1;
    case 0:
        return config && config->m_showsTime ? 2 : -1;
    default:
        return g_debprotTimeMode;
    }
}

char isDebprotEnabled(const SDebprot *config)
{
    if (!config)
        return 0;
    if (config->m_isDynamic)
        updateDebprotThreshold(config);
    return isDebprotActive(config);
}

void setDebprotName(SDebprot *config, const char *name)
{
    if (!config)
        return;
    if (!name)
        name = getTaskName();
    config->m_name[0] = 0;
    if (name) {
        strncpy(config->m_name, name, sizeof(config->m_name));
        config->m_name[3] = 0;
    }
}

SDebprot::SDebprot(int debugClass, const char *name, char isActive, short level, char startsLine, char hidesTask,
                   int severity, char showsTime)
{
    m_class = debugClass;
    m_level = level;
    m_isActive = isActive;
    m_startsLine = startsLine;
    m_hidesTask = hidesTask;
    m_severity = severity;
    m_isDynamic = 1;
    m_showsTime = showsTime;
    m_channel = 0;
    m_printer = 0;
    m_context = 0;
    m_threshold = getDebprotThreshold(m_class);
    setDebprotName(this, name);
}
