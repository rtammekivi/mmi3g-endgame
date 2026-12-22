#ifndef CPMMEMEDIARECORDERDMS_H
#define CPMMEMEDIARECORDERDMS_H

#include "CMediaQuery.h"

struct SRecorderFolder {
    unsigned long long id;
    int kind;
    int isSelected;
};

class CRecorderFolderList {
public:
    SRecorderFolder &operator[](int i) __asm__("FUN_087a6390");
    const SRecorderFolder &operator[](int i) const __asm__("FUN_087a6390");
    void resize(int n, const SRecorderFolder &fill) __asm__("FUN_087a6e2c");
    void append(const SRecorderFolder &folder) __asm__("FUN_087a6fcc");
    int size() const { return m_count; }

private:
    int m_count;
};

class CRecorderPresCtrlBase {
private:
    char m_0[0xd0];
};

class CRecorderCopyState {
public:
    int isCopying() const { return m_copying; }

private:
    int m_copying;
    char m_4[0xe0 - 0xd4];
};

class CRecorderPresCtrl : public CRecorderPresCtrlBase, public CRecorderCopyState {
public:
    void updateFolderEmpty(const int &empty) __asm__("FUN_0877510c");
    long long mediumID() const __asm__("FUN_08775bf8");
    void requestCapacity(const long long &size, const long long &tracks) __asm__("FUN_08774e4c");
    const CPlaylistEntryList &folderPath() const { return m_folderPath; }

private:
    CPlaylistEntryList m_folderPath;
};

class CPMMEMediaRecorderDMS {
public:
    void getFolderBits(const unsigned &bits, const int &kind, unsigned &value) __asm__("FUN_087a6494");
    void getSelectionFlag(const int &bits, int &flag) __asm__("FUN_087a6774");
    void requestFolderCount(const unsigned long long &folderID) __asm__("FUN_087a6b44");
    void updateFolderFlag(const long long &folderID, const int &kind, const int &selected) __asm__("FUN_087a7e44");
    void setFolders(const CPlaylistEntryList &folders) __asm__("FUN_087a6fe8");
    void requestSelectedFolderCount(const unsigned long long &folderID) __asm__("FUN_087a7108");
    void requestPartialFolderCount(const unsigned long long &folderID) __asm__("FUN_087a727c");
    void requestSelectedTrackCount(const unsigned long long &folderID) __asm__("FUN_087a73f0");
    void requestParentFolder(const unsigned long long &entryID, int isFolder) __asm__("FUN_087a59fc");
    void selectFolderTree(const unsigned long long &folderID, const unsigned &mediaType, int isSelected, const int &kind)
        __asm__("FUN_087a772c");
    void requestRootFolder(int isImporting, const int &source, const int &state, long long entryID,
                           const int &entryType, const unsigned &mediaType, int isRecursive) __asm__("FUN_087a7cd8");
    void estimateRequiredSpace(long long entryID, const int &entryType, const unsigned &mediaType, int isRecursive,
                               const unsigned &fileType) __asm__("FUN_087a792c");
    int executeDeleteQueueEntry(const unsigned long long &entryID, const int &entryType, int isFolder,
                                const unsigned &mediaType, int isAdded)
        __asm__("FUN_087a8494");
    void requestMediumEntries() __asm__("FUN_087a9264");
    void setEnabled(int enabled) __asm__("FUN_087a9368");
    void selectEntry(int isContentFilter, const CPlaylistEntryList &levels, const int &source,
                     const unsigned long long &entryID, const int &entryType, int isRecursive,
                     const unsigned &mediaType, int isSelected) __asm__("FUN_087a8ee8");
    void onRequiredSpace() __asm__("FUN_087a5de8");
    void updateSelectionState(const CPlaylistEntryList &levels) __asm__("FUN_087a6870");

private:
    void executeCopyQueueEntry(const unsigned long long &entryID, const int &entryType, int isRecursive,
                         const unsigned &mediaType, int isSelected, const int &kind, int isContent)
        __asm__("FUN_087a869c");
    void getSelectionFlags(int &flags, const int &kind, const int &selected) __asm__("FUN_087a6520");
    int selectionKind(const int &kind) __asm__("FUN_087a5970");
    int fileTypeOf(const int &kind) __asm__("FUN_087a59aa");
    static int toFlag(int value)
    {
        if (value)
            return 1;
        return 0;
    }
    int hasTracks() const
    {
        if (m_trackCount)
            return 1;
        return 0;
    }
    void updateTrackCount(const int &hasTracks, const int &count) __asm__("FUN_087a6a40");

    int m_0;
    CRecorderPresCtrl *m_presCtrl;
    CMediaDMSFacade *m_dmsFacade;
    int m_12[2];
    CMediaResultSet *m_folderQuery;
    CMediaResultSet *m_countQuery;
    CMediaResultSet *m_trackQuery;
    CMediaResultSet *m_selectedFolderQuery;
    CMediaResultSet *m_partialFolderQuery;
    CMediaResultSet *m_spaceQuery;
    CMediaResultSet *m_parentQuery;
    int m_48;
    CMediaResultSet *m_rootFolderQuery;
    CMediaResultSet *m_rootQuery;
    CMediaResultSet *m_selectionQuery;
    CMediaResultSet *m_mediumQuery;
    unsigned long long m_folderID;
    char m_76[0x60 - 0x4c];
    int m_trackCount;
    int m_totalCount;
    int m_folderKind;
    CRecorderFolderList m_folders;
    int m_112[6];
    int m_selectAll;
};

#endif
