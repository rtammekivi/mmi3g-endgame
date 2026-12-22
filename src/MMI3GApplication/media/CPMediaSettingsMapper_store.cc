/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CVMValueC1Ev=0x0807dd08 _ZN8CVMValueD1Ev=0x0807d524 _ZN7CEvTimeD1Ev=0x08084da2 */

struct CEvTime {
    ~CEvTime();
    int m_0[2];
};

class CVMValue {
public:
    CVMValue();
    ~CVMValue();
    void clear() __asm__("FUN_0807a1cc");

    int m_type;
    int m_data[5];
};

struct SMediaSettingsItem {
    CEvTime time() const __asm__("FUN_08368b20");

    int m_settings[4];
    unsigned char m_id;
    char m_17[3];
};

int pack(int *data, const SMediaSettingsItem &item) __asm__("FUN_087a132c");

class CPMediaSettingsMapper {
public:
    void store() __asm__("FUN_087a1348");

private:
    int send(int id, const CEvTime &time, const CVMValue &value, const int &flags, const int &priority)
        __asm__("FUN_08523a8c");

    int m_0[6];
    void *m_client;
    SMediaSettingsItem m_settings;
};

enum { FLAGS_NONE = 0, PRIORITY_NORMAL = 3 };

void CPMediaSettingsMapper::store()
{
    if (m_client) {
        CVMValue value;
        pack(value.m_data, m_settings);
        send(m_settings.m_id, m_settings.time(), value, FLAGS_NONE, PRIORITY_NORMAL);
        value.clear();
    }
}
