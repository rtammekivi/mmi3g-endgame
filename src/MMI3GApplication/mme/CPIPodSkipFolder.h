#ifndef CPIPODSKIPFOLDER_H
#define CPIPODSKIPFOLDER_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

int getEntryOffset(const long long &entryID) __asm__("FUN_0878bd78");
void makeEntryID(long long &id, unsigned offset, unsigned sequence, const char *name) __asm__("FUN_0878bc9c");
void getLastPathName(const CHBString &path, CHBString &name) __asm__("FUN_0878f378");

struct SSkipFolderLevel {
    SSkipFolderLevel();
    ~SSkipFolderLevel();

    int m_nextChild;
    int m_currentChild;
    int m_childCount;
    int m_offset;
    CHBString m_name;
    CPFolderPathEntry m_entry;
    int m_isKnown;
};

class CSkipFolderLevels {
public:
    SSkipFolderLevel &operator[](int i) __asm__("FUN_087b5dac");
    SSkipFolderLevel &last() __asm__("FUN_087b5f88");
    void removeLast() __asm__("FUN_087b5aa0");
    void append(const SSkipFolderLevel &level) __asm__("FUN_087b66f8");
    void clear() __asm__("FUN_087b635c");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[15];
};

class CIPodExplorer {
public:
    int enterSubfolder(void *listener, const int &session, int index, int count) __asm__("FUN_08454380");
    const int &session() const { return m_session; }
    const int &entryCount() const { return m_entryCount; }
    const int &result() const { return m_result; }
    const int &contentType() const { return m_contentType; }
    const CHBString &path() const { return m_path; }
    const CHBString &name() const { return m_name; }

private:
    char m_0[0x80];
    int m_session;
    int m_entryCount;
    int m_result;
    int m_contentType;
    CHBString m_path;
    CHBString m_name;
};

class CIPodSequenceNumbers {
public:
    int sequenceNumber(const long long &id) __asm__("FUN_08788ef8");
};

class CSkipFolderObserver {
public:
    virtual void onNextPlayableFolder(const CPFolderPath &path, int count, int position) = 0;
};

class CPIPodSkipFolder {
public:
    void findNextPlayableFolder(const long long &msid, CSkipFolderObserver *observer, CPFolderPath &path,
                                int backward) __asm__("FUN_087b67e4");
    void onExploringStarted() __asm__("FUN_087b72ac");
    void onEnterFolder() __asm__("FUN_087b73ec");
    void onEnterSubfolder() __asm__("FUN_087b6fd0");

private:
    enum { STATUS_IDLE, STATUS_STARTING, STATUS_CLOSING, STATUS_EXPLORING };

    void foundNextPlayableFolder() __asm__("FUN_087b5fa0");
    void enterSubfolder(int index) __asm__("FUN_087b6a34");
    void enterNextChild() __asm__("FUN_087b6fa4");
    void enterParent() __asm__("FUN_087b5e58");
    void startExploring(const CHBString &name) __asm__("FUN_087b5a00");
    void reset() __asm__("FUN_087b6398");
    void getPathName(CHBString &name) __asm__("FUN_087b5de4");
    int isExploring() const { return m_status == STATUS_STARTING || m_status == STATUS_EXPLORING; }
    int isAborted() __asm__("FUN_087b59d8");
    int startQueuedRequest() __asm__("FUN_087b5ef8");
    static void fillLevels(CPFolderPath &path, CSkipFolderLevels &levels, int backward) __asm__("FUN_087b6714");

    char m_0[100];
    char m_listener[0x84 - 100];
    CIPodSequenceNumbers *m_sequenceNumbers;
    CIPodExplorer *m_explorer;
    CSkipFolderObserver *m_observer;
    int m_enabled;
    int m_isEntering;
    int m_isQueued;
    int m_session;
    int m_status;
    long long m_msid;
    CPFolderPath m_startPath;
    CSkipFolderLevels m_levels;
    int m_backward;
};

#endif
