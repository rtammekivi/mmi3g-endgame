/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/lmgr */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN15CTVTunerByteSeqC1ERKS_=0x084442e8 _ZN15CTVTunerByteSeqD1Ev=0x0835cd58 */
#include "CHBTrace.h"
#include "CMostProperty.h"
#include "GLayermanagerClient.h"

extern const CHBTraceInfo responseReadTrace __asm__("d_09d08520");
extern const CHBTraceInfo aspectRatioTrace __asm__("d_09d08820");
extern const char requestBusy[] __asm__("s_09715928");
extern const char requestError[] __asm__("s_09715964");
extern const char resultOk[] __asm__("s_097159c4");
extern const char unsupportedFormat[] __asm__("s_097182dc");
extern const char aspectRatioSize[] __asm__("s_0971830c");
extern const char resizeResult[] __asm__("s_0971833c");

class CTVTunerByteSeq {
public:
    CTVTunerByteSeq(const CTVTunerByteSeq &other);
    ~CTVTunerByteSeq();
    int count() const { return m_count; }
    char &at(int index) __asm__("FUN_0835cd80");

private:
    int m_count;
    int m_4[3];
};

struct CPersistencyInfo {
    const CTVTunerByteSeq &data() const { return m_data; }

    char m_0[168];
    CTVTunerByteSeq m_data;
};

class CDisplayManagementProxy {
public:
    void setPosition(const int &displayable, int display, int x, int y) __asm__("FUN_0917b5b0");
};

struct CTVTunerReadResponse {
    char m_0[24];
    int m_result;
};

class CTVTunerPresCtrl {
public:
    void processResponseRead(const CTVTunerReadResponse &response) __asm__("FUN_089b1d38");
    void switchAspectRatio(int format) __asm__("FUN_089b6820");

private:
    void loadServiceList(CMostPayload &payload) __asm__("FUN_089b0db8");

    char m_0[884];
    CPersistencyInfo *m_persistency;
    int m_378;
    CDisplayManagementProxy *m_displayManagement;
    int m_380[15];
    int m_width;
    int m_height;
};

void CTVTunerPresCtrl::processResponseRead(const CTVTunerReadResponse &response)
{
    CHBTrace trace(&responseReadTrace);
    switch (response.m_result) {
    case 0x205:
        trace.info(requestBusy);
        break;
    case 0x204:
        trace.warning(requestError);
        break;
    case 0x200: {
        trace.info(resultOk);
        CTVTunerByteSeq data(m_persistency->data());
        CMostPayload payload;
        for (int i = 0; i < data.count(); i++) {
            char value = data.at(i);
            payload.append(&value, 1);
        }
        loadServiceList(payload);
        break;
    }
    }
}

void CTVTunerPresCtrl::switchAspectRatio(int format)
{
    CHBTrace trace(&aspectRatioTrace);
    int width = 0;
    int height = 0;
    int x = 0;
    int y = 0;
    switch (format) {
    case 1:
        width = m_height * 4 / 3;
        height = m_height;
        x = (m_width - width) / 2;
        break;
    case 2:
        height = m_width * 9 / 16;
        width = m_width;
        y = (m_height - height) / 2;
        break;
    default:
        trace.info(unsupportedFormat, format);
        break;
    }
    if (format == 1 || format == 2) {
        trace.info(aspectRatioSize, width, height);
        if (m_displayManagement)
            m_displayManagement->setPosition(26, 0, x, y);
        trace.info(resizeResult, lmgrResizeDisplayable(26, width, height));
    }
}
