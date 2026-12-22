#ifndef CASWDLFILECOPYTHREAD_H
#define CASWDLFILECOPYTHREAD_H

#pragma interface

#include "CASWDLFileCopy.h"
#include "CASWDLFileCopyInfo.h"
#include "CASWDownloadCtrlDataContainer.h"
#include "CHBTrace.h"
#include "CSwdlDataTarget.h"
#include "CSwdlSortedStrings.h"

class CHBWorkerThread {
public:
    CHBWorkerThread();
    virtual ~CHBWorkerThread();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual int execute() = 0;

private:
    int m_4[10];
};

class CSwdlTextCrc {
public:
    CSwdlTextCrc(int table);
    ~CSwdlTextCrc();
    void update(const CSwdlString &text) __asm__("FUN_086c4da0");
    void update(unsigned value) __asm__("FUN_086c4d28");
    unsigned value() const { return m_value; }

private:
    void *m_vtable;
    int m_table;
    unsigned m_value;
};

class CASWDLFileCopyThread : public CHBWorkerThread {
public:
    CASWDLFileCopyThread(CASWDLFileCopy *copy, const CASWDLFileCopyInfoVector &infos, int *stopped, int *failed);
    virtual ~CASWDLFileCopyThread();
    virtual int execute() __asm__("FUN_08640464");

private:
    static CSwdlString parentDirectory(const CSwdlString &path) __asm__("FUN_0863ba08");
    CSwdlString withoutTrailingSlash(const CSwdlString &path) __asm__("FUN_0863ba78");
    int isInDirectory(const CSwdlString &directory) __asm__("FUN_0863bb24");
    int isLaterDirectory(const CSwdlString &directory) __asm__("FUN_0863bbb8");
    int isLaterFile(const CSwdlString &file) __asm__("FUN_0863bc18");
    static CSwdlString withoutDoubleSlashes(const CSwdlString &path) __asm__("FUN_0863bc5c");
    int writeLine(const CSwdlString &key, const CSwdlString &value, CSwdlTextCrc &crc, CADataTarget &file)
        __asm__("FUN_0863bd04");
    int isBlockAligned(const CSwdlString &source, const CSwdlString &target, int offset) __asm__("FUN_0863bdd4");
    int readCheckpoint() __asm__("FUN_0863bee4");
    int isInfoFile(const CSwdlString &name) __asm__("FUN_0863c7e8");
    int writeCompatibilityFile(CASWDLFileCopyInfo &info) __asm__("FUN_0863cb50");
    int removeModule(const CSwdlString &name, const CHBString &device) __asm__("FUN_0863d824");
    void reportError(int error, const CASWDLFileCopyInfo &info, const CSwdlString &detail) __asm__("FUN_0863dcd4");
    int removeObsolete(const CASWDLFileCopyInfo &info, int before) __asm__("FUN_0863de28");
    int finishModule() __asm__("FUN_0863e080");
    int fillTodoFilesForResume(const CSwdlString &directory, const CASWDLFileCopyInfo &info) __asm__("FUN_0863e870");
    int nextModule() __asm__("FUN_0863ec4c");
    int nextFile() __asm__("FUN_08640310");
    void fileCopied() __asm__("FUN_0863d780");

    CASWDLFileCopyInfoVector m_infos;
    CSwdlSortedStrings m_todoDirectories;
    CSwdlSortedStrings m_todoFiles;
    int m_index;
    CSwdlString m_source;
    CSwdlString m_sourceRoot;
    CSwdlString m_targetRoot;
    CHBList<CHBString> m_250;
    int m_260;
    int m_isSingleFile;
    int *m_stopped;
    int *m_failed;
    int m_resumed;
    CASWDLFileCopy *m_copy;
    int m_started;
    int m_copying;
    int m_checking;
    CAGetFFSDataTarget m_directory;
    int m_metaInfoCrc;
};

#endif
