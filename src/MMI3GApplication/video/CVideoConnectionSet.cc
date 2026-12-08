/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CVMValueC1Ev=0x0807dd08 _ZN8CVMValueC1ERKS_=0x0807d454 _ZN8CVMValueD1Ev=0x0807d524 _ZN7CVMRectC1Ev=0x0842f0b0 _ZN7CVMRectD1Ev=0x0842f0da _ZN8CVMTableC1Ev=0x084331c0 _ZN8CVMTableD1Ev=0x08431658 */
#include "CHBTrace.h"

extern const CHBTraceInfo ti084337d0 __asm__("d_09cdbf9c");
extern const char fmt1_084337d0[] __asm__("s_09516768");
extern const char fmt2_084337d0[] __asm__("s_09516798");

struct CVMRect {
    short m_0;
    short m_2;
    short m_4;
    short m_6;
    CVMRect();
    ~CVMRect();
};

struct CVMTable {
    char m_0[24];
    CVMTable();
    ~CVMTable();
};

struct CVMStream {
    char m_0[4];
};

struct CVMValue {
    char m_0[24];
    CVMValue();
    CVMValue(const CVMValue &v);
    ~CVMValue();
};

struct CVMPersistency {
    int set(unsigned char src, unsigned char sink, const int &feature, CVMValue v) __asm__("FUN_0842e818");
};

int setBool084337d0(char *, const unsigned char &) __asm__("FUN_0805e97e");
int setInt084337d0(char *, const int &) __asm__("FUN_084331a2");
const char *nm084337d0(int *) __asm__("FUN_08426b00");
int rect084337d0(char *, const CVMRect &) __asm__("FUN_0847a8dc");
CVMStream &tab084337d0(const CVMTable &, CVMStream &) __asm__("FUN_08433768");

class CVideoConnection {
public:
    int setProperty(int *key) __asm__("FUN_084337d0");

private:
    CVMPersistency *m_persistency;
    unsigned char m_src;
    unsigned char m_sink;
    char m_pad[38];
    int m_44;
};

int CVideoConnection::setProperty(int *key)
{
    CHBTrace trace(&ti084337d0);
    trace.info(fmt1_084337d0, m_src, m_sink, nm084337d0(key));
    int ret = 0;
    if (m_persistency) {
        switch (*key) {
        case 0:
        case 1:
        case 2:
        case 3: {
            CVMValue value;
            setBool084337d0(value.m_0 + 4, 0);
            ret = m_persistency->set(m_src, m_sink, *key, value);
            break;
        }
        case 4: {
            CVMValue value;
            setInt084337d0(value.m_0 + 4, 0);
            ret = m_persistency->set(m_src, m_sink, 4, value);
            break;
        }
        case 10: {
            m_44 = 0;
            ret = 1;
            break;
        }
        case 5: {
            CVMValue value;
            CVMRect rect;
            rect084337d0(value.m_0 + 4, rect);
            ret = m_persistency->set(m_src, m_sink, 5, value);
            break;
        }
        case 8: {
            CVMValue value;
            CVMTable table;
            tab084337d0(table, *(CVMStream *)(value.m_0 + 4));
            ret = m_persistency->set(m_src, m_sink, 8, value);
            break;
        }
        default:
            trace.error(fmt2_084337d0, nm084337d0(key));
        }
    }
    return ret;
}
