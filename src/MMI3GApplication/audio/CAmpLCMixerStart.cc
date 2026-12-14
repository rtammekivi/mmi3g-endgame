/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAmpLCSend __asm__("d_09cd9580");
extern const char msgSendMixerStart[] __asm__("s_094e27e8");
extern const char msgMixerStartSink[] __asm__("s_094e2800");
extern const char msgMixerStartDemute[] __asm__("s_094e2828");

struct CValueStream {
    char m_0[16];
    unsigned m_size;
};

CValueStream &operator>>(CValueStream &s, unsigned char &v) __asm__("FUN_0805e960");
CValueStream &operator>>(CValueStream &s, unsigned short &v) __asm__("FUN_0805e99c");

struct CAmpTargetDemute {
    int setSink(unsigned char sink) __asm__("FUN_08382384");
    int setState(int state) __asm__("FUN_083823d0");
    int update() __asm__("FUN_08370740");
    int finish(int mode) __asm__("FUN_08c5ae20");
};

struct CAmpTargetMixerStart {
    int set(CValueStream &stream) __asm__("FUN_083828e8");
    int update() __asm__("FUN_08372210");
    int finish(int mode) __asm__("FUN_08c65774");
};

class CAmpLC {
public:
    void sendMixerStart(CValueStream &stream) __asm__("FUN_0838318c");

private:
    char m_0[104];
    CAmpTargetDemute *m_demute;
    char m_108[16];
    CAmpTargetMixerStart *m_mixerStart;
    char m_128[96];
    int m_muted[8];
};

void CAmpLC::sendMixerStart(CValueStream &stream)
{
    CHBTrace t(&traceAmpLCSend);
    t.info(msgSendMixerStart);
    unsigned n = stream.m_size / 5;
    unsigned i = 0;
    unsigned char sink = 0;
    unsigned char volume = 0;
    unsigned char shape = 0;
    unsigned short time = 0;
    while (i < n) {
        i++;
        stream >> sink;
        stream >> volume;
        stream >> shape;
        stream >> time;
        time = (time >> 8) | (time << 8);
        t.info(msgMixerStartSink, sink, volume, shape, time);
        if (m_muted[sink]) {
            t.info(msgMixerStartDemute, sink);
            m_demute->setSink(sink);
            m_demute->setState(0);
            m_demute->update();
            m_demute->finish(2);
            m_muted[sink] = 0;
        }
    }
    m_mixerStart->set(stream);
    m_mixerStart->update();
    m_mixerStart->finish(2);
}
