/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CLogDevTable;

class CLogDev {
public:
    void attach(CLogDevTable *table) __asm__("FUN_08c6f1bc");
};

struct CLogDevSlot {
    CLogDev *m_0;
};

class CLogDevMap {
public:
    int find(const short &key) __asm__("FUN_0873e100");
    CLogDevSlot *valueAt(int index) __asm__("FUN_0873db44");

private:
    int m_0[8];
};

struct CLogDevFactory {
    virtual void create();
    char m_4[44];
};

class CLogDevTable {
public:
    virtual void attach();
    int m_4[3];
};

CLogDev *createLogDev(unsigned short key, CLogDevTable *table, int flags) __asm__("FUN_0873d988");

class CLogDevRegistry : public CLogDevFactory, public CLogDevTable {
public:
    CLogDev *getByFunction(unsigned block, unsigned instance) __asm__("FUN_0873e144");
    CLogDev *getByKey(short key) __asm__("FUN_0873e454");

private:
    CLogDevRegistry *owner() __asm__("FUN_0873cb48");

    char m_64[36];
    CLogDevMap m_100;
};

CLogDev *CLogDevRegistry::getByFunction(unsigned block, unsigned instance)
{
    short key = block << 8 | instance;
    int index = m_100.find(key);
    CLogDev *device;
    if (index >= 0) {
        device = m_100.valueAt(index)->m_0;
    } else {
        device = createLogDev(key, owner(), 0);
        if (device)
            device->attach(this);
    }
    return device;
}

CLogDev *CLogDevRegistry::getByKey(short key)
{
    int index = m_100.find(key);
    CLogDev *device;
    if (index >= 0) {
        device = m_100.valueAt(index)->m_0;
    } else {
        device = createLogDev(key, owner(), 0);
        if (device)
            device->attach(this);
    }
    return device;
}
