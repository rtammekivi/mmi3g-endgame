#ifndef CGNAVPERSISTENCE_H
#define CGNAVPERSISTENCE_H

#pragma interface

class CGNavPersistenceClient {
public:
    virtual void processPersistenceEvent(int fileID, int event) = 0;
};

class CGNavRouteMemoryPersistence {
public:
    virtual void read() = 0;
    virtual void write() = 0;
    virtual void enable() = 0;
};

#endif
