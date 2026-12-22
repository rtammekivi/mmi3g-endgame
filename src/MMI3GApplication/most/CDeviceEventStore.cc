/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CDeviceEventD1Ev=0x087487f4 _ZdlPv=0x0807e414 */

struct CDeviceSlot {
    int m_0;
    void *m_4;
};

class CDeviceSlotMap {
public:
    CDeviceSlot &at(int index) __asm__("FUN_087487e0");
    int count() const { return m_0; }

private:
    int m_0;
    int m_4[6];
};

class CDeviceEvent {
public:
    ~CDeviceEvent();

    CDeviceSlotMap m_0;
    CDeviceSlotMap m_28;
};

struct CDeviceEventSlot {
    int m_0;
    CDeviceEvent *m_4;
};

class CDeviceEventMap {
public:
    CDeviceEventSlot &at(int index) __asm__("FUN_087487cc");
    int count() const { return m_0; }

private:
    int m_0;
};

class CDeviceEventStore {
public:
    void clear() __asm__("FUN_0874881c");

private:
    char m_0[44];
    CDeviceEventMap m_44;
};

void CDeviceEventStore::clear()
{
    for (int i = 0; m_44.count() > i; i++) {
        CDeviceEvent *event = m_44.at(i).m_4;
        for (int j = 0; event->m_0.count() > j; j++)
            delete event->m_0.at(j).m_4;
        for (int j = 0; event->m_28.count() > j; j++)
            delete event->m_28.at(j).m_4;
        delete event;
    }
}
