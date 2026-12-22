/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 */
#include "CGMmeRipDmsAccess.h"

extern const CHBTraceInfo traceLookup __asm__("d_09cdab64");
extern const char sEncodeFormatsEmpty[] __asm__("s_09500c50");
extern const char sEncodeFormatsInvalid[] __asm__("s_09500c8c");
extern const char sFoldersEmpty[] __asm__("s_09500cc4");
extern const char sFoldersInvalid[] __asm__("s_09500cf8");
extern const char sMediaStoresEmpty[] __asm__("s_09500d10");
extern const char sMediaStoresInvalid[] __asm__("s_09500d48");
extern const char sMoveDeleteNull[] __asm__("s_095010fc");
extern const char sMoveDeleteSize[] __asm__("s_09501118");
extern const char sPathAndName[] __asm__("s_09501150");
extern const char sMoveDeleteEmpty[] __asm__("s_095011a4");
extern const char sFolderDeleteNull[] __asm__("s_095012c8");
extern const char sFolderDeleteSize[] __asm__("s_095012e8");
extern const char sFolderForDelete[] __asm__("s_09501320");
extern const char sFolderDeleteEmpty[] __asm__("s_0950138c");

bool CGMmeRipDmsAccess::isEncodeFormatValid(const unsigned long long &encodeFormatId)
{
    CHBTrace trace(&traceLookup);
    bool valid = false;
    if (m_encodeFormats) {
        unsigned count = m_encodeFormats->rowCount();
        if (count) {
            CMediaRow row;
            CHBVariant64 value;
            for (unsigned i = 0; i < count; i++) {
                m_encodeFormats->row(i, row);
                value = row.get(0);
                if (encodeFormatId == (unsigned long long)value.toInt64()) {
                    valid = true;
                    break;
                }
            }
        } else {
            trace.info(sEncodeFormatsEmpty);
        }
    } else {
        trace.error(sEncodeFormatsInvalid);
    }
    return valid;
}

unsigned long long CGMmeRipDmsAccess::getMsIdForFolderId(const unsigned long long &folderId, CHBString &basePath)
{
    CHBTrace trace(&traceLookup);
    unsigned long long mediaId = 0;
    if (m_folders) {
        unsigned count = m_folders->rowCount();
        if (count) {
            CMediaRow row;
            CHBVariant64 value;
            for (unsigned i = 0; i < count; i++) {
                m_folders->row(i, row);
                value = row.get(0);
                if (folderId == (unsigned long long)value.toInt64()) {
                    value = row.get(1);
                    unsigned long long id = value.toInt64();
                    value = row.get(3);
                    basePath = value.toString();
                    mediaId = id;
                    break;
                }
            }
        } else {
            trace.info(sFoldersEmpty);
        }
    } else {
        trace.error(sFoldersInvalid);
    }
    return mediaId;
}

bool CGMmeRipDmsAccess::isValidMediaStore(const unsigned long long &mediaId)
{
    CHBTrace trace(&traceLookup);
    bool valid = false;
    if (m_mediaStores) {
        unsigned count = m_mediaStores->rowCount();
        if (count) {
            CMediaRow row;
            CHBVariant64 value;
            for (unsigned i = 0; i < count; i++) {
                m_mediaStores->row(i, row);
                value = row.get(0);
                if (mediaId == (unsigned long long)value.toInt64()) {
                    valid = true;
                    break;
                }
            }
        } else {
            trace.info(sMediaStoresEmpty);
        }
    } else {
        trace.error(sMediaStoresInvalid);
    }
    return valid;
}

bool CGMmeRipDmsAccess::getPathAndNameFromView(unsigned index, unsigned long long &fileId, unsigned long long &mediaId,
                                               CHBString &mountPath, CHBString &basePath, CHBString &fileName)
{
    bool found = false;
    CHBTrace trace(&traceLookup);
    if (!m_moveDelete) {
        trace.error(sMoveDeleteNull);
        return false;
    }
    unsigned count = m_moveDelete->rowCount();
    trace.info(sMoveDeleteSize, count);
    bool inRange = count && index < count;
    if (inRange) {
        CMediaRow row;
        CHBVariant64 value;
        m_moveDelete->row(index, row);
        value = row.get(0);
        fileId = value.toInt64();
        value = row.get(1);
        mediaId = value.toInt64();
        value = row.get(2);
        fileName = value.toString();
        value = row.get(3);
        basePath = value.toString();
        value = row.get(4);
        mountPath = value.toString();
        found = true;
        trace.info(sPathAndName, fileId, mediaId, fileName.c_str(), basePath.c_str(), mountPath.c_str());
    } else {
        trace.info(sMoveDeleteEmpty);
    }
    return found;
}

bool CGMmeRipDmsAccess::getFolderForDelete(unsigned index, unsigned long long &mediaId, unsigned long long &folderId,
                                           CHBString &mountPath, CHBString &basePath, CHBString &folderName,
                                           unsigned long long &folderCount, unsigned long long &fileCount)
{
    bool found = false;
    CHBTrace trace(&traceLookup);
    if (!m_folderDelete) {
        trace.error(sFolderDeleteNull);
        return false;
    }
    unsigned count = m_folderDelete->rowCount();
    trace.info(sFolderDeleteSize, count);
    bool inRange = count && index < count;
    if (inRange) {
        CMediaRow row;
        CHBVariant64 value;
        m_folderDelete->row(index, row);
        value = row.get(0);
        folderId = value.toInt64();
        value = row.get(1);
        folderName = value.toString();
        value = row.get(2);
        basePath = value.toString();
        value = row.get(3);
        folderCount = value.toInt64();
        value = row.get(4);
        fileCount = value.toInt64();
        value = row.get(5);
        mediaId = value.toInt64();
        value = row.get(6);
        mountPath = value.toString();
        found = true;
        trace.info(sFolderForDelete, mediaId, folderId, basePath.c_str(), mountPath.c_str(), folderCount, fileCount);
    } else {
        trace.info(sFolderDeleteEmpty);
    }
    return found;
}
