/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CAmpFeatureValuesD1Ev=0x08377834 */
#include "CHBTrace.h"

class CAmpFeatureValues {
public:
    ~CAmpFeatureValues();
    void set(int feature, const short *values, unsigned short count) __asm__("FUN_0837785c");

private:
    int m_feature;
    short *m_values;
    const short *m_defaults;
    unsigned short m_count;
};

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern CAmpFeatureValues ampFeatureValues[36] __asm__("d_09cd9250");
extern const short defaults0[] __asm__("d_094a4424");
extern const short defaults1[] __asm__("d_094a440a");
extern const short defaults2[] __asm__("d_094a43f0");
extern const short defaults3[] __asm__("d_094a4354");
extern const short defaults4[] __asm__("d_094a42b8");
extern const short defaults5[] __asm__("d_094a4202");
extern const short defaults6[] __asm__("d_094a4166");
extern const short defaults7[] __asm__("d_094a40b0");
extern const short defaults8[] __asm__("d_094a3ffa");
extern const short defaults9[] __asm__("d_094a3fe0");
extern const short defaults10[] __asm__("d_094a3f5e");
extern const short defaults11[] __asm__("d_094a3f44");
extern const short defaults12[] __asm__("d_094a3f2a");
extern const short defaults13[] __asm__("d_094a3c86");
extern const short defaults14[] __asm__("d_094a3c04");
extern const short defaults15[] __asm__("d_094a3bd0");
extern const short defaults16[] __asm__("d_094a3b9c");
extern const short defaults17[] __asm__("d_094a3b68");
extern const short defaults18[] __asm__("d_094a3b34");
extern const short defaults19[] __asm__("d_094a3b1a");
extern const short defaults20[] __asm__("d_094a3ae6");
extern const short defaults21[] __asm__("d_094a3a4a");
extern const short defaults22[] __asm__("d_094a39ae");
extern const short defaults23[] __asm__("d_094a3994");
extern const short defaults24[] __asm__("d_094a38f8");
extern const short defaults25[] __asm__("d_094a385c");
extern const short defaults26[] __asm__("d_094a3842");
extern const short defaults27[] __asm__("d_094a3828");
extern const short defaults28[] __asm__("d_094a380e");
extern const short defaults29[] __asm__("d_094a37f4");
extern const short defaults30[] __asm__("d_094a37da");
extern const short defaults31[] __asm__("d_094a3758");
extern const short defaults32[] __asm__("d_094a36d6");
extern const short defaults33[] __asm__("d_094a3688");
extern const short defaults34[] __asm__("d_094a363a");
extern const short defaults35[] __asm__("d_094a3584");
extern const CHBTraceInfo traceGlobal __asm__("d_09cd94cc");
extern const char nameGlobal[] __asm__("s_094a4d10");
extern const CHBTraceInfo traceInit __asm__("d_09cd94c0");
extern const char nameInit[] __asm__("s_094a4d48");
extern const CHBTraceInfo traceSetGet __asm__("d_09cd94b4");
extern const char nameSetGet[] __asm__("s_094a4d80");
extern const CHBTraceInfo traceAmpFeatureValues __asm__("d_09cd94a8");
extern const char nameAmpFeatureValues[] __asm__("s_094a4db8");
extern const CHBTraceInfo traceFactorySettings __asm__("d_09cd949c");
extern const char nameFactorySettings[] __asm__("s_094a4dfc");
extern const CHBTraceInfo traceOffsetValues __asm__("d_09cd9490");
extern const char nameOffsetValues[] __asm__("s_094a4e40");

void staticInitSoundSettingTable(int initialize, int priority) __asm__("FUN_08378630");

void staticInitSoundSettingTable(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1) {
        ampFeatureValues[0].set(0, defaults0, 14);
        ampFeatureValues[1].set(1, defaults1, 1);
        ampFeatureValues[2].set(2, defaults2, 1);
        ampFeatureValues[3].set(3, defaults3, 6);
        ampFeatureValues[4].set(4, defaults4, 6);
        ampFeatureValues[5].set(5, defaults5, 7);
        ampFeatureValues[6].set(6, defaults6, 6);
        ampFeatureValues[7].set(7, defaults7, 7);
        ampFeatureValues[8].set(8, defaults8, 7);
        ampFeatureValues[9].set(9, defaults9, 1);
        ampFeatureValues[10].set(10, defaults10, 5);
        ampFeatureValues[11].set(11, defaults11, 1);
        ampFeatureValues[12].set(12, defaults12, 1);
        ampFeatureValues[13].set(13, defaults13, 26);
        ampFeatureValues[14].set(14, defaults14, 5);
        ampFeatureValues[15].set(15, defaults15, 2);
        ampFeatureValues[16].set(16, defaults16, 2);
        ampFeatureValues[17].set(17, defaults17, 2);
        ampFeatureValues[18].set(18, defaults18, 2);
        ampFeatureValues[19].set(19, defaults19, 1);
        ampFeatureValues[20].set(20, defaults20, 2);
        ampFeatureValues[21].set(21, defaults21, 6);
        ampFeatureValues[22].set(22, defaults22, 6);
        ampFeatureValues[23].set(23, defaults23, 1);
        ampFeatureValues[24].set(24, defaults24, 6);
        ampFeatureValues[25].set(25, defaults25, 6);
        ampFeatureValues[26].set(26, defaults26, 1);
        ampFeatureValues[27].set(27, defaults27, 1);
        ampFeatureValues[28].set(28, defaults28, 1);
        ampFeatureValues[29].set(29, defaults29, 1);
        ampFeatureValues[30].set(30, defaults30, 1);
        ampFeatureValues[31].set(31, defaults31, 5);
        ampFeatureValues[32].set(32, defaults32, 5);
        ampFeatureValues[33].set(33, defaults33, 3);
        ampFeatureValues[34].set(34, defaults34, 3);
        ampFeatureValues[35].set(35, defaults35, 7);
    }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGlobal, nameGlobal);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceInit, nameInit);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetGet, nameSetGet);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceAmpFeatureValues, nameAmpFeatureValues);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFactorySettings, nameFactorySettings);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceOffsetValues, nameOffsetValues);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceOffsetValues);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFactorySettings);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceAmpFeatureValues);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetGet);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceInit);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGlobal);
    if (int now = priority == 0xffff && initialize == 0) {
        for (CAmpFeatureValues *values = ampFeatureValues + 36;;) {
            if (values == ampFeatureValues)
                break;
            (--values)->~CAmpFeatureValues();
        }
    }
}
