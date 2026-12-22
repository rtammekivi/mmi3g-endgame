/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZTV17CIconrendererImpl=0x0955c314 memset=0x0804b7cc _ZN17CIconrendererImplC1Ev=0x0855baac _ZN17CIconrendererImplD1Ev=0x0855bb74 _ZN17CIconrendererImplD0Ev=0x0855bc10 _ZThn108_N17CIconrendererImplD1Ev=0x0855bb68 _ZThn108_N17CIconrendererImplD0Ev=0x0855bc04 _ZN17CIconrendererImpl32requestResourceIdForTMCEventIconERKiS1_=0x0855bcd0 _ZN17CIconrendererImpl27requestResourceIdForPOIIconERKiS1_=0x0855be08 _ZN17CIconrendererImpl38requestRenderingInformationForRoadIconERKiS1_=0x0855bf48 _ZN20CSPHIconrendererStubC2Ev=0x0905e5b0 _ZN20CSPHIconrendererStubD2Ev=0x0905e5dc _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN11CIconFinderC1EP12CIconLibrary=0x08d1c404 _ZN11CIconFinderD1Ev=0x08d1c43c _ZN11CFontFinderC1EP12CFontLibrary=0x08d1d3c4 _ZN11CFontFinderD1Ev=0x08d1d40c _ZN19CIconrendererDeviceC1Ev=0x0855c650 _ZN19CIconrendererDeviceD1Ev=0x0855c6b8 _ZN8CIconKeyC1Ei=0x08d1c1c8 _ZN8CIconKeyD1Ev=0x08d1c1fc _ZN11CIconBitmapD1Ev=0x08c74f10 _ZN18CRoadIconRenderingC1Ev=0x0905e100 _ZN18CRoadIconRenderingD1Ev=0x0905e142 _ZN22CSPHIconrendererClientC1Ev=0x0855c1f0 _ZN22CSPHIconrendererClientD1Ev=0x0855c274 */
#include "CIconrendererImpl.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceRequests __asm__("d_09ce02cc");
extern const CHBTraceInfo traceConstruction __asm__("d_09ce02d8");
extern const CHBTraceInfo traceConsole __asm__("d_09ce02a8");

extern const char s_requestTmc[] __asm__("s_0955c3c4");
extern const char s_icon[] __asm__("s_0955c3f4");
extern const char s_mainMap[] __asm__("s_0955c3fc");
extern const char s_day[] __asm__("s_0955c404");
extern const char s_view2d[] __asm__("s_0955c408");
extern const char s_tmc[] __asm__("s_0955c40c");
extern const char s_responseTmc[] __asm__("s_0955c410");
extern const char s_invalidTmc[] __asm__("s_0955c438");
extern const char s_requestPoi[] __asm__("s_0955c468");
extern const char s_poiName[] __asm__("s_0955c49c");
extern const char s_subName[] __asm__("s_0955c4a4");
extern const char s_hmi[] __asm__("s_0955c4ac");
extern const char s_poi[] __asm__("s_0955c4b0");
extern const char s_responsePoi[] __asm__("s_0955c4b4");
extern const char s_invalidPoi[] __asm__("s_0955c4d8");
extern const char s_requestRoad[] __asm__("s_0955c500");
extern const char s_number[] __asm__("s_0955c538");
extern const char s_sign[] __asm__("s_0955c53c");
extern const char s_label[] __asm__("s_0955c544");
extern const char s_bitmap[] __asm__("s_0955c588");
extern const char s_fontName[] __asm__("s_0955c5c0");
extern const char s_bold[] __asm__("s_0955c5c8");
extern const char s_font[] __asm__("s_0955c5d4");
extern const char s_responseRoad[] __asm__("s_0955c5f4");
extern const char s_invalidRoad[] __asm__("s_0955c620");

extern "C" void *memset(void *data, int value, unsigned size);
int formatText(char *text, const char *format, ...) __asm__("FUN_0804bf58");

CIconrendererImpl::CIconrendererImpl()
    : m_archive(CStyleArchive::instance()), m_icons(m_archive->icons()), m_fonts(m_archive->fonts())
{
    CHBTrace trace(&traceConstruction);
    m_iconWidth = 0;
    m_iconHeight = 0;
    m_poiWidth = 0;
    m_poiHeight = 0;
    m_lastCategory = -1;
    m_lastSubIndex = -1;
    m_lastRoadIcon = -1;
    m_lastTextLength = -1;
    m_lastIcon = -1;
    m_roadWidth = 0;
    m_roadHeight = 0;
}

CIconrendererImpl::~CIconrendererImpl()
{
    CHBTrace trace(&traceConstruction);
}

void CIconrendererImpl::requestResourceIdForTMCEventIcon(const int &icon, const int &subIndex)
{
    CHBTrace trace(&traceRequests);
    trace.info(s_requestTmc, icon, subIndex);
    char name[20];
    CIconKey key(7);
    formatText(name, s_icon, icon);
    key.set(s_mainMap, 0);
    key.set(s_day, 1);
    key.set(s_view2d, 2);
    key.set(s_tmc, 3);
    key.set(name, 6);
    CIconEntry *entry;
    if (m_icons.find(key, entry) > 0) {
        int id;
        switch (subIndex) {
        case 0:
            id = entry->m_dayId;
            break;
        case 1:
            id = entry->m_nightId;
            break;
        default:
            id = -1;
            break;
        }
        trace.info(s_responseTmc, id);
        responseResourceIdForTMCEventIcon(id);
    } else {
        trace.info(s_invalidTmc);
        responseResourceIdForTMCEventIcon(-1);
    }
}

