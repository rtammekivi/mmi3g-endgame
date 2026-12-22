/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memcpy=0x08049910 */
#pragma interface

struct SSensorDefaults {
    int m_values[5];
};

extern const SSensorDefaults sensorDefaults __asm__("d_09d94d04");

class CSensorSetup {
public:
    void configure(int sensor) __asm__("FUN_09388d28");

private:
    void configure(int sensor, int flags, SSensorDefaults defaults) __asm__("FUN_09388cb4");
};

void CSensorSetup::configure(int sensor)
{
    configure(sensor, 0, sensorDefaults);
}

void flushNavTrace(int channel) __asm__("FUN_08e83ad4");
void closeNavTrace() __asm__("FUN_08e82ce4");
void shutdownNavTrace() __asm__("FUN_09389170");

void shutdownNavTrace()
{
    flushNavTrace(102);
    flushNavTrace(100);
    closeNavTrace();
}

struct SPagerConfig {
    int m_0[7];
    int m_cacheMode;
};

struct SPagerSizes {
    char m_sizes[548];
    int m_large;
    int m_small;
};

extern const SPagerConfig pagerConfig __asm__("d_098749ac");

class CPagerCache;

void registerPagerCache(CPagerCache *cache, int *entry, int owner) __asm__("FUN_0938b4f8");

class CPagerClient {
public:
    virtual void pager0();
    int attach(const SPagerSizes *sizes, CPagerCache *cache) __asm__("FUN_0938a220");

private:
    enum { SmallCache = 1, LargeCache = 2 };

    int m_owner;
    int m_entry;
    int m_size;
};

int CPagerClient::attach(const SPagerSizes *sizes, CPagerCache *cache)
{
    if (pagerConfig.m_cacheMode == SmallCache)
        m_size = sizes->m_small;
    else if (pagerConfig.m_cacheMode == LargeCache)
        m_size = sizes->m_large;
    else
        m_size = 0;
    registerPagerCache(cache, &m_entry, m_owner);
    return 1;
}

extern const char s_09a1f5b8[];

class CPageMainDialog {
public:
    int open() __asm__("FUN_09392aa4");

private:
    int openPage(short page, const char *name) __asm__("FUN_0938df84");

    char m_dialog[25190];
    short m_page;
};

int CPageMainDialog::open()
{
    openPage(m_page, s_09a1f5b8);
    return 0;
}
