#ifndef CGMMERIPDMSACCESS_H
#define CGMMERIPDMSACCESS_H

#pragma interface

#include "CMediaQuery.h"

class CGMmeRipDmsListener {
public:
    void encodeFormatsChanged() __asm__("FUN_083db714");
    void foldersChanged() __asm__("FUN_083db5b0");
    void mediaStoresChanged() __asm__("FUN_083db4ec");
    void moveDeleteChanged(int count) __asm__("FUN_083dbd78");
    void folderDeleteChanged(int count) __asm__("FUN_083dba64");
    void copyQueueSizeChanged(unsigned long long size) __asm__("FUN_083db7ec");
};

class CDmsViewListener {
public:
    CDmsViewListener();
    virtual ~CDmsViewListener();
    virtual void vf2();
    virtual void vf3();
    virtual void valuesChanged(CMediaResultSet *view);
};

class CDmsStringList {
public:
    CDmsStringList(int increment);
    ~CDmsStringList();

private:
    int m_0[4];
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
    CGMmeRipDmsAccess(CGMmeRipDmsListener *listener);
    virtual ~CGMmeRipDmsAccess();
    virtual void valuesChanged(CMediaResultSet *view) __asm__("FUN_083ee890");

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
    CGMmeRipDmsListener *m_listener;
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
