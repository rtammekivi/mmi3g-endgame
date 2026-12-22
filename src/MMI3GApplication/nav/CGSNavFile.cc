/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: fopen=0x0804b778 fclose=0x0804b98c fscanf=0x0804976c _ZN10CGSNavFileC1Ei=0x08dc1c2c _ZN10CNavIdListC1Ev=0x08099b5c _ZN14CGSNavFileDataC2Ev=0x08dc0508 _ZN16CGSNavFileEventsC1EP10CGSNavFile=0x08dc0d34 _ZN17CGSNavFileCommandC1Ei=0x08dc0a90 _ZN17CNavValueListPageC1Ev=0x08106ef0 _ZN18CGSNavTownLocationC1Ev=0x08dc0acc _ZN20CGSNavStreetLocationC1Ev=0x08dc0ae4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGSNavFile.h"

struct FILE;
extern "C" {
FILE *fopen(const char *name, const char *mode);
int fscanf(FILE *file, const char *format, ...);
int fclose(FILE *file);
}

extern const CHBTraceInfo traceInfo __asm__("d_09d0f9e8");
extern const char prepareListFormat[] __asm__("s_09850a04");
extern const char extensionScl[] __asm__("s_09850a30");
extern const char typeSclText[] __asm__("s_09850a38");
extern const char formatScl[] __asm__("s_09850a50");
extern const char extensionSml[] __asm__("s_09850a54");
extern const char typeSmlText[] __asm__("s_09850a5c");
extern const char formatSml[] __asm__("s_09850a74");
extern const char extensionTef[] __asm__("s_09850a78");
extern const char typeTefText[] __asm__("s_09850a80");
extern const char formatTef[] __asm__("s_09850a98");
extern const char readMode[] __asm__("s_09850a9c");
extern const char typeFormat[] __asm__("s_09850aa0");
extern const char fileTypeFormat[] __asm__("s_09850aa8");
extern const char provideStatusFormat[] __asm__("s_09850ac0");
extern const char statusFailedText[] __asm__("s_09850ad8");
extern const char loadingText[] __asm__("s_09850af0");
extern const char emptyText[] __asm__("s_09850b00");
extern const GSNavFileCallback listInfoCallback __asm__("d_09850c74");
extern const GSNavFileCallback valueListCallback __asm__("d_09850c7c");
extern const GSNavFileCallback prepareListCallback __asm__("d_09850c84");
extern const GSNavFileCallback attachCallback __asm__("d_09850c8c");

CGSNavFile::CGSNavFile(int id)
    : m_attachCommand(id), m_observer(0), m_isLoading(0), m_proxy(0), m_request(0), m_criterion(0), m_events(this)
{
    m_events.connect(0x8000000e, listInfoCallback);
    m_events.connect(0x80000000, valueListCallback);
    m_events.connect(0x80000006, prepareListCallback);
    m_attachCommand.connect(this, attachCallback, 0, 0);
}

void CGSNavFile::responsePrepareListFileResult()
{
    CHBTrace trace(&traceInfo);
    if (!m_proxy)
        return;
    int state;
    m_path = m_proxy->getLI_SpeakableContent(state);
    if (state == NAV_STATE_VALID) {
        trace.info(prepareListFormat, m_path.c_str());
        m_isLoading = 0;
        m_preparedPath.set(m_path);
    }
}

void CGSNavFile::determineFileType()
{
    CHBTrace trace(&traceInfo);
    if (m_path.find(extensionScl) != m_path.end()) {
        trace.info(typeSclText);
        m_format = formatScl;
    } else if (m_path.find(extensionSml) != m_path.end()) {
        trace.info(typeSmlText);
        m_format = formatSml;
    } else if (m_path.find(extensionTef) != m_path.end()) {
        trace.info(typeTefText);
        m_format = formatTef;
    } else {
        FILE *file = fopen(m_path.c_str(), readMode);
        if (file) {
            char type[256];
            fscanf(file, typeFormat, type);
            trace.info(fileTypeFormat, type);
            m_format = type;
            fclose(file);
        }
    }
}

void CGSNavFile::updateFileStatus()
{
    CHBTrace trace(&traceInfo);
    if (!m_isLoading) {
        if (!m_path.isEmpty()) {
            determineFileType();
            trace.info(provideStatusFormat, m_path.c_str());
        } else {
            m_format = formatSml;
            trace.info(statusFailedText);
        }
        m_fileInfo.set(m_path, 0, m_format);
    } else {
        trace.info(loadingText);
        m_fileInfo.set(emptyText, 1, emptyText);
    }
}
