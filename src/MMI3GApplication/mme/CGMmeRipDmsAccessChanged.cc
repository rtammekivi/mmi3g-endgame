/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 */
#include "CGMmeRipDmsAccess.h"
#include "CGMmeRipImpl.h"

extern const CHBTraceInfo traceChanged __asm__("d_09cdab88");
extern const CHBTraceInfo traceValues __asm__("d_09cdab7c");
extern const char sEncodeFormatsSize[] __asm__("s_09500d7c");
extern const char sEncoder[] __asm__("s_09500dac");
extern const char sFoldersSize[] __asm__("s_09500df0");
extern const char sFolder[] __asm__("s_09500e1c");
extern const char sMediaStoresSize[] __asm__("s_09500e64");
extern const char sMediaStore[] __asm__("s_09500e94");
extern const char sMoveDeleteSize[] __asm__("s_09501078");
extern const char sMoveDelete[] __asm__("s_095010a8");
extern const char sFolderDeleteSize[] __asm__("s_0950121c");
extern const char sFolderDelete[] __asm__("s_0950124c");
extern const char sCopyQueueSizeSize[] __asm__("s_09501498");
extern const char sCopyQueueSize[] __asm__("s_095014c0");
extern const char sEncodeFormatsView[] __asm__("s_095014e4");
extern const char sFoldersView[] __asm__("s_09501510");
extern const char sMediaStoresView[] __asm__("s_09501534");
extern const char sMoveDeleteView[] __asm__("s_0950155c");
extern const char sFolderDeleteView[] __asm__("s_09501584");
extern const char sCopyQueueSizeView[] __asm__("s_095015b0");
extern const char sUnhandledView[] __asm__("s_095015dc");

void CGMmeRipDmsAccess::encodeFormatsChanged(CMediaResultSet *view)
{
    CHBTrace trace(&traceChanged);
    unsigned count = view->rowCount();
    trace.info(sEncodeFormatsSize, count);
    if (count && m_encodeFormats) {
        CMediaRow row;
        CHBVariant64 value;
        CHBString name;
        CHBString codec;
        unsigned long long encodeFormatId = 0;
        int bitrate = 0;
        for (unsigned i = 0; i < count; i++) {
            m_encodeFormats->row(i, row);
            value = row.get(0);
            encodeFormatId = value.toInt64();
            value = row.get(1);
            bitrate = value.toInt();
            value = row.get(2);
            name = value.toString();
            value = row.get(3);
            codec = value.toString();
            trace.info(sEncoder, encodeFormatId, name.c_str(), codec.c_str(), bitrate);
        }
        m_listener->encodeFormatsChanged();
    }
}

void CGMmeRipDmsAccess::foldersChanged(CMediaResultSet *view)
{
    CHBTrace trace(&traceChanged);
    unsigned count = view->rowCount();
    trace.info(sFoldersSize, count);
    if (count && m_folders) {
        if (trace.isEnabled(8)) {
            CMediaRow row;
            CHBVariant64 value;
            CHBString name;
            CHBString basePath;
            unsigned long long folderId;
            unsigned long long mediaId;
            for (unsigned i = 0; i < count; i++) {
                m_folders->row(i, row);
                value = row.get(0);
                folderId = value.toInt64();
                value = row.get(1);
                mediaId = value.toInt64();
                value = row.get(2);
                name = value.toString();
                value = row.get(3);
                basePath = value.toString();
                trace.info(sFolder, folderId, mediaId, name.c_str(), basePath.c_str());
            }
        }
        m_listener->foldersChanged();
    }
}

