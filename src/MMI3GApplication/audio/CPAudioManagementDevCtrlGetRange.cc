/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CAudioRangeC1Ev=0x08392cc4 _ZN11CAudioRangeD1Ev=0x08392cfa */
#include "CHBTrace.h"

extern const CHBTraceInfo traceDevCtrl __asm__("d_09cd9180");
extern const char msgNotAvailable[] __asm__("s_09495450");
extern const char msgGetHMIVolumeRange[] __asm__("s_0949615c");
extern const char msgGetHMIVolumeRangeInvalid[] __asm__("s_0949619c");
extern const char msgResultHMIVolumeRange[] __asm__("s_094961d4");
extern const char msgGetHMIInputGainOffsetRange[] __asm__("s_09496214");
extern const char msgGetHMIInputGainOffsetRangeInvalid[] __asm__("s_0949625c");
extern const char msgResultHMIInputGainOffsetRange[] __asm__("s_0949629c");
extern const char msgGetVolPlayRange[] __asm__("s_094962e8");
extern const char msgGetVolPlayRangeInvalid[] __asm__("s_09496324");
extern const char msgResultVolPlayRange[] __asm__("s_09496358");
extern const char msgGetVolEntAPSRange[] __asm__("s_09496398");
extern const char msgGetVolEntAPSRangeInvalid[] __asm__("s_094963d8");
extern const char msgResultVolEntAPSRange[] __asm__("s_09496410");
extern const char msgGetVolEntNAVRange[] __asm__("s_09496450");
extern const char msgGetVolEntNAVRangeInvalid[] __asm__("s_09496490");
extern const char msgResultVolEntNAVRange[] __asm__("s_094964c8");

const char *sourceName(int source) __asm__("FUN_083816d8");
const char *sinkName(int sink) __asm__("FUN_08381cb0");
int findSourceSink(const int &src, const int &sink, int &index) __asm__("FUN_08381d78");

struct CAudioRange {
    CAudioRange();
    ~CAudioRange();
    short m_min;
    short m_max;
};

class CAudioManager {
public:
    void getHMIVolumeRange(int index, short &min, short &max) __asm__("FUN_083809ec");
    void getHMIInputGainOffsetRange(int index, short &min, short &max) __asm__("FUN_08380a68");
    void getVolPlayRange(int index, short &min, short &max) __asm__("FUN_08380ae4");
    void getVolEntAPSRange(int index, short &min, short &max) __asm__("FUN_08380b60");
    void getVolEntNAVRange(int index, short &min, short &max) __asm__("FUN_08380bdc");
};

struct CAudioManagerRef {
    char m_pad[24];
    int m_state;
    CAudioManager *m_manager;
};

class CPAudioManagementDevCtrl {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void resultHMIVolumeRange(const int &src, const int &sink, const CAudioRange &r);
    virtual void resultHMIInputGainOffsetRange(const int &src, const int &sink, const CAudioRange &r);
    virtual void resultVolPlayRange(const int &src, const int &sink, const CAudioRange &r);
    virtual void resultVolEntAPSRange(const int &src, const int &sink, const CAudioRange &r);
    virtual void resultVolEntNAVRange(const int &src, const int &sink, const CAudioRange &r);

    void requestGetHMIVolumeRange(const int &src, const int &sink) __asm__("FUN_0836822c");
    void requestGetHMIInputGainOffsetRange(const int &src, const int &sink) __asm__("FUN_08368344");
    void requestGetVolPlayRange(const int &src, const int &sink) __asm__("FUN_0836845c");
    void requestGetVolEntAPSRange(const int &src, const int &sink) __asm__("FUN_08368574");
    void requestGetVolEntNAVRange(const int &src, const int &sink) __asm__("FUN_0836868c");

private:
    char m_pad[0x17c - 4];
    CAudioManagerRef m_audio;
};

