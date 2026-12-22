/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN21CTVTunerConsoleClientC1Ev=0x089af328 _Znwj=0x0807e738 _ZN15CTVTunerIntListC1Ev=0x08099b5c _ZN15CTVTunerIntListD1Ev=0x080728e0 */
#include "CHBTrace.h"

void *operator new(unsigned size) throw();

extern const CHBTraceInfo d_09d08460 __asm__("d_09d08460");
extern const CHBTraceInfo d_09d08454 __asm__("d_09d08454");
extern const CHBTraceInfo d_09d083dc __asm__("d_09d083dc");
extern const CHBTraceInfo d_09d08424 __asm__("d_09d08424");
extern const char s_09714a20[] __asm__("s_09714a20");
extern const char s_09714418[] __asm__("s_09714418");
extern const char s_097144e4[] __asm__("s_097144e4");
extern const char s_097144f8[] __asm__("s_097144f8");
extern const char s_097145cc[] __asm__("s_097145cc");

struct CConsoleCommand;
struct CConsoleArg;
extern CConsoleCommand diversityCommand __asm__("d_09d08280");
extern CConsoleArg diversityArg __asm__("d_09d08270");
extern CConsoleCommand keyPanelCommand __asm__("d_09d08254");
extern CConsoleArg keyPanelArg __asm__("d_09d08244");
extern CConsoleCommand presetKeyPanelCommand __asm__("d_09d080c4");
extern CConsoleArg presetKeyPanelArg __asm__("d_09d080b4");
void getArgInt(CConsoleCommand *cmd, CConsoleArg *arg, int *out) __asm__("FUN_0807c07c");

class CTVTunerConsoleClient {
public:
    CTVTunerConsoleClient();

private:
    int m_0[9];
};

class CTVTunerIntList {
public:
    CTVTunerIntList();
    ~CTVTunerIntList();
    void append(const int &value) __asm__("FUN_0806dfe8");

private:
    int m_0[4];
};

class CTVTunerProxy {
public:
    static CTVTunerProxy *getInstance(const char *name) __asm__("FUN_091c0f08");
    void setDiversity(int on) __asm__("FUN_091c1184");
    void setKeyPanel(int on) __asm__("FUN_091c11bc");
    void setPresetKeyPanel(int on) __asm__("FUN_091c1368");
    void setNormAreaSubList(const CTVTunerIntList &areas) __asm__("FUN_091c1724");
};

extern CTVTunerConsoleClient *consoleClient __asm__("d_09a504a0");
extern CTVTunerProxy *tvTuner __asm__("d_09a5049c");

int connectTVTuner() __asm__("FUN_089af35c");
int connectTVTuner()
{
    if (!consoleClient)
        consoleClient = new CTVTunerConsoleClient;
    if (!tvTuner)
        tvTuner = CTVTunerProxy::getInstance(s_09714418);
    return tvTuner != 0;
}

int callBackDiversity() __asm__("FUN_089af6fc");
int callBackDiversity()
{
    CHBTrace trace(&d_09d08460);
    int state = 0;
    getArgInt(&diversityCommand, &diversityArg, &state);
    if (connectTVTuner() == 1) {
        trace.info(s_097144e4);
        if (state == 0)
            tvTuner->setDiversity(0);
        else
            tvTuner->setDiversity(1);
    }
    return 0;
}

int callBackKeyPanel() __asm__("FUN_089af784");
int callBackKeyPanel()
{
    CHBTrace trace(&d_09d08454);
    int state = 0;
    getArgInt(&keyPanelCommand, &keyPanelArg, &state);
    if (connectTVTuner() == 1) {
        trace.info(s_097144f8);
        if (state == 0)
            tvTuner->setKeyPanel(0);
        else
            tvTuner->setKeyPanel(1);
    }
    return 0;
}

int callBackPresetKeyPanel() __asm__("FUN_089afb8c");
int callBackPresetKeyPanel()
{
    CHBTrace trace(&d_09d083dc);
    int state = 0;
    getArgInt(&presetKeyPanelCommand, &presetKeyPanelArg, &state);
    if (connectTVTuner() == 1) {
        trace.info(s_097145cc, state);
        if (state == 1)
            tvTuner->setPresetKeyPanel(1);
        else
            tvTuner->setPresetKeyPanel(0);
    }
    return 0;
}

int callBackNormAreaSubList() __asm__("FUN_089b0b74");
int callBackNormAreaSubList()
{
    CHBTrace trace(&d_09d08424);
    if (connectTVTuner() == 1) {
        trace.info(s_09714a20);
        CTVTunerIntList areas;
        areas.append(1);
        areas.append(19);
        areas.append(24);
        areas.append(35);
        areas.append(36);
        tvTuner->setNormAreaSubList(areas);
    }
    return 0;
}
