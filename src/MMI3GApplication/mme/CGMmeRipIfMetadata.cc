/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c d_09a31390=0x09a31390 */
#include "CGMmeRipImpl.h"
#include "CGMmeRipIf.h"
#include "CGMmeRipMetadata.h"

extern const CHBTraceInfo ripRequestTrace __asm__("d_09cda754");
extern const char sSetMetadata[] __asm__("s_094fcbbc");
extern const char sText[] __asm__("s_094fcbec");
extern const char sDate[] __asm__("s_094fcc00");
extern const char sNumber[] __asm__("s_094fcc2c");
extern const char sUnknown[] __asm__("s_094fcc40");

const char *metadataTypeName(int type) __asm__("FUN_08f74628");

void CGMmeRipIf::setMetadata(const unsigned long long &fileId, const CRipMetadataList &metadata)
{
    CHBTrace trace(&ripRequestTrace);
    trace.info(sSetMetadata, fileId);
    int count = metadata.count();
    if (trace.isEnabled(8)) {
        for (int i = 0; i < count; i++) {
            const CRipMetadata &entry = metadata[i];
            switch (entry.m_type) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                trace.info(sText, i, metadataTypeName(entry.m_type), entry.m_text.c_str());
                break;
            case 6:
                trace.info(sDate, i, metadataTypeName(entry.m_type), entry.m_date.m_year, entry.m_date.m_month, entry.m_date.m_day);
                break;
            case 7:
            case 8:
                trace.info(sNumber, i, metadataTypeName(entry.m_type), entry.m_number);
                break;
            default:
                trace.warning(sUnknown, entry.m_type, metadataTypeName(entry.m_type), i);
                break;
            }
        }
    }
    m_impl->setMetadata(fileId, metadata);
}
