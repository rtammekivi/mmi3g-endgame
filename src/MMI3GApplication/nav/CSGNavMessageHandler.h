#ifndef CSGNAVMESSAGEHANDLER_H
#define CSGNAVMESSAGEHANDLER_H

#include "CSGNavClientBase.h"

template <class T> class CSGNavMessageHandler : public CHBClient_08108aec {
public:
    typedef void (T::*Handler)(CHBMessage *msg);

    CSGNavMessageHandler();
    CSGNavMessageHandler(T *target, Handler handler, int id);
    virtual ~CSGNavMessageHandler();
    virtual void onMessage(CHBMessage *msg);
    void operator=(const CSGNavMessageHandler &other);

private:
    T *m_target;
    Handler m_handler;
    int m_id;
};

template <class T> CSGNavMessageHandler<T>::CSGNavMessageHandler() : m_target(0), m_handler(0)
{
}

template <class T>
CSGNavMessageHandler<T>::CSGNavMessageHandler(T *target, Handler handler, int id)
    : m_target(target), m_handler(handler), m_id(id)
{
}

template <class T> CSGNavMessageHandler<T>::~CSGNavMessageHandler()
{
    m_target = 0;
    m_handler = 0;
}

template <class T>
void CSGNavMessageHandler<T>::operator=(const CSGNavMessageHandler &other)
{
    m_target = other.m_target;
    m_handler = other.m_handler;
    m_id = other.m_id;
}

#endif
