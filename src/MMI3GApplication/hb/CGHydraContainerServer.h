#ifndef CGHYDRACONTAINERSERVER_H
#define CGHYDRACONTAINERSERVER_H

#pragma interface
#include "CHBString.h"

struct CGTraceInfo {
    const char *m_file;
    int m_line;
    const char *m_function;
};

class CGTraceScope {
public:
    CGTraceScope(const CGTraceInfo *info) : m_info(info), m_check(~reinterpret_cast<unsigned>(this)) {}
    ~CGTraceScope() { m_check = 0; }

private:
    const CGTraceInfo *m_info;
    unsigned m_check;
};

class CGTraceMark {
public:
    ~CGTraceMark() {}
};

class CGTraceEntry {
public:
    CGTraceEntry(const CGTraceInfo *const &info) : m_info(info) {}
    ~CGTraceEntry() {}
    void log(const char *format, ...) __asm__("FUN_080b5b28");

private:
    const CGTraceInfo *const m_info;
};

class CGTraceCheck {
public:
    CGTraceCheck(const CGTraceInfo *const &info, int level, int line, const char *condition) : m_info(info), m_level(level), m_line(line), m_condition(condition) {}
    void log(const char *format, ...) __asm__("FUN_080b5b98");

private:
    const CGTraceInfo *const m_info;
    int m_level;
    int m_line;
    const char *m_condition;
};

class CGTraceLog {
public:
    virtual ~CGTraceLog();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual int isEnabled(int level);
};

extern CGTraceLog *cgTraceLog __asm__("d_09a318d4");

inline int cgIsTraceEnabled(int level)
{
    return cgTraceLog && cgTraceLog->isEnabled(level);
}

enum {
    CGTRACE_WARNING = 2,
    CGTRACE_START = 16,
    CGTRACE_CALL = 32,
    CGTRACE_CHANGE = 64
};

#define CGTRACE(level, info, arguments) \
    do { \
        if (cgIsTraceEnabled(level)) { \
            CGTraceEntry(info).log arguments; \
        } \
    } while (0)

#define CGCHECK(level, info, line, condition, arguments) \
    do { \
        if (cgIsTraceEnabled(level)) { \
            CGTraceCheck check(info, level, line, condition); \
            check.log arguments; \
        } \
    } while (0)

enum {
    HYDRA_ERROR_NO_MEMORY = 0x80000000,
    HYDRA_ERROR_SINGLE_CONTAINER = 0x80000001,
    HYDRA_ERROR_MULTIPLE_CONTAINERS = 0x80000002,
    HYDRA_ERROR_CONTAINERS_IN_AREA = 0x80000003,
    HYDRA_ERROR_STATUS = 0x80000006,
    HYDRA_ERROR_POSITION = 0x80000007
};

class CInterfaceVersion {
public:
    CInterfaceVersion(int major, int minor);
    CInterfaceVersion(const CInterfaceVersion &other);
    ~CInterfaceVersion();

private:
    short m_major;
    short m_minor;
};

struct CHydraPosition {
    int m_x;
    int m_y;
};

class CHydraIdList {
public:
    CHydraIdList();
    CHydraIdList(const CHydraIdList &other);
    ~CHydraIdList();
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    void *m_data;
    int m_default[2];
};

class CHydraNameList {
public:
    CHydraNameList();
    ~CHydraNameList();

private:
    int m_data[4];
};

class CHydraStatus {
public:
    CHydraStatus();
    ~CHydraStatus();

private:
    int m_data[5];
};

struct CHydraContainer {
    CHydraContainer() : m_accessors(0), m_size(0), m_capacity(0), m_data(0), m_layer(-18) {}

    short m_state;
    unsigned m_id;
    CHydraPosition m_position;
    int m_values[2];
    unsigned m_parentId;
    CHydraPosition m_parentPosition;
    int m_values2[2];
    int m_accessors;
    int m_size;
    int m_capacity;
    int m_data;
    char m_layer;
    int m_value;
    int m_type;
    int m_level;
    CHydraPosition m_requested;
};

class CHydraServerStub {
public:
    virtual ~CHydraServerStub();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18(const void *range);
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void responseCreate(const int &client, const CHBString &memory, const int &size);
    virtual void responseGetContainersInArea(const int &count, const CHydraIdList &containers) __asm__("FUN_08c888ec");
    virtual void responseGetSingleContainer(const int &count, const CHydraIdList &containers) __asm__("FUN_08c88844");
    virtual void responseGetMultipleContainers(const int &count, const CHydraIdList &containers) __asm__("FUN_08c8879c");
    virtual void responseGetQueue(const int &size, const int &used);
    virtual void responseGetNames(const int &client, const CHydraNameList &names) __asm__("FUN_08c88658");
    virtual void responseGetStatus(const int &client, const CHydraStatus &status);
    virtual void vf78();
    virtual void responseGetContainer(const int &client, const CHydraContainer &container);
    virtual void responseIsAvailable(const int &client, const int &available);

