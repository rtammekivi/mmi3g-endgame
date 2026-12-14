/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN6CAmpLCC1Ei=0x083700dc */
#include "CHBTrace.h"
extern const CHBTraceInfo traceAmpLC __asm__("d_09cd91b0");
extern const char msgAmpLCCtor[] __asm__("s_09498664");
extern char ampLCVtable[] __asm__("d_09498364");
struct CAmpLC;
struct AmpLCListener {
    char m_0[20];
};
struct AmpLCTimer {
    char m_0[20];
};
struct AmpLCQueue {
    char m_0[12];
};
struct AmpLCValue {
    int value;
    char set;
};
void ampLCListenerInit(AmpLCListener *, CAmpLC *) __asm__("FUN_0836ffa4");
int ampLCCreate(int, AmpLCListener *, int) __asm__("FUN_0836ffd0");
void ampLCTimerInit(AmpLCTimer *, CAmpLC *) __asm__("FUN_0836ff78");
void ampLCQueueInit(AmpLCQueue *, AmpLCTimer *) __asm__("FUN_08094968");
void ampLCStart(int) __asm__("FUN_08c6e434");
void ampLCAttach(int, AmpLCListener *) __asm__("FUN_08c6f1bc");
int ampLCGet_83744fc(int) __asm__("FUN_083744fc");
int ampLCGet_837450e(int) __asm__("FUN_0837450e");
int ampLCGet_8374522(int) __asm__("FUN_08374522");
int ampLCGet_8374536(int) __asm__("FUN_08374536");
int ampLCGet_837454a(int) __asm__("FUN_0837454a");
int ampLCGet_837455e(int) __asm__("FUN_0837455e");
int ampLCGet_8374572(int) __asm__("FUN_08374572");
int ampLCGet_8374586(int) __asm__("FUN_08374586");
int ampLCGet_837459a(int) __asm__("FUN_0837459a");
int ampLCGet_83745ae(int) __asm__("FUN_083745ae");
int ampLCGet_83745c2(int) __asm__("FUN_083745c2");
int ampLCGet_83745d6(int) __asm__("FUN_083745d6");
int ampLCGet_83745ea(int) __asm__("FUN_083745ea");
int ampLCGet_83745fe(int) __asm__("FUN_083745fe");
int ampLCGet_8374612(int) __asm__("FUN_08374612");
int ampLCGet_8374626(int) __asm__("FUN_08374626");
int ampLCGet_837463a(int) __asm__("FUN_0837463a");
int ampLCGet_837464e(int) __asm__("FUN_0837464e");
int ampLCGet_8374662(int) __asm__("FUN_08374662");
int ampLCGet_8374676(int) __asm__("FUN_08374676");
int ampLCGet_837468a(int) __asm__("FUN_0837468a");
struct CAmpLC {
    char *m_vptr;
    AmpLCListener m_listener;
    int m_amp;
    int m_28;
    AmpLCTimer m_timer;
    AmpLCQueue m_queue;
    int m_64;
    int m_68;
    int m_72;
    int m_76;
    short m_80;
    int m_ids[22];
    char m_172[0x104 - 172];
    int m_104;
    int m_108;
    AmpLCValue m_values[3];
    int m_124;
    CAmpLC(int arg);
};
CAmpLC::CAmpLC(int arg)
{
    m_vptr = ampLCVtable;
    ampLCListenerInit(&m_listener, this);
    m_amp = ampLCCreate(arg, &m_listener, 0);
    m_28 = 0;
    ampLCTimerInit(&m_timer, this);
    ampLCQueueInit(&m_queue, &m_timer);
    m_68 = 0;
    m_72 = 13;
    m_76 = 0;
    m_80 = 0;
    m_ids[0] = ampLCGet_837450e(m_amp);
    m_ids[1] = ampLCGet_8374522(m_amp);
    m_ids[2] = ampLCGet_8374536(m_amp);
    m_ids[3] = ampLCGet_837454a(m_amp);
    m_ids[4] = ampLCGet_837455e(m_amp);
    m_ids[5] = ampLCGet_83744fc(m_amp);
    m_ids[6] = ampLCGet_8374572(m_amp);
    m_ids[7] = ampLCGet_83745ae(m_amp);
    m_ids[8] = ampLCGet_837459a(m_amp);
    m_ids[9] = ampLCGet_8374586(m_amp);
    m_ids[10] = ampLCGet_83745c2(m_amp);
    m_ids[11] = ampLCGet_83745d6(m_amp);
    m_ids[12] = ampLCGet_83745ea(m_amp);
    m_ids[13] = ampLCGet_83745fe(m_amp);
    m_ids[14] = ampLCGet_837463a(m_amp);
    m_ids[15] = ampLCGet_837464e(m_amp);
    m_ids[16] = ampLCGet_8374662(m_amp);
    m_ids[17] = ampLCGet_8374626(m_amp);
    m_ids[18] = ampLCGet_8374612(m_amp);
    m_ids[19] = ampLCGet_8374676(m_amp);
    m_ids[20] = ampLCGet_837468a(m_amp);
    m_ids[21] = ampLCGet_8374662(m_amp);
    m_104 = 0;
    m_108 = 0;
    m_124 = 0;
    CHBTrace trace(&traceAmpLC);
    trace.info(msgAmpLCCtor);
    ampLCStart(m_amp);
    ampLCAttach(m_amp, &m_listener);
    m_values[0].value = 0;
    m_values[0].set = 0;
    m_values[1].value = 0;
    m_values[1].set = 0;
    m_values[2].value = 0;
    m_values[2].set = 0;
}
