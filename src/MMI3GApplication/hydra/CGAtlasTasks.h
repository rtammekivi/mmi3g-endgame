#ifndef CGATLASTASKS_H
#define CGATLASTASKS_H

#pragma interface

#include "CGAtlasController.h"

class CGAtlasGetContainerTask : public CGTask {
public:
    CGAtlasGetContainerTask(CGAtlasController *controller, SGAtlasDatabase *database);
    virtual ~CGAtlasGetContainerTask();
    virtual bool execute() __asm__("FUN_08c8e9f4");
    virtual void complete() __asm__("FUN_08c8e7a0");
    static bool create(CGAtlasController *controller, SGAtlasDatabase *database, int single, int token, int client,
                       unsigned layer, const CHBList<unsigned long long> &handles, CGAtlasGetContainerTask *&task)
        __asm__("FUN_08c8e920");

    int getToken() const { return m_token; }
    int getClient() const { return m_client; }

    CGAtlasController *m_controller;
    SGAtlasDatabase *m_database;
    int m_single;
    int m_token;
    int m_client;
    unsigned m_layer;
    CHBList<unsigned long long> m_handles;
    CHBList<SGSingleContainer> m_containers;
    int m_result;
};

class CGAtlasGetSurfaceContainerTask : public CGTask {
public:
    CGAtlasGetSurfaceContainerTask(CGAtlasController *controller, SGAtlasDatabase *database);
    virtual ~CGAtlasGetSurfaceContainerTask();
    virtual bool execute() __asm__("FUN_08c8e614");
    virtual void complete() __asm__("FUN_08c8e23c");
    static bool create(CGAtlasController *controller, SGAtlasDatabase *database, int single, int token, int client,
                       unsigned layer, const CHBList<unsigned long long> &handles,
                       CGAtlasGetSurfaceContainerTask *&task) __asm__("FUN_08c8e42c");

    int getToken() const { return m_token; }
    int getClient() const { return m_client; }

    CGAtlasController *m_controller;
    SGAtlasDatabase *m_database;
    int m_single;
    int m_token;
    int m_client;
    unsigned m_layer;
    CHBList<unsigned long long> m_handles;
    CHBList<SGSingleContainer> m_containers;
    int m_result;
};

class COrionContainerReceiver {
public:
    COrionContainerReceiver();
    virtual ~COrionContainerReceiver();
    virtual void deliver(unsigned long long container) = 0;
    virtual bool descend(unsigned long long minimum, unsigned long long maximum) = 0;
};

struct CGSurfaceModule : public CHeapObject {
    CGSurfaceModule();

    int m_28[3];
    unsigned char m_minimumLevel;
    unsigned m_containerSize;
};

class CGAtlasGetSurfaceContainersInAreaTask : public CGTask, public COrionContainerReceiver {
public:
    CGAtlasGetSurfaceContainersInAreaTask(CGAtlasController *controller, SGAtlasDatabase *database,
                                          const CHBList<SGPoint> &area);
    virtual ~CGAtlasGetSurfaceContainersInAreaTask();
    virtual bool execute() __asm__("FUN_08c8f4fc");
    virtual void complete() __asm__("FUN_08c8efc4");
    virtual void deliver(unsigned long long container) __asm__("FUN_08c8f704");
    virtual bool descend(unsigned long long minimum, unsigned long long maximum) __asm__("FUN_08c8f0a0");
    static bool create(CGAtlasController *controller, SGAtlasDatabase *database, int token, int client, unsigned layer,
                       const CHBList<SGPoint> &area, CGAtlasGetSurfaceContainersInAreaTask *&task)
        __asm__("FUN_08c8f124");
    void getPixelCoordinates(int longitude, int latitude, unsigned char level, unsigned &x, unsigned &y) const
        __asm__("FUN_08c8ee40");
    unsigned long long getContainerId(unsigned x, unsigned y, unsigned char level) const __asm__("FUN_08c8eefc");
    void getContainerPosition(unsigned long long container, unsigned &x, unsigned &y, unsigned char &level) const
        __asm__("FUN_08c8efdc");
    void getWgsCoordinates(unsigned x, unsigned y, unsigned char level, int &longitude, int &latitude) const;
    SGArea getBoundingRectangle() const __asm__("FUN_08c8f424");

    int getToken() const { return m_token; }
    int getClient() const { return m_client; }

    CGAtlasController *m_controller;
    SGAtlasDatabase *m_database;
    int m_token;
    int m_client;
    unsigned m_layer;
    CHBList<SGPoint> m_area;
    SGArea m_bounds;
    CHBList<SGContainerElement> m_containers;
    int m_result;
};

class CGAtlasGetContainersInAreaTask : public CGTask, public COrionContainerReceiver {
public:
    CGAtlasGetContainersInAreaTask(CGAtlasController *controller, SGAtlasDatabase *database,
                                   const CHBList<SGPoint> &area);
    virtual ~CGAtlasGetContainersInAreaTask();
    virtual bool execute() __asm__("FUN_08c8fbe0");
    virtual void complete();
    virtual void deliver(unsigned long long container);
    virtual bool descend(unsigned long long minimum, unsigned long long maximum);
    static bool create(CGAtlasController *controller, SGAtlasDatabase *database, int token, int client, unsigned layer,
                       const CHBList<SGPoint> &area, CGAtlasGetContainersInAreaTask *&task) __asm__("FUN_08c8f958");

    int getToken() const { return m_token; }
    int getClient() const { return m_client; }

    CGAtlasController *m_controller;
    SGAtlasDatabase *m_database;
    int m_token;
    int m_client;
    unsigned m_layer;
    CHBList<SGPoint> m_area;
    SGArea m_bounds;
    unsigned long long m_minimum;
    unsigned long long m_maximum;
    CHBList<SGContainerElement> m_containers;
    int m_result;
};

#endif
