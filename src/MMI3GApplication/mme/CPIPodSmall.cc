/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void autoplayClear(void *list) __asm__("FUN_0878d2dc");

struct CPIPodAutoplayView {
    void reset() __asm__("FUN_0878d318");

    char m_pad0[0x188];
    int m_188;
    char m_pad18c[8];
    char m_list[4];
};

void CPIPodAutoplayView::reset()
{
    m_188 = 0;
    autoplayClear(m_list);
}

void readConfig(const void *table, const void *key, int *value) __asm__("FUN_0807c07c");
void ipodNotify(void *target) __asm__("FUN_0878be5c");

extern const char ipodConfigTable[] __asm__("d_09cf8a84");
extern const char ipodConfigKey[] __asm__("d_09cf8a74");
struct CPIPodTargetList {
    int m_count;
    int m_capacity;
    void **m_data;
    void *m_default;
    void *&operator[](int i) __asm__("FUN_0878be28");
};

extern CPIPodTargetList ipodTargets __asm__("d_09cf8a64");

int ipodNotifyConfigured() __asm__("FUN_0878bf20");

int ipodNotifyConfigured()
{
    int index;
    readConfig(ipodConfigTable, ipodConfigKey, &index);
    if (index < ipodTargets.m_count && index >= 0) {
        if (ipodTargets[index] != 0)
            ipodNotify(ipodTargets[index]);
    }
    return 0;
}

struct CPIPodListHub {
    void add(unsigned id, void *listener) __asm__("FUN_08461fe4");
    void remove(unsigned id, void *listener) __asm__("FUN_08461ff8");
};

struct CPIPodListView {
    void reset() __asm__("FUN_08787f10");
    void setActive(int active) __asm__("FUN_08787fa8");

    char m_pad0[16];
    char m_listener[4];
    char m_pad20[16];
    CPIPodListHub *m_hub;
};

void CPIPodListView::setActive(int active)
{
    if (!active) {
        m_hub->remove(0xc0000000, m_listener);
        reset();
    } else {
        void *listener = this ? m_listener : 0;
        m_hub->add(0xc0000000, listener);
    }
}

struct CPIPodDispatch {
    void select() __asm__("FUN_087b6fa4");
    void selectA() __asm__("FUN_087b6c48");
    void selectB() __asm__("FUN_087b6de0");

    char m_pad0[0x114];
    int m_114;
};

void CPIPodDispatch::select()
{
    if (m_114)
        selectA();
    else
        selectB();
}