void CGMmeRipDmsAccess::mediaStoresChanged(CMediaResultSet *view)
{
    CHBTrace trace(&traceChanged);
    unsigned count = view->rowCount();
    trace.info(sMediaStoresSize, count);
    if (count && m_mediaStores) {
        if (trace.isEnabled(8)) {
            CMediaRow row;
            CHBVariant64 value;
            CHBString name;
            CHBString mountPath;
            unsigned long long mediaId;
            unsigned long long storageType;
            for (unsigned i = 0; i < count; i++) {
                m_mediaStores->row(i, row);
                value = row.get(0);
                mediaId = value.toInt64();
                value = row.get(1);
                storageType = value.toInt64();
                value = row.get(2);
                name = value.toString();
                value = row.get(3);
                mountPath = value.toString();
                trace.info(sMediaStore, mediaId, (int)storageType, name.c_str(), mountPath.c_str());
            }
        }
        m_listener->mediaStoresChanged();
    }
}

void CGMmeRipDmsAccess::moveDeleteChanged(CMediaResultSet *view)
{
    CHBTrace trace(&traceChanged);
    unsigned count = view->rowCount();
    trace.info(sMoveDeleteSize, count);
    if (count && m_moveDelete && trace.isEnabled(8)) {
        CMediaRow row;
        CHBVariant64 value;
        CHBString fileName;
        CHBString basePath;
        CHBString mountPath;
        unsigned long long fileId;
        unsigned long long mediaId;
        for (unsigned i = 0; i < count; i++) {
            m_moveDelete->row(i, row);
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
            trace.info(sMoveDelete, fileId, mediaId, fileName.c_str(), basePath.c_str(), mountPath.c_str());
        }
    }
    m_listener->moveDeleteChanged(count);
}

void CGMmeRipDmsAccess::folderDeleteChanged(CMediaResultSet *view)
{
    CHBTrace trace(&traceChanged);
    unsigned count = view->rowCount();
    trace.info(sFolderDeleteSize, count);
    if (count && m_folderDelete && trace.isEnabled(8)) {
        CMediaRow row;
        CHBVariant64 value;
        CHBString folderName;
        CHBString basePath;
        CHBString mountPath;
        unsigned long long folderId;
        unsigned long long mediaId;
        unsigned long long folderCount;
        unsigned long long fileCount;
        for (unsigned i = 0; i < count; i++) {
            m_folderDelete->row(i, row);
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
            trace.info(sFolderDelete, folderId, folderName.c_str(), basePath.c_str(), mountPath.c_str(), folderCount,
                       fileCount, mediaId);
        }
    }
    m_listener->folderDeleteChanged(count);
}

void CGMmeRipDmsAccess::copyQueueSizeChanged(CMediaResultSet *view)
{
    unsigned long long size = 0;
    CHBTrace trace(&traceChanged);
    unsigned count = view->rowCount();
    trace.info(sCopyQueueSizeSize, count);
    if (count && m_copyQueueSize) {
        CMediaRow row;
        CHBVariant64 value;
        m_copyQueueSize->row(0, row);
        value = row.get(0);
        size = value.toInt64();
        trace.info(sCopyQueueSize, size);
    }
    m_listener->copyQueueSizeChanged(size);
}

void CGMmeRipDmsAccess::valuesChanged(CMediaResultSet *view)
{
    CHBTrace trace(&traceValues);
    if (view) {
        if (view == m_encodeFormats) {
            trace.info(sEncodeFormatsView, view);
            encodeFormatsChanged(view);
        } else if (view == m_folders) {
            trace.info(sFoldersView, view);
            foldersChanged(view);
        } else if (view == m_mediaStores) {
            trace.info(sMediaStoresView, view);
            mediaStoresChanged(view);
        } else if (view == m_moveDelete) {
            trace.info(sMoveDeleteView, view);
            moveDeleteChanged(view);
        } else if (view == m_folderDelete) {
            trace.info(sFolderDeleteView, view);
            folderDeleteChanged(view);
        } else if (view == m_copyQueueSize) {
            trace.info(sCopyQueueSizeView, view);
            copyQueueSizeChanged(view);
        } else {
            trace.warning(sUnhandledView, view);
        }
    }
}
