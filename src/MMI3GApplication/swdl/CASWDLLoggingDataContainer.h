#ifndef CASWDLLOGGINGDATACONTAINER_H
#define CASWDLLOGGINGDATACONTAINER_H

#pragma interface

#include "CSWString.h"

class CSWFileReader;
class CSWFileWriter;

class CSWObject {
public:
    virtual ~CSWObject();
};

class CSWUnusualEvent {
public:
    CSWUnusualEvent();
    CSWUnusualEvent(const CSWUnusualEvent &other);
    bool read(CSWFileReader &reader) __asm__("FUN_086a915c");
    bool write(CSWFileWriter &writer) __asm__("FUN_086a91d6");
    const CSWString &name() const { return m_0; }
    void setVersion(const CSWString &version) { m_version = version; }
    void setState(signed char state) { m_state = state; }

    CSWString m_0;
    CSWString m_device;
    CSWString m_version;
    signed char m_state;
    int m_code;
};

class CSWEventMessage {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void send();

    char m_4[16];
    CSWUnusualEvent m_event;
};

class CSWUnusualEventPtr {
public:
    CSWUnusualEventPtr(CSWUnusualEvent *event);
    ~CSWUnusualEventPtr();
    bool isValid() const __asm__("FUN_0865142e");
    CSWUnusualEvent *operator->() const __asm__("FUN_08651548");

private:
    CSWUnusualEvent *m_event;
};

class CSWUnusualEventList {
public:
    CSWUnusualEventList(int size, int grow);
    ~CSWUnusualEventList();
    int count() const __asm__("FUN_08651880");
    CSWUnusualEventPtr &at(int index) __asm__("FUN_086888c4");
    const CSWUnusualEventPtr &at(int index) const __asm__("FUN_08652548");
    void shrink() __asm__("FUN_08688878");
    void removeAll() __asm__("FUN_08688c7c");
    void append(const CSWUnusualEventPtr &event) __asm__("FUN_0868916c");

private:
    void *m_vtable;
    char m_4[16];
};

class CASWDLLogUnusualEventWriter {
public:
    CASWDLLogUnusualEventWriter();
    virtual ~CASWDLLogUnusualEventWriter();
    void write() __asm__("FUN_0868ca90");
};

class CASWDLLogPostMissingWriter {
public:
    CASWDLLogPostMissingWriter();
    virtual ~CASWDLLogPostMissingWriter();
    void write() __asm__("FUN_08698c60");
};

class CSWLoggingBase {
public:
    CSWLoggingBase();
    virtual ~CSWLoggingBase();

private:
    char m_4[12];
};

class CASWDLLoggingDataContainer : public CSWLoggingBase {
public:
    CASWDLLoggingDataContainer(void *section);
    virtual ~CASWDLLoggingDataContainer();
    virtual void addEvent(const CSWEventMessage &message) __asm__("FUN_08689300");
    virtual void v3();
    virtual void onDataRead(int handle, int bytes, int request);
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
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual int moduleType(const CSWString &name);
    virtual void v24();
    virtual void requestNextBlock(int size);
    virtual void v26();
    virtual void v27();
    virtual void v28();

    void closeFiles() __asm__("FUN_08686580");
    CSWString missingFile(const CSWString &directory) __asm__("FUN_08686658");
    bool hasMissingFile(const CSWString &directory) __asm__("FUN_08686794");
    CSWString postFile(const CSWString &directory) __asm__("FUN_0868685c");
    bool hasPostFile(const CSWString &directory) __asm__("FUN_08686998");
    signed char maxDirectories() __asm__("FUN_08686da8");
    bool isDirectoryAllowed(const CSWString &number) __asm__("FUN_08686e8c");
    bool isLoggingEnabled() __asm__("FUN_08686efc");
    void updateTrainName() __asm__("FUN_0868788c");
    void removeEventFile() __asm__("FUN_08687904");
    CSWString findDirectory(int store) __asm__("FUN_086893d4");
    bool isPostConditionMissing() __asm__("FUN_08689728");
    void cleanDirectories() __asm__("FUN_086897c4");
    void startPostCondition(int clean) __asm__("FUN_08689bac");
    void fillModule(CSWUnusualEvent &event, const CSWString &name) __asm__("FUN_086879ac");
    CSWString logDirectory(const CSWString &user) __asm__("FUN_08687ac8");
    void createLogDirectory() __asm__("FUN_08687b50");
    void removeLogDirectory(int number) __asm__("FUN_08687bf0");
    void readDirectoryInfo(const CSWString &directory, CSWString &date, int *state, CSWString &name, int service)
        __asm__("FUN_08687cc8");
    void setDirectory(const CSWString &number, bool user) __asm__("FUN_08687f6c");
    void setBlock(int device, int number, int written) __asm__("FUN_086880a0");
    bool isEventStored(const CSWUnusualEvent &event) __asm__("FUN_086889b4");
    bool isEventKnown(const CSWUnusualEvent &event) __asm__("FUN_086888dc");
    void writeEvents() __asm__("FUN_08688a18");
    void clearEvents() __asm__("FUN_08688c94");
    void writeUnusualEvents() __asm__("FUN_08688cec");
    void reportEvent(const CSWString &name, int code, const CSWString &device, signed char state) __asm__("FUN_08688ea0");
    void reportModule(const CSWString &name, int code, const CSWString &device, signed char state) __asm__("FUN_08688f70");
    void readEvents() __asm__("FUN_08689184");
    const CSWUnusualEventList &events() __asm__("FUN_08688164");
    CSWString unusualFile() __asm__("FUN_08686c90");
    CSWString blockUnusualFile() __asm__("FUN_0868767c");
    CSWString preFile() __asm__("FUN_08686b78");
    CSWString blockMissingFile() __asm__("FUN_08687534");
    CSWString blockPostFile() __asm__("FUN_086873ec");
    CSWString blockInfoFile() __asm__("FUN_0868715c");
    CSWString infoFile() __asm__("FUN_08686a60");
    CSWString release() __asm__("FUN_086877c4");
    CSWString user() __asm__("FUN_0868780c");
    const CSWString &blockTrainName() __asm__("FUN_08687854");
    CSWString blockPreFile() __asm__("FUN_086872a4");

private:
    CSWString m_directory;
    int m_number;
    int m_32;
    int m_36;
    CSWString m_blockDirectory;
    CSWString m_52;
    CSWString m_release;
    CSWString m_trainName;
    CSWString m_88;
    CSWUnusualEventList m_events;
    CSWString m_120;
    void *m_section;
    CASWDLLogUnusualEventWriter *m_unusualWriter;
    CASWDLLogPostMissingWriter *m_missingWriter;
    CSWObject *m_144;
    CSWObject *m_148;
    CSWObject *m_152;
    int m_device;
    int m_block;
    int m_written;
};

#endif
