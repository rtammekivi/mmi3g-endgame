/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN24CSPHMediaRecorderSAEventnwEj=0x0807e738 _ZN24CSPHMediaRecorderSAEventC1Eisiiii=0x08700b78 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7f300");
extern const char sourceFile[] __asm__("s_099afe88");
extern const char listResponse[] __asm__("s_099b0e50");
extern const char selectionResultResponse[] __asm__("s_099b0e80");
extern const char deviceListUpdate[] __asm__("s_099b0ebc");
extern const char mediaListUpdate[] __asm__("s_099b0ef0");
extern const char contentFilterUpdate[] __asm__("s_099b0f24");
extern const char activeMediaUpdate[] __asm__("s_099b0f5c");
extern const char browseFolderUpdate[] __asm__("s_099b0f94");
extern const char listSizeUpdate[] __asm__("s_099b0fcc");
extern const char importProgressUpdate[] __asm__("s_099b1000");
extern const char deletionProgressUpdate[] __asm__("s_099b1038");
extern const char formatProgressUpdate[] __asm__("s_099b1074");
extern const char databaseSpaceUpdate[] __asm__("s_099b10ac");
extern const char implicitCallNameUpdate[] __asm__("s_099b10e4");
extern const char implicitVMNameUpdate[] __asm__("s_099b1120");
extern const char recordingLengthUpdate[] __asm__("s_099b1158");
extern const char importStatusUpdate[] __asm__("s_099b1194");
extern const char deletionStatusUpdate[] __asm__("s_099b11cc");
extern const char formatStatusUpdate[] __asm__("s_099b1204");
extern const char browseModeUpdate[] __asm__("s_099b123c");
extern const char syncedFilesSinceActivationUpdate[] __asm__("s_099b1270");
extern const char unknownEvent[] __asm__("s_099b12b4");

struct ListResultItem;

struct DeviceListItem;

struct MediaListItem;

struct ActiveMedia {
    int m_0[3];
};

struct DatabaseSpace {
    int m_0[6];
};

struct RecordingLength {
    int m_0[4];
};

struct ImportStatus {
    int m_0[8];
};

struct DeletionStatus {
    int m_0[8];
};

struct FormatStatus {
    int m_0[4];
};

struct ListResultList {
    int count() const { return m_0; }
    const ListResultItem &at(int index) const __asm__("FUN_0877793c");

    int m_0;
    char m_4[36];
};

struct DeviceListList {
    int count() const { return m_0; }
    const DeviceListItem &at(int index) const __asm__("FUN_08777a60");

    int m_0;
    char m_4[32];
};

struct MediaListList {
    int count() const { return m_0; }
    const MediaListItem &at(int index) const __asm__("FUN_08777728");

    int m_0;
    char m_4[40];
};

struct BrowseFolderList {
    int count() const { return m_0; }
    const ListResultItem &at(int index) const __asm__("FUN_0877793c");

    int m_0;
    char m_4[36];
};

