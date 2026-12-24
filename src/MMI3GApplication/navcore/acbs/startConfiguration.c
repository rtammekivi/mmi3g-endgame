/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: strcmp=0x0804bcd4 strlen=0x0804cc08 */
typedef struct {
    char m_disablesCrcCheck;
    char m_checksFullKdvWeg;
    unsigned short m_ffsSoBase;
    unsigned short m_ffsSysBase;
    short m_logPort;
    int m_localization;
    int m_cdmMost;
    unsigned long m_nobssMemorySize;
    unsigned long m_driverActiveMask;
    const char *m_logFileName;
    const char *m_databaseIni;
    const char *m_swapSuffix;
} SStartConfiguration;

enum { LOCALIZATION_ECE = 1, LOCALIZATION_USA = 2, DRIVER_ECE = 2, DRIVER_USA = 64, EntryAmount = 67 };

extern SStartConfiguration *const g_configuration __asm__("d_098710cc");
extern const char *const g_entries[] __asm__("d_09a1d998");
extern const char g_usa[] __asm__("s_09a1cb04");

int strcmp(const char *first, const char *second);
unsigned strlen(const char *text);

void updateActiveDrivers(void) __asm__("FUN_09387e10");
void setLocalization(const char *name) __asm__("FUN_09387e40");
const char *getLogFileName(void) __asm__("FUN_09387ff8");
const char *getSwapSuffix(void) __asm__("FUN_09388010");
unsigned short getFfsSoBase(void) __asm__("FUN_09388028");
unsigned short getFfsSysBase(void) __asm__("FUN_09388044");
const char *getVersionEntry(unsigned index, int *size) __asm__("FUN_09388060");

void updateActiveDrivers(void)
{
    switch (g_configuration->m_localization) {
    case LOCALIZATION_ECE:
        g_configuration->m_driverActiveMask = DRIVER_ECE;
        break;
    case LOCALIZATION_USA:
        g_configuration->m_driverActiveMask = DRIVER_USA;
        break;
    }
}

void setLocalization(const char *name)
{
    if (strcmp(name, g_usa) == 0)
        g_configuration->m_localization = LOCALIZATION_USA;
    else
        g_configuration->m_localization = LOCALIZATION_ECE;
}

const char *getLogFileName(void)
{
    return g_configuration->m_logFileName;
}

const char *getSwapSuffix(void)
{
    return g_configuration->m_swapSuffix;
}

unsigned short getFfsSoBase(void)
{
    return g_configuration->m_ffsSoBase;
}

unsigned short getFfsSysBase(void)
{
    return g_configuration->m_ffsSysBase;
}

const char *getVersionEntry(unsigned index, int *size)
{
    if (size)
        *size = 0;
    if (index < EntryAmount) {
        const char *entry = g_entries[index];
        if (entry) {
            if (size)
                *size = strlen(entry);
            return entry;
        }
    }
    return 0;
}
