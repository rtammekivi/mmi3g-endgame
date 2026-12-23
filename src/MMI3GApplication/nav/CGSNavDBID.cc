/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: fopen=0x0804b778 fclose=0x0804b98c _ZN10CGSNavDBIDC1Ei=0x08dc2af0 _ZN14CGSNavDbIdDataC2Ev=0x08dc2894 _ZN14CNavStringListC1ERKS_=0x0806c508 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN17CGSNavDbIdCommandC1Ei=0x08dc2ab4 _ZN21CGSNavCountryLocationC1ERK12CNavLocation=0x08dc2b8c _ZN12CNavLocationD2Ev=0x080ff20c _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZTV10CGSNavDBID=0x09850e28 */
#include "CGSNavDBID.h"

struct FILE;
extern "C" {
FILE *fopen(const char *name, const char *mode);
int fclose(FILE *file);
int fgetc(FILE *file) __asm__("FUN_0804bf04");
}

extern const CHBTraceInfo traceInfo __asm__("d_09d0fa24");
extern const CHBTraceInfo eventTraceInfo __asm__("d_09d0fa18");
extern const char readMode[] __asm__("s_09850e70");
extern const GSNavDbIdCallback attachCallback __asm__("d_09850e74");
extern const char idRequest[] __asm__("s_09850e7c");
extern const char optionsFormat[] __asm__("s_09850e80");
extern const char emptyText[] __asm__("s_09850e94");
extern const char sizeFormat[] __asm__("s_09850ea8");
extern const char entryFormat[] __asm__("s_09850ec0");

CGSNavDBID::CGSNavDBID(int id) : m_attachCommand(id), m_proxy(0)
{
    m_attachCommand.connect(this, attachCallback, 0, 0);
}

int CGSNavDBID::countEntries(const CHBString &name)
{
    int column = 0;
    int count = 0;
    FILE *file = fopen(name.c_str(), readMode);
    if (!file) {
    } else {
        char c;
        goto next;
        do {
            if (column == 0) {
                int isContent = c != '\n';
                int isData = c != '#';
                if (isContent & isData)
                    count++;
            }
            if (c == '\n')
                column = 0;
            else
                column++;
        next:
            c = fgetc(file);
        } while (c != -1);
        fclose(file);
    }
    return count;
}

void CGSNavDBID::requestIds(int, const CNavAppStringList &names, int, const CHBString &file, const CHBString &options)
{
    CHBTrace trace(&traceInfo);
    m_isLocationSet.set(1);
    CGSNavCountryLocation location(*m_location.location());
    CHBString country;
    location.getCountry(country);
    CHBString type(idRequest);
    CHBString request;
    if (request.format(optionsFormat, country.c_str(), file.c_str()) == 1 && m_proxy)
        m_proxy->requestNames(this, names, type, options, request);
    else
        m_result.set(emptyText, 0);
}

void CGSNavDBID::processEvent(const CSGNavAppNotificationEvent &event)
{
    CHBTrace trace(&eventTraceInfo);
    if (event.m_id == 0x8000000f && m_proxy) {
        int state;
        CNavStringList infos(m_proxy->getLI_NameTexts(state));
        if (state == NAV_STATE_VALID) {
            int count = infos.count();
            trace.info(sizeFormat, count);
            for (int i = 0; i < count; i++)
                trace.info(entryFormat, i, infos.at(i).c_str());
            if (count > 0) {
                CHBString name(infos.at(0));
                m_result.set(name, countEntries(infos.at(0)));
            } else {
                m_result.set(emptyText, 0);
            }
        }
    }
}