void CPAudioManagementDevCtrl::requestGetHMIVolumeRange(const int &src, const int &sink)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgGetHMIVolumeRange, sourceName(src), sinkName(sink));
    int index = -1;
    CAudioRange range;
    range.m_min = 0;
    range.m_max = 0;
    if (findSourceSink(src, sink, index)) {
        if (m_audio.m_state == 1) {
            if (m_audio.m_manager)
                m_audio.m_manager->getHMIVolumeRange(index, range.m_min, range.m_max);
        } else {
            trace.warning(msgNotAvailable);
        }
    } else {
        trace.error(msgGetHMIVolumeRangeInvalid);
    }
    trace.info(msgResultHMIVolumeRange, range.m_min, range.m_max);
    resultHMIVolumeRange(src, sink, range);
}

void CPAudioManagementDevCtrl::requestGetHMIInputGainOffsetRange(const int &src, const int &sink)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgGetHMIInputGainOffsetRange, sourceName(src), sinkName(sink));
    int index = -1;
    CAudioRange range;
    range.m_min = 0;
    range.m_max = 0;
    if (findSourceSink(src, sink, index)) {
        if (m_audio.m_state == 1) {
            if (m_audio.m_manager)
                m_audio.m_manager->getHMIInputGainOffsetRange(index, range.m_min, range.m_max);
        } else {
            trace.warning(msgNotAvailable);
        }
    } else {
        trace.error(msgGetHMIInputGainOffsetRangeInvalid);
    }
    trace.info(msgResultHMIInputGainOffsetRange, range.m_min, range.m_max);
    resultHMIInputGainOffsetRange(src, sink, range);
}

void CPAudioManagementDevCtrl::requestGetVolPlayRange(const int &src, const int &sink)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgGetVolPlayRange, sourceName(src), sinkName(sink));
    int index = -1;
    CAudioRange range;
    range.m_min = 0;
    range.m_max = 0;
    if (findSourceSink(src, sink, index)) {
        if (m_audio.m_state == 1) {
            if (m_audio.m_manager)
                m_audio.m_manager->getVolPlayRange(index, range.m_min, range.m_max);
        } else {
            trace.warning(msgNotAvailable);
        }
    } else {
        trace.error(msgGetVolPlayRangeInvalid);
    }
    trace.info(msgResultVolPlayRange, range.m_min, range.m_max);
    resultVolPlayRange(src, sink, range);
}

void CPAudioManagementDevCtrl::requestGetVolEntAPSRange(const int &src, const int &sink)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgGetVolEntAPSRange, sourceName(src), sinkName(sink));
    int index = -1;
    CAudioRange range;
    range.m_min = 0;
    range.m_max = 0;
    if (findSourceSink(src, sink, index)) {
        if (m_audio.m_state == 1) {
            if (m_audio.m_manager)
                m_audio.m_manager->getVolEntAPSRange(index, range.m_min, range.m_max);
        } else {
            trace.warning(msgNotAvailable);
        }
    } else {
        trace.error(msgGetVolEntAPSRangeInvalid);
    }
    trace.info(msgResultVolEntAPSRange, range.m_min, range.m_max);
    resultVolEntAPSRange(src, sink, range);
}

void CPAudioManagementDevCtrl::requestGetVolEntNAVRange(const int &src, const int &sink)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgGetVolEntNAVRange, sourceName(src), sinkName(sink));
    int index = -1;
    CAudioRange range;
    range.m_min = 0;
    range.m_max = 0;
    if (findSourceSink(src, sink, index)) {
        if (m_audio.m_state == 1) {
            if (m_audio.m_manager)
                m_audio.m_manager->getVolEntNAVRange(index, range.m_min, range.m_max);
        } else {
            trace.warning(msgNotAvailable);
        }
    } else {
        trace.error(msgGetVolEntNAVRangeInvalid);
    }
    trace.info(msgResultVolEntNAVRange, range.m_min, range.m_max);
    resultVolEntNAVRange(src, sink, range);
}
