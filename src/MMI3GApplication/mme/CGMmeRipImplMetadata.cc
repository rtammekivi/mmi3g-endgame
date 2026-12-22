/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 d_09a31390=0x09a31390 _ZN12CRipMetadataC1ERKS_=0x083d87e4 memset=0x0804b7cc memcpy=0x08049910 */
#include "CGMmeRipImpl.h"
#include "CGMmeRipMetadata.h"

extern "C" void *memset(void *data, int value, unsigned size);

extern const CHBTraceInfo traceApi __asm__("d_09cda2ac");
extern const char sUnknownIdInLine[] __asm__("s_094fa374");
extern const char sSetMetadataFailed[] __asm__("s_094fa3bc");
extern const char sUnknownId[] __asm__("s_094fa4d4");

const char *metadataTypeName(int type) __asm__("FUN_08f74628");

void CGMmeRipImpl::setMetadata(const CRipFileMetadataList &files)
{
    CHBTrace trace(&traceApi);
    int isOk = 1;
    int reason = ERRORREASON_UNSPECIFIED;
    if (m_api->isConnected()) {
        for (int line = 0; line < files.count(); line++) {
            const unsigned long long &fileId = files[line].m_fileId;
            const CRipMetadataList &metadata = files[line].m_metadata;
            CMmeMetadataFields fields;
            memset(&fields, 0, sizeof fields);
            int count = metadata.count();
            for (int i = 0; i < count; i++) {
                CRipMetadata entry = metadata[i];
                switch (entry.m_type) {
                case 0:
                    fields.m_title = entry.m_text.c_str();
                    break;
                case 1:
                    fields.m_artist = entry.m_text.c_str();
                    break;
                case 2:
                    fields.m_composer = entry.m_text.c_str();
                    break;
                case 3:
                    fields.m_album = entry.m_text.c_str();
                    break;
                case 4:
                    fields.m_genre = entry.m_text.c_str();
                    break;
                case 5:
                    fields.m_comment = entry.m_text.c_str();
                    break;
                case 6:
                    fields.m_year = entry.m_date.m_year;
                    fields.m_month = entry.m_date.m_month;
                    fields.m_day = entry.m_date.m_day;
                    break;
                case 7:
                    fields.m_trackNumber = entry.m_number;
                    break;
                case 8:
                    fields.m_discNumber = entry.m_number;
                    break;
                default:
                    trace.warning(sUnknownIdInLine, entry.m_type, metadataTypeName(entry.m_type), i, line);
                    break;
                }
            }
            int result = m_api->setMetadata(fileId, &fields);
            if (result) {
                isOk = 0;
                reason = errorReason(result);
                trace.error(sSetMetadataFailed, fileId, apiResultName(result));
            }
        }
    } else {
        isOk = 0;
        reason = ERRORREASON_NOT_CONNECTED;
    }
    m_dmsAccess.tableChanged(tableMmelibLibrary);
    m_if.responseSetMetadata(isOk, reason);
}

void CGMmeRipImpl::setMetadata(const unsigned long long &fileId, const CRipMetadataList &metadata)
{
    CHBTrace trace(&traceApi);
    if (m_api->isConnected()) {
        CMmeMetadataFields fields;
        memset(&fields, 0, sizeof fields);
        int count = metadata.count();
        for (int i = 0; i < count; i++) {
            CRipMetadata entry = metadata[i];
            switch (entry.m_type) {
            case 0:
                fields.m_title = entry.m_text.c_str();
                break;
            case 1:
                fields.m_artist = entry.m_text.c_str();
                break;
            case 2:
                fields.m_composer = entry.m_text.c_str();
                break;
            case 3:
                fields.m_album = entry.m_text.c_str();
                break;
            case 4:
                fields.m_genre = entry.m_text.c_str();
                break;
            case 5:
                fields.m_comment = entry.m_text.c_str();
                break;
            case 6:
                fields.m_year = entry.m_date.m_year;
                fields.m_month = entry.m_date.m_month;
                fields.m_day = entry.m_date.m_day;
                break;
            case 7:
                fields.m_trackNumber = entry.m_number;
                break;
            case 8:
                fields.m_discNumber = entry.m_number;
                break;
            default:
                trace.warning(sUnknownId, entry.m_type, metadataTypeName(entry.m_type), i);
                break;
            }
        }
        int result = m_api->setMetadata(fileId, &fields);
        if (result) {
            handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
            trace.error(sSetMetadataFailed, fileId, apiResultName(result));
        }
    } else {
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_NOT_CONNECTED, noRipError);
    }
}
