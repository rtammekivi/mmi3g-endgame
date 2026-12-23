#ifndef CGTERRAINCONTROLLER_H
#define CGTERRAINCONTROLLER_H

#pragma interface

#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "../hb/CGHydraContainerServer.h"
#include "CGTrailController.h"

class CHydraAccessorList {
public:
    CHydraAccessorList();
    ~CHydraAccessorList();
    int count() const { return m_count; }
    CHydraAccessor &operator[](int index) __asm__("FUN_08c8d774");
    void insert(int index, int count, const CHydraAccessor *accessors) __asm__("FUN_08c8e500");
    void remove(int first, int last) __asm__("FUN_08c8e2ac");
    void append(const CHydraAccessor &accessor) { insert(m_count, 1, &accessor); }
    void clear()
    {
        if (m_count > 0)
            remove(0, m_count - 1);
    }

private:
    int m_count;
    int m_capacity;
    CHydraAccessor *m_data;
    CHydraAccessor m_default;
};

class CHydraContainerList {
public:
    CHydraContainerList();
    CHydraContainerList(const CHydraContainerList &other);
    ~CHydraContainerList();
    CHydraContainerList &operator=(const CHydraContainerList &other) __asm__("FUN_084607c8");
    int count() const { return m_count; }
    unsigned long long &operator[](int index) __asm__("FUN_08407628");
    const unsigned long long &operator[](int index) const __asm__("FUN_083fe92c");
    void insert(int index, int count, const unsigned long long *containers) __asm__("FUN_083fb7c4");
    void remove(int first, int last) __asm__("FUN_087dbde0");
    void append(const unsigned long long &container) { insert(m_count, 1, &container); }
    void clear()
    {
        if (m_count > 0)
            remove(0, m_count - 1);
    }

private:
    int m_count;
    int m_capacity;
    unsigned long long *m_data;
    unsigned long long m_default;
};

class CGHydraTask {
public:
    CGHydraTask();
    virtual ~CGHydraTask();
    virtual void task2();
};

class CGTaskQueue {
public:
    static int create(const CHBString &name, int priority, CGTaskQueue *&queue) __asm__("FUN_080b00c0");
    int add(CGHydraTask *task) __asm__("FUN_080aee8c");
};

class CSoarContainerReference {
public:
    CSoarContainerReference() : m_object(0) {}
    CSoarContainerReference(const CSoarContainerReference &other);
    ~CSoarContainerReference();
    CSoarContainerReference &operator=(const CSoarContainerReference &other) __asm__("FUN_08cc4914");
    CGContainerObject *object() const { return m_object; }

private:
    CGContainerObject *m_object;
};

struct CSoarResource {
    int m_0;
    CHBString m_name;
};

class CSoarContainerServer {
public:
    virtual void server0();

private:
    int m_4[6];
};

class CSoarListener {
public:
    virtual void released();
};

class CSoarLoader : public CSoarContainerServer, public CSoarListener {
public:
    void addResource(const CSoarResource &resource, unsigned char id) __asm__("FUN_092462a0");
    void start() __asm__("FUN_09246648");
};

class CSoarTerrain {
public:
    int start() __asm__("FUN_08cf092c");
    CSoarContainerReference container(unsigned long long id) __asm__("FUN_08cf093c");
};

class CSoarReference {
public:
    CSoarReference() : m_object(0) {}
    CSoarReference(void *object);
    ~CSoarReference();
    void clear() __asm__("FUN_08cc4954");
    CSoarTerrain *terrain() const { return static_cast<CSoarTerrain *>(m_object); }
    CSoarLoader *loader() const { return static_cast<CSoarLoader *>(m_object); }

private:
    void *m_object;
};

struct SSoarBounds {
    int m_left;
    int m_right;
    int m_top;
    int m_bottom;
};

struct SSoarFormat {
    SSoarFormat(unsigned char major, unsigned char minor) : m_major(major), m_minor(minor), m_4(0), m_8(0) {}

    unsigned char m_major;
    unsigned char m_minor;
    int m_4;
    int m_8;
};

class CSoarTerrainHeader {
public:
    CSoarTerrainHeader();
    int isValid(const SSoarFormat &format) const __asm__("FUN_08cf03b0");
    int width() const { return m_52[0]; }
    int height() const { return m_52[1]; }
    SSoarBounds bounds() const { return m_bounds; }
    double scale() const { return m_scale; }
    int depth() const { return m_depth; }
    int version() const { return m_version; }

private:
    int m_0[11];
    double m_scale;
    int m_52[2];
    int m_depth;
    int m_version;
    SSoarBounds m_bounds;
};

struct STerrainResource {
    int m_id;
    CHBString m_name;
};

class CGTerrainController;

class CGTerrainGetContainerTask : public CGHydraTask {
public:
    CGTerrainGetContainerTask(CGTerrainController *controller);
    virtual ~CGTerrainGetContainerTask();
    virtual int execute() __asm__("FUN_08ca1204");
    static int create(CGTerrainController &controller, int isSingle, int session, int context, int layer, const CHydraContainerList &containers, CGTerrainGetContainerTask *&task) __asm__("FUN_08ca1438");
    int session() const { return m_session; }
    int context() const { return m_context; }
    CHydraContainerList &containers() { return m_containers; }
    CHydraAccessorList &accessors() { return m_accessors; }

    CGTerrainController *m_controller;
    int m_isSingle;
    int m_session;
    int m_context;
    int m_layer;
    CHydraContainerList m_containers;
    CHydraAccessorList m_accessors;
    int m_isDone;
};

class CGTerrainController : public CGHydraController {
public:
    CGTerrainController(CGHydraServer *server);
    virtual ~CGTerrainController();
    static int create(CGHydraServer *server, CGTerrainController *&controller) __asm__("FUN_08ca0bd8");
    int addResource(const CSoarResource &resource) __asm__("FUN_08ca0210");
    int readHeader(const CSoarResource &resource) __asm__("FUN_08c9fef4");
    void requestGetSingleContainer(int session, int context, int layer, unsigned long long container) __asm__("FUN_08ca0d20");
    void requestGetMultipleContainers(int session, int context, int layer, CHydraContainerList containers) __asm__("FUN_08ca0830");
    void requestFreeContainer(const CHydraAccessor &accessor) __asm__("FUN_08ca08b0");
    void completeGetContainer(CGTerrainGetContainerTask &task) __asm__("FUN_08ca0aa8");
    void requestGetLayerInfo(int layer, CHBList<CGLayerInfo> &layers) __asm__("FUN_08ca102c");
    int executeGetContainer(CGTerrainGetContainerTask &task) __asm__("FUN_08ca0eb4");

private:
    CGTaskQueue *m_queue;
    CSoarReference m_loader;
    CSoarReference m_terrain;
    STerrainResource m_resources[16];
    CSoarTerrainHeader m_header;
};

#endif
