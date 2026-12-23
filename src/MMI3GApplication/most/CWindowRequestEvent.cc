/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN19CWindowRequestEventC1Ei=0x09245298 */

class CHBMessageStream {
public:
    CHBMessageStream();

private:
    int m_0[4];
};

struct CWindowRange {
    CWindowRange() : m_first(0), m_count(0) {}

    unsigned short m_first;
    unsigned short m_count;
};

class CWindowRequestEvent {
public:
    CWindowRequestEvent(int type);

private:
    int m_type;
    long long m_handle;
    unsigned short m_window;
    unsigned short m_14;
    unsigned short m_first;
    unsigned short m_count;
    unsigned short m_sequence;
    unsigned char m_position;
    int m_24;
    CHBMessageStream m_data;
};

CWindowRequestEvent::CWindowRequestEvent(int type)
    : m_type(type), m_handle(-1), m_window(0), m_14(0), m_first(0), m_count(0), m_sequence(0), m_position(0), m_24(0)
{
}
