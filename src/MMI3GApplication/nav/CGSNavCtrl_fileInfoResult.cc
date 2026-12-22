/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 memset=0x0804b7cc _ZN16CGSNavFileFormatC1ERK9CHBStringRKc=0x08dba290 */
#include "CGSNavCtrl.h"

class CGSNavFileFormat {
public:
    CGSNavFileFormat(const CHBString &name, const char &mask);
    const CHBString &name() const { return *(const CHBString *)&m_name; }

    const char *m_name;
    char m_mask;
};

struct SGSNavFileFormats {
    CGSNavFileFormat m_formats[7];
};

extern const CHBTraceInfo traceInfo __asm__("d_09d0f9b8");
extern const char emptyText[] __asm__("s_0984ff04");
extern const char separator[] __asm__("s_0985051c");
extern const char formatSml[] __asm__("s_09850520");
extern const char formatTef[] __asm__("s_09850524");
extern const char formatOscl[] __asm__("s_0984fe44");
extern const char formatPscl[] __asm__("s_0984fe3c");
extern const char formatOsct[] __asm__("s_0984fe58");
extern const char formatPsct[] __asm__("s_0984fe50");
extern const char formatScn[] __asm__("s_09850528");
extern const char resultFormat[] __asm__("s_0985052c");

void CGSNavCtrl::responseSP_FileInfoResult(int token, const CHBString &spell)
{
    CHBTrace trace(&traceInfo);
    CHBString formats(emptyText);
    for (int i = 0; i < m_fileFormats.count(); i++) {
        formats.append(m_fileFormats.at(i));
        formats.append(separator);
    }
    CHBString ids(emptyText);
    const char other = 1;
    const char poi = 2;
    SGSNavFileFormats table = {{
        CGSNavFileFormat(formatSml, other | poi), CGSNavFileFormat(formatTef, other | poi), CGSNavFileFormat(formatOscl, other),
        CGSNavFileFormat(formatPscl, poi),        CGSNavFileFormat(formatOsct, other),      CGSNavFileFormat(formatPsct, poi),
        CGSNavFileFormat(formatScn, poi),
    }};
    if (spell.length()) {
        char speller = spell.at(0) == 'P' ? poi : other;
        for (int i = 0; i < m_fileIds.count();) {
            bool isRemoved = false;
            for (int j = 0; j <= 6 && !isRemoved; j++) {
                if (m_fileIds.at(i) == table.m_formats[j].name() && !(table.m_formats[j].m_mask & speller)) {
                    m_fileIds.remove(i, i);
                    isRemoved = true;
                }
            }
            if (!isRemoved) {
                ids.append(m_fileIds.at(i));
                i++;
                ids.append(separator);
            }
        }
    }
    trace.info(resultFormat, requestType(), ids.c_str(), formats.c_str(), m_fileInfoResult, m_fileInfoPath.c_str());
    m_infoPath.set(m_fileInfoPath);
    selectToken(token);
    sendGetFileInfoFromIdResult(m_fileIds, m_fileFormats, int(m_fileInfoResult), m_fileInfoPath);
}
