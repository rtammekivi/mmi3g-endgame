#ifndef CPIPODLISTHANDLING_H
#define CPIPODLISTHANDLING_H

#pragma interface

#include "CHBTrace.h"
#include "CIPodExplorer.h"
#include "CPIPodFolderIDMapper.h"
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

void getFolderPathName(const CPFolderPath &path, CHBString &name) __asm__("FUN_087882e4");

struct SIPodListEntry {
    SIPodListEntry();
    ~SIPodListEntry();

    CHBString m_fileName;
    CPFolderPathEntry m_entry;
};

class CIPodListEntries {
public:
    void clear() __asm__("FUN_0878914c");
    void append(const SIPodListEntry &entry) __asm__("FUN_087892f0");

private:
    int m_0[10];
};

class CIPodFolderSequence {
public:
    int sequenceNumber(const long long &id) __asm__("FUN_08788ef8");
};

struct SIPodListData {
    CPIPodFolderIDMapper &mapper() { return m_mapper; }
    unsigned long long mediumID() const { return m_mediumID; }

    CPMediaPlayerResponses *m_responses;
    int m_notReady;
    int m_8[2];
    unsigned long long m_mediumID;
    char m_18[0x70 - 0x18];
    int m_session;
    union {
        CIPodFolderSequence m_sequence;
        CPIPodFolderIDMapper m_mapper;
    };
    char m_7c[0x94 - 0x7c];
    int m_isEnabled;
};

class CPIPodFolderList {
public:
    void initialize(CPFolderPath &path, int entryCount, const long long &entryID, const CHBString &name)
        __asm__("FUN_0878a014");
    void onFolderEntered() __asm__("FUN_08789dac");
    void onEntries() __asm__("FUN_0878930c");
    void requestChangeFolder(CPFolderPath &path) __asm__("FUN_08788ae4");
    void requestList(const long long &entryID, int unused, const unsigned &index, const int &count)
        __asm__("FUN_087883a4");
    bool getFileNames(const long long &entryID, CHBString &fileName, CHBString &title) __asm__("FUN_087888f8");
    CPFolderPath &browsePath() { return m_browsePath; }
    CPFolderPath &playbackPath() { return m_playbackPath; }

private:
    enum { FOLDER_STATE_NONE, FOLDER_STATE_CHANGING, FOLDER_STATE_ESTABLISHED };
    enum { LIST_STATE_READY, LIST_STATE_REQUESTED, LIST_STATE_WAITING, LIST_STATE_QUEUED };

    int isPlaybackFolder() __asm__("FUN_0878834c");
    void publishEntryCount(int count) __asm__("FUN_08787ea4");
    void setBrowsePath(CPFolderPath &path, int entryCount) __asm__("FUN_08789c9c");
    void setPlaybackPath(CPFolderPath &path) __asm__("FUN_08789f10");
    const void *playerListener() { return this ? m_0 + 16 : 0; }

    char m_0[32];
    CPMediaPlayerResponses *m_responses;
    CPMMEPlayer *m_player;
    SIPodListData *m_data;
    CIPodExplorer *m_explorer;
    int m_folderState;
    int m_listState;
    CPFolderPath m_requestedPath;
    CPFolderPath m_browsePath;
    int m_browseCount;
    unsigned m_firstEntry;
    int m_entryCount;
    CIPodListEntries m_entries;
    int m_188;
    int m_isPlaybackList;
    int m_isUninitialized;
    CPFolderPath m_playbackPath;
    int m_playbackCount;
    int m_publishedCount;
};

#endif
