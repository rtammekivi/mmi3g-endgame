#ifndef CGMMERIPDMSACCESS_H
#define CGMMERIPDMSACCESS_H

#pragma interface

#include "CDMSFacade.h"
#include "CMediaQuery.h"

class CGMmeRipImpl;

class CDmsViewListener {
public:
    CDmsViewListener();
    virtual ~CDmsViewListener();
    virtual void vf2();
    virtual void vf3();
    virtual void valuesChanged(CMediaResultSet *view);
};

struct CRipFolderFilter {
    CRipFolderFilter();

    unsigned long long m_folderId;
    unsigned long long m_mediaId;
    CHBString m_name;
    int m_mode;
};

class CGMmeRipDmsAccess : public CDmsViewListener {
public:
    CGMmeRipDmsAccess(CGMmeRipImpl *listener);
    virtual ~CGMmeRipDmsAccess();
    virtual void valuesChanged(CMediaResultSet *view) __asm__("FUN_083ee890");

    void initialize() __asm__("FUN_083eecd0");
    void deinitialize() __asm__("FUN_083ecfb8");
    void tableChanged(const CHBString &table) __asm__("FUN_08f95918");
    void selectFolders() __asm__("FUN_083eda84");
    void selectMediaStores() __asm__("FUN_083edb24");
    void selectMoveDelete(const CHBString &statement) __asm__("FUN_083edbc4");
    void releaseMoveDelete() __asm__("FUN_083edc48");
    void selectFolderDelete(const CHBString &statement) __asm__("FUN_083ee104");
    void releaseFolderDelete() __asm__("FUN_083ee188");
    void selectCopyQueueSize() __asm__("FUN_083ee6e0");
    bool isEncodeFormatValid(const unsigned long long &encodeFormatId) __asm__("FUN_083ed0c0");
    unsigned long long getMsIdForFolderId(const unsigned long long &folderId, CHBString &basePath)
        __asm__("FUN_083ed1e0");
    bool isValidMediaStore(const unsigned long long &mediaId) __asm__("FUN_083ed370");
    bool getPathAndNameFromView(unsigned index, unsigned long long &fileId, unsigned long long &mediaId,
                                CHBString &mountPath, CHBString &basePath, CHBString &fileName)
        __asm__("FUN_083edee0");
    bool getFolderForDelete(unsigned index, unsigned long long &mediaId, unsigned long long &folderId,
                            CHBString &mountPath, CHBString &basePath, CHBString &folderName,
                            unsigned long long &folderCount, unsigned long long &fileCount) __asm__("FUN_083ee474");

private:
    void encodeFormatsChanged(CMediaResultSet *view) __asm__("FUN_083ed490");
    void foldersChanged(CMediaResultSet *view) __asm__("FUN_083ed67c");
    void mediaStoresChanged(CMediaResultSet *view) __asm__("FUN_083ed884");
    void moveDeleteChanged(CMediaResultSet *view) __asm__("FUN_083edca4");
    void folderDeleteChanged(CMediaResultSet *view) __asm__("FUN_083ee1e4");
    void copyQueueSizeChanged(CMediaResultSet *view) __asm__("FUN_083ee784");

    CMediaDMSFacade *m_facade;
    CGMmeRipImpl *m_listener;
    CMediaResultSet *m_copyQueue;
    CMediaResultSet *m_encodeFormats;
    CMediaResultSet *m_folders;
    CMediaResultSet *m_mediaStores;
    CMediaResultSet *m_moveDelete;
    CMediaResultSet *m_folderDelete;
    CMediaResultSet *m_copyQueueSize;
    CDmsStringList m_tables;
    CRipFolderFilter m_filter;
    unsigned long long m_copyId;
    CHBString m_databasePath;
};

#endif