void CIconrendererImpl::requestResourceIdForPOIIcon(const int &category, const int &subIndex)
{
    CHBTrace trace(&traceRequests);
    trace.info(s_requestPoi, category, subIndex);
    char name[20];
    char subName[20];
    CIconKey key(7);
    formatText(name, s_poiName, category);
    formatText(subName, s_subName, subIndex);
    key.set(s_hmi, 0);
    key.set(s_day, 1);
    key.set(s_view2d, 2);
    key.set(s_poi, 3);
    key.set(name, 5);
    key.set(subName, 6);
    CPoiEntry *entry;
    if (m_icons.find(key, entry) > 0) {
        trace.info(s_responsePoi, entry->m_id);
        responseResourceIdForPOIIcon(entry->m_id);
    } else {
        trace.info(s_invalidPoi);
        responseResourceIdForPOIIcon(-1);
    }
}

void CIconrendererImpl::requestRenderingInformationForRoadIcon(const int &icon, const int &textLength)
{
    CHBTrace trace(&traceRequests);
    trace.info(s_requestRoad, icon, textLength);
    char name[20];
    CRoadIconRendering rendering;
    memset(&rendering, 0, sizeof(rendering));
    CIconKey key(7);
    CIconBitmap bitmap;
    formatText(name, s_number, icon);
    key.set(s_hmi, 0);
    key.set(s_day, 1);
    key.set(s_view2d, 2);
    key.set(s_sign, 3);
    key.set(s_sign, 5);
    key.set(name, 6);
    CRoadIconEntry *entry;
    if (m_icons.find(key, entry) > 0) {
        int index = 0;
        switch (textLength) {
        case 1:
        case 2:
        case 3:
            index = 0;
            break;
        default:
            if (textLength > 3)
                index = 1;
            break;
        }
        int id = entry->m_variants[index].m_id;
        rendering.m_fontColor = entry->m_variants[index].m_fontColor;
        int fontIndex = entry->m_variants[index].m_fontIndex;
        int labelX = entry->m_variants[index].m_labelX;
        int labelY = entry->m_variants[index].m_labelY;
        int labelWidth = entry->m_variants[index].m_labelWidth;
        int labelHeight = entry->m_variants[index].m_labelHeight;
        trace.info(s_label, labelX, labelY, labelWidth, labelHeight, fontIndex, rendering.m_fontColor);
        if (m_archive->load(id, bitmap)) {
            int width = bitmap.width();
            int height = bitmap.height();
            rendering.m_deltaX = labelX + (labelWidth - width) / 2;
            rendering.m_deltaY = labelY + (labelHeight - height) / 2;
            trace.info(s_bitmap, width, height, rendering.m_deltaX, rendering.m_deltaY);
            char fontName[20];
            formatText(fontName, s_fontName, fontIndex);
            key.set(s_mainMap, 0);
            key.set(fontName, 6);
            CFontEntry font;
            if (m_icons.find(key, font)) {
                trace.info(s_bold, font.m_bold);
                rendering.m_fontSize = font.m_size;
                if (font.m_bold)
                    rendering.m_font = 2;
                else
                    rendering.m_font = 1;
                trace.info(s_font, rendering.m_fontSize, rendering.m_font);
            }
        }
        trace.info(s_responseRoad, id);
        responseRenderingInformationForRoadIcon(id, rendering);
    } else {
        trace.info(s_invalidRoad);
        responseRenderingInformationForRoadIcon(-1, rendering);
    }
}

struct CConsoleOption;
struct CConsoleArguments;

extern const CConsoleArguments consoleArguments __asm__("d_09ce028c");
extern const CConsoleOption commandOption __asm__("d_09ce027c");
extern const CConsoleOption firstOption __asm__("d_09ce026c");
extern const CConsoleOption secondOption __asm__("d_09ce025c");

int readOption(const CConsoleArguments *arguments, const CConsoleOption *option, int *value) __asm__("FUN_0807c07c");
int iconrendererCommand() __asm__("FUN_0855c2d4");

int iconrendererCommand()
{
    CHBTrace trace(&traceConsole);
    int command = 0;
    int first = 0;
    int second = 0;
    readOption(&consoleArguments, &commandOption, &command);
    readOption(&consoleArguments, &firstOption, &first);
    readOption(&consoleArguments, &secondOption, &second);
    CSPHIconrendererClient client;
    switch (command) {
    case 1:
        client.requestResourceIdForTMCEventIcon(first, second);
        break;
    case 2:
        client.requestResourceIdForPOIIcon(first, second);
        break;
    case 3:
        client.requestRenderingInformationForRoadIcon(first, second);
        break;
    }
    return 0;
}
