#ifndef CNAVAPPEVENTHANDLER_H
#define CNAVAPPEVENTHANDLER_H

#include "CNavCtrlEvent.h"

template <class T> class CNavAppEventHandler : public CNavAppListener {
public:
    typedef void (T::*Handler)(const CNavAppEvent &event);

    CNavAppEventHandler();
    CNavAppEventHandler(T *target, Handler handler, int id);
    virtual ~CNavAppEventHandler();
    virtual void processEvent(const CNavAppEvent &event);
    void operator=(const CNavAppEventHandler &other);

private:
    T *m_target;
    Handler m_handler;
    int m_id;
};

template <class T> CNavAppEventHandler<T>::CNavAppEventHandler() : m_target(0), m_handler(0)
{
}

template <class T>
CNavAppEventHandler<T>::CNavAppEventHandler(T *target, Handler handler, int id)
    : m_target(target), m_handler(handler), m_id(id)
{
}

template <class T> CNavAppEventHandler<T>::~CNavAppEventHandler()
{
    m_target = 0;
    m_handler = 0;
}

template <class T>
void CNavAppEventHandler<T>::operator=(const CNavAppEventHandler &other)
{
    m_target = other.m_target;
    m_handler = other.m_handler;
    m_id = other.m_id;
}

#endif
