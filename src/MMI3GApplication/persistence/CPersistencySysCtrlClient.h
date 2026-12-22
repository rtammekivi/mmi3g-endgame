#ifndef CPERSISTENCYSYSCTRLCLIENT_H
#define CPERSISTENCYSYSCTRLCLIENT_H

#pragma interface

#include "CPersistencySysCtrlClientDataMapper.h"

class CSGPersistencyServiceImpl {
public:
    CSGPersistencyServiceImpl();
    virtual ~CSGPersistencyServiceImpl();

private:
    int m_4[26];
};

class CPersistencySysCtrlClient : public CSGPersistencyServiceImpl {
public:
    CPersistencySysCtrlClient(const CHBString &name, CPersistencySysCtrlClientDataMapper *mapper);
    CPersistencySysCtrlClient(CPersistencySysCtrlClientDataMapper *mapper);
    virtual ~CPersistencySysCtrlClient();

    void requestProfileData(const unsigned char &setId, const CPersistencyVersion &version, const CHBByteStream &data)
        __asm__("FUN_085240b4");
    void requestGeneralData(const unsigned char &setId, const CPersistencyVersion &version, const CHBByteStream &data)
        __asm__("FUN_0852413c");

private:
    CPersistencySysCtrlClientDataMapper *m_mapper;
    CHBString m_name;
};

#endif