    int createToken() __asm__("FUN_0806fb00");
    void selectToken(int token) __asm__("FUN_0806f7f0");
    void sendError(unsigned error) __asm__("FUN_08c88194");

private:
    int m_data[152];
};

class CHydraController {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void release();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual int isAvailable(const int &type);
    virtual void getContainersInArea(int token, int client, unsigned id, const int *area);
    virtual void getSingleContainer(int token, int client, unsigned id, CHydraPosition position);
    virtual void getMultipleContainers(int token, int client, unsigned id, CHydraIdList containers);
    virtual void vf34();
    virtual int setMode(int mode);
    virtual int setPositionUpdateFrequency(int interval);
    virtual void vf40();
    virtual void addNames(const int &type, CHydraNameList *names);
    virtual void getStatus(unsigned id, CHydraStatus *status);
    virtual void vf4c();
    virtual int getContainer(int client, unsigned id, CHydraContainer *container);
};

class CHBTimerListener {
public:
    virtual ~CHBTimerListener();
};

class CHydraTimer {
public:
    ~CHydraTimer();
    void start(int interval, int once) __asm__("FUN_08094afc");

private:
    int m_data[4];
};

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();

private:
    int m_data[4];
};

struct CHydraMemory {
    void *address() const { return m_address; }

    void *m_address;
    char *m_name;
    int m_size;
    int m_handle;
};

class CHydraPool {
public:
    static void release(int address) __asm__("FUN_080b6ffc");
    unsigned size() const { return m_size; }
    int base() const { return m_base; }

private:
    int m_0[3];
    unsigned m_size;
    CHydraMemory *m_memory;
    int m_base;
};

struct CHydraServerEvent {
    int m_0[2];
    int m_size;
    int m_12;
    int m_used;
};

class CGHydraServer : public CHBObject, public CHydraServerStub, public CHBTimerListener {
public:
    virtual CInterfaceVersion interfaceVersion() __asm__("FUN_080af0fc");
    virtual void requestCreate(const int &client) __asm__("FUN_080af128");
    virtual void requestGetContainersInArea(const int &client, const unsigned &id, const int &area) __asm__("FUN_080af204");
    virtual void requestGetSingleContainer(const int &client, const unsigned &id, const CHydraPosition &position) __asm__("FUN_080af310");
    virtual void requestGetMultipleContainers(const int &client, const unsigned &id, const CHydraIdList &containers) __asm__("FUN_080affc8");
    virtual void requestSetMode(const int &mode) __asm__("FUN_080af4ec");
    virtual void requestSetPositionUpdateFrequency(const int &interval) __asm__("FUN_080af538");
    virtual void requestSetLanguageId(const unsigned short &language) __asm__("FUN_080af5bc");
    virtual void requestGetNames(const int &client, const int &type) __asm__("FUN_080afa40");
    virtual void requestGetStatus(const int &client, const unsigned &id) __asm__("FUN_080af9a4");
    virtual void requestGetContainer(const int &client, const int &type, const CHydraPosition &position, const unsigned *id) __asm__("FUN_080af6bc");
    virtual void requestIsAvailable(const int &client, const int &type) __asm__("FUN_080af760");

    void responseContainersInArea(int token, int count, const CHydraIdList &containers) __asm__("FUN_080af298");
    void errorGetContainersInArea(int token) __asm__("FUN_080af2cc");
    void responseSingleContainer(int token, int count, const CHydraIdList &containers) __asm__("FUN_080af3a4");
    void errorGetSingleContainer(int token) __asm__("FUN_080af3d8");
    void responseMultipleContainers(int token, int count, const CHydraIdList &containers) __asm__("FUN_080af410");
    void errorGetMultipleContainers(int token) __asm__("FUN_080af444");
    int isReady() __asm__("FUN_080af4b2");
    void queueChanged(const CHydraServerEvent *event) __asm__("FUN_080af4ba");
    void registerController(CHydraController *controller, unsigned id) __asm__("FUN_080af7c0");
    void deregisterController(CHydraController *controller) __asm__("FUN_080af888");
    void startResourceCheckTimer() __asm__("FUN_080af90c");
    int containerHeap() const { return m_656[1]; }
    const CHydraPool &pool() const { return *reinterpret_cast<const CHydraPool *>(m_636); }

private:
    int m_636[4];
    CHydraMemory *m_memory;
    int m_656[3];
    CHydraController *m_controllers[14];
    int m_containerRequests[14];
    int m_singleRequests[14];
    int m_836[8];
    CHydraTimer m_resourceTimer;
    int m_mode;
    unsigned short m_language;
};

#endif
