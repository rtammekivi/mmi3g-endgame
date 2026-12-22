#ifndef CNAVCOMMANDQUEUE_H
#define CNAVCOMMANDQUEUE_H

#pragma interface
#include "CHBList.h"

class CNavCommand {
public:
    CNavCommand();
    virtual ~CNavCommand();
    virtual void start();
    int id() const __asm__("FUN_08dad354");
    int timeout() const __asm__("FUN_08dad364");

    int m_isPending;
};

template <> CNavCommand *&CHBList<CNavCommand *>::operator[](int index);
template <> void CHBList<CNavCommand *>::append(CNavCommand *const &value);
template <> void CHBList<CNavCommand *>::remove(int first, int last);
void insert(CHBList<CNavCommand *> &commands, int index, CNavCommand *command) __asm__("FUN_08daec64");

class CNavTimerListener {
public:
    virtual void onTimer(int reason);
};

class CNavCommandTimer {
public:
    void stop() __asm__("FUN_08094a38");
    void start(int milliseconds, int isSingleShot) __asm__("FUN_08094afc");
    int isRunning() const { return m_isRunning != 0; }

    int m_0[3];
    int m_isRunning;
    CNavTimerListener *m_listener;
};

template <class Client> class CNavCommandQueue {
public:
    CNavCommandQueue();
    virtual ~CNavCommandQueue();
    virtual int start();
    void setInsertPosition(int position);
    void add(CNavCommand *command);
    void addPending(CNavCommand *command);
    void onFinished(int id);

private:
    void deactivate(int root);
    void activate(int root);
    void startParents(int root);

    int m_isActive;
    CNavCommandQueue *m_parent;
    int m_root;
    int m_16[5];
    int m_isRunning;
    CHBList<CNavCommand *> m_commands;
    int m_position;
    CNavCommandTimer m_timer;
};

#endif