struct CSPHMediaRecorderSAEvent {
    CSPHMediaRecorderSAEvent(int service, short id, int a, int b, int counter, int session);
    void *operator new(unsigned size) throw();
    virtual void destroyInPlace();
    virtual void destroy();
    void setType(int kind, short type)
    {
        m_kind = kind;
        m_type = type;
    }
    void putInt32(int value) __asm__("FUN_08700a80");
    template <class T> void writeInt32(const T &value) { putInt32(value); }
    void putInt64(long long value) __asm__("FUN_09052abc");
    template <class T> void writeInt64(const T &value) { putInt64(value); }
    void putBool(int value) __asm__("FUN_09052b14");
    template <class T> void writeBool(const T &value) { putBool(value); }
    void putString(const CHBString &value) __asm__("FUN_08700aa8");
    void put(const ListResultItem &value) __asm__("FUN_090d3410");
    void put(const DeviceListItem &value) __asm__("FUN_090d3154");
    void put(const MediaListItem &value) __asm__("FUN_090d31f4");
    void put(const ActiveMedia &value) __asm__("FUN_090d3508");
    void put(const DatabaseSpace &value) __asm__("FUN_090d3574");
    void put(const RecordingLength &value) __asm__("FUN_090d3604");
    void put(const ImportStatus &value) __asm__("FUN_090d3670");
    void put(const DeletionStatus &value) __asm__("FUN_090d36d8");
    void put(const FormatStatus &value) __asm__("FUN_090d3740");

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHMediaRecorderSAAttributes {
    char m_0[100];
    DeviceListList m_deviceList;
    MediaListList m_mediaList;
    int m_contentFilter;
    ActiveMedia m_activeMedia;
    BrowseFolderList m_browseFolder;
    unsigned m_listSize;
    unsigned m_importProgress;
    unsigned m_deletionProgress;
    unsigned m_formatProgress;
    DatabaseSpace m_databaseSpace;
    CHBString m_implicitCallName;
    CHBString m_implicitVMName;
    RecordingLength m_recordingLength;
    ImportStatus m_importStatus;
    DeletionStatus m_deletionStatus;
    FormatStatus m_formatStatus;
    int m_browseMode;
    unsigned m_syncedFilesSinceActivation;
    int m_activeMediaValid;
    int m_mediaListValid;
    int m_listSizeValid;
    int m_deviceListValid;
    int m_browseFolderValid;
    int m_contentFilterValid;
    int m_importProgressValid;
    int m_deletionProgressValid;
    int m_formatProgressValid;
    int m_databaseSpaceValid;
    int m_implicitCallNameValid;
    int m_implicitVMNameValid;
    int m_recordingLengthValid;
    int m_importStatusValid;
    int m_deletionStatusValid;
    int m_formatStatusValid;
    int m_browseModeValid;
    int m_syncedFilesSinceActivationValid;
    char m_460[20];
    ListResultList m_listResult;
    int m_listValue2;
    int m_selectionResultResult;
    long long m_selectionResultValue2;
    int m_selectionResultValue3;
};

class CSPHMediaRecorderSA {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual int session(unsigned id);
    void onEvent(unsigned id) __asm__("FUN_090d4284");

private:
    const CSPHMediaRecorderSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHMediaRecorderSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHMediaRecorderSAAttributes *m_attributes;
};

static inline CSPHMediaRecorderSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHMediaRecorderSAEvent *event = new CSPHMediaRecorderSAEvent(28, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(1665, sourceFile);
    return event;
}

void CSPHMediaRecorderSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(1656, sourceFile);
    CSPHMediaRecorderSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0x80000000) {
        trace.info(listResponse, name(), 2000);
        event->setType(4, 2000);
        {
            const ListResultList &list = attributes()->m_listResult;
            int count = list.count();
            event->writeInt32(count);
            if (lockStatus(&saLock) != -1)
                goto fail;
            for (int i = 0; i < count; ++i) {
                event->put(list.at(i));
                if (lockStatus(&saLock) != -1)
                    goto fail;
            }
        }
        event->writeInt32(attributes()->m_listValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000001) {
        trace.info(selectionResultResponse, name(), 2001);
        event->setType(4, 2001);
        event->writeInt32(attributes()->m_selectionResultResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_selectionResultValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeBool(attributes()->m_selectionResultValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0xc0000003) {
        event->setType(2, 3);
        int valid = attributes()->m_deviceListValid;
        const DeviceListList &list = attributes()->m_deviceList;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            event->put(list.at(i));
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(deviceListUpdate, name(), 3, flag(valid));
    } else if (id == 0xc0000001) {
        event->setType(2, 4);
        int valid = attributes()->m_mediaListValid;
        const MediaListList &list = attributes()->m_mediaList;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            event->put(list.at(i));
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(mediaListUpdate, name(), 4, flag(valid));
    } else if (id == 0xc0000005) {
        event->setType(2, 5);
        int valid = attributes()->m_contentFilterValid;
        event->writeBool(attributes()->m_contentFilter);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(contentFilterUpdate, name(), 5, flag(valid));
    } else if (id == 0xc0000000) {
        event->setType(2, 6);
        int valid = attributes()->m_activeMediaValid;
        event->put(attributes()->m_activeMedia);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(activeMediaUpdate, name(), 6, flag(valid));
    } else if (id == 0xc0000004) {
        event->setType(2, 7);
        int valid = attributes()->m_browseFolderValid;
        const BrowseFolderList &list = attributes()->m_browseFolder;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            event->put(list.at(i));
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(browseFolderUpdate, name(), 7, flag(valid));
    } else if (id == 0xc0000002) {
        event->setType(2, 8);
        int valid = attributes()->m_listSizeValid;
        event->writeInt64(attributes()->m_listSize);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(listSizeUpdate, name(), 8, flag(valid));
    } else if (id == 0xc0000006) {
        event->setType(2, 9);
        int valid = attributes()->m_importProgressValid;
        event->writeInt64(attributes()->m_importProgress);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(importProgressUpdate, name(), 9, flag(valid));
    } else if (id == 0xc0000007) {
        event->setType(2, 10);
        int valid = attributes()->m_deletionProgressValid;
        event->writeInt64(attributes()->m_deletionProgress);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(deletionProgressUpdate, name(), 10, flag(valid));
    } else if (id == 0xc0000008) {
        event->setType(2, 11);
        int valid = attributes()->m_formatProgressValid;
        event->writeInt64(attributes()->m_formatProgress);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(formatProgressUpdate, name(), 11, flag(valid));
    } else if (id == 0xc0000009) {
        event->setType(2, 12);
        int valid = attributes()->m_databaseSpaceValid;
        event->put(attributes()->m_databaseSpace);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(databaseSpaceUpdate, name(), 12, flag(valid));
    } else if (id == 0xc000000a) {
        event->setType(2, 13);
        int valid = attributes()->m_implicitCallNameValid;
        event->putString(attributes()->m_implicitCallName);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(implicitCallNameUpdate, name(), 13, flag(valid));
    } else if (id == 0xc000000b) {
        event->setType(2, 14);
        int valid = attributes()->m_implicitVMNameValid;
        event->putString(attributes()->m_implicitVMName);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(implicitVMNameUpdate, name(), 14, flag(valid));
    } else if (id == 0xc000000c) {
        event->setType(2, 15);
        int valid = attributes()->m_recordingLengthValid;
        event->put(attributes()->m_recordingLength);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(recordingLengthUpdate, name(), 15, flag(valid));
    } else if (id == 0xc000000d) {
        event->setType(2, 16);
        int valid = attributes()->m_importStatusValid;
        event->put(attributes()->m_importStatus);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(importStatusUpdate, name(), 16, flag(valid));
    } else if (id == 0xc000000e) {
        event->setType(2, 17);
        int valid = attributes()->m_deletionStatusValid;
        event->put(attributes()->m_deletionStatus);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(deletionStatusUpdate, name(), 17, flag(valid));
    } else if (id == 0xc000000f) {
        event->setType(2, 18);
        int valid = attributes()->m_formatStatusValid;
        event->put(attributes()->m_formatStatus);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(formatStatusUpdate, name(), 18, flag(valid));
    } else if (id == 0xc0000010) {
        event->setType(2, 2);
        int valid = attributes()->m_browseModeValid;
        event->writeInt32(attributes()->m_browseMode);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(browseModeUpdate, name(), 2, flag(valid));
    } else if (id == 0xc0000011) {
        event->setType(2, 1);
        int valid = attributes()->m_syncedFilesSinceActivationValid;
        event->writeInt64(attributes()->m_syncedFilesSinceActivation);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(syncedFilesSinceActivationUpdate, name(), 1, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(2051, sourceFile);
    if (!send(event))
        hbAssertFailed(2053, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(2060, sourceFile);
done:
    if (event)
        event->destroy();
}
