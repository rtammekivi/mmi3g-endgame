/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN24CISLitDirectoryReferenceC1ERKS_=0x08cc4e1c _ZN20CISLitTilesReferenceC1ERKS_=0x08cdd418 _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 _ZN6CGTaskC2Ev=0x080b3c50 _ZN6CGTaskD2Ev=0x080b3c60 _ZTV38CGLitPoiExtendedElementInformationTask=0x09812a58 _ZN38CGLitPoiExtendedElementInformationTaskC1EP15CGLitControllerijyitRK24CISLitDirectoryReferenceRK20CISLitTilesReferenceRK7CHBListItE=0x08c9e4ec _ZN7CHBListItEC1ERKS0_=0x0808aadc _ZN7CHBListI13SGElementTextEC1Ev=0x08c89ae4 _ZN7CHBListI13SGElementTextEC1ERKS1_=0x08c88b20 _ZN7CHBListI13SGElementTextED1Ev=0x08c88144 _ZN7CHBListI13SGElementTextE7reserveEi=0x08c8ad8c _Z10hbListCopyI13SGElementTextEvPT_PKS1_i=0x08c88a70 _ZN7CHBListI13SGElementTextE6resizeEiRKS0_=0x08c9e6ac _ZN7CHBListI13SGElementTextE6insertEiiPKS0_=0x08c9e75c _ZN9CHBStringD1Ev=0x08077774 */
#define CHBLIST_CTOR_OUT_OF_LINE
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGLitTasks.h"

extern const CGnTraceContext traceComplete __asm__("d_09812cf8");
extern const char textController[] __asm__("s_09812c40");
extern const char textEmpty[] __asm__("d_09812c50");

template <> CHBList<unsigned short>::CHBList(const CHBList<unsigned short> &other);
template <> CHBList<SGElementText>::CHBList();
template <> CHBList<SGElementText>::CHBList(const CHBList<SGElementText> &other);
template <> CHBList<SGElementText>::~CHBList();
template <> void CHBList<SGElementText>::reserve(int n);
template <> void hbListCopy(SGElementText *to, const SGElementText *from, int n);

const char *getDetails(const void *container) __asm__("FUN_08ccaf60");

bool CGLitPoiExtendedElementInformationTask::getDetailLine(const void *container, int key, char *line)
{
    CGnTraceNull trace;
    const char *text = getDetails(container);
    bool invalid = !text || !line;
    if (invalid)
        return false;
    while (*text) {
        if (*text == key) {
            text++;
            int i = 0;
            while (i < 255 && *text && *text != '\n')
                line[i++] = *text++;
            line[i] = 0;
            return true;
        }
        while (*text) {
            if (*text++ == '\n')
                break;
        }
    }
    return false;
}

CGLitPoiExtendedElementInformationTask::CGLitPoiExtendedElementInformationTask(
    CGLitController *controller, int token, unsigned layer, unsigned long long container, int elementIndex,
    unsigned short language, const CISLitDirectoryReference &litDirectory, const CISLitTilesReference &litTiles,
    const CHBList<unsigned short> &types)
    : m_controller(controller), m_token(token), m_layer(layer), m_container(container), m_elementIndex(elementIndex),
      m_language(language), m_litDirectory(litDirectory), m_litTiles(litTiles), m_types(types), m_result(0)
{
    CGnTraceNull trace;
}

CGLitPoiExtendedElementInformationTask *CGLitPoiExtendedElementInformationTask::create(
    CGLitController *controller, int token, unsigned layer, int elementIndex, unsigned long long container,
    unsigned short language, const CISLitDirectoryReference &litDirectory, const CISLitTilesReference &litTiles,
    const CHBList<unsigned short> &types)
{
    CGnTraceNull trace;
    return new CGLitPoiExtendedElementInformationTask(controller, token, layer, container, elementIndex, language,
                                                      litDirectory, litTiles, types);
}

void CGLitPoiExtendedElementInformationTask::complete()
{
    CGnTraceScope trace(&traceComplete);
    if (m_controller) {
        m_controller->responseGetExtendedElementInformation(m_token, m_texts, m_result);
    } else {
        GN_ASSERT(&traceComplete, GnError, 373, textController, (textEmpty));
    }
    m_litDirectory.release();
    m_litTiles.release();
}

template void CHBList<SGElementText>::resize(int n, const SGElementText &fill);
template void CHBList<SGElementText>::insert(int index, int n, const SGElementText *values);
