#ifndef CNAVEXLOGDEVTRAILMANAGEMENT_H
#define CNAVEXLOGDEVTRAILMANAGEMENT_H

#pragma interface

#include "CNavExLogdevFunctions.h"

class CNavExLogdevTrailManagementClient {
public:
    CNavExLogdevTrailManagementClient();
    virtual ~CNavExLogdevTrailManagementClient();
    void setSession(int session) { m_session = session; }
    void clearSession() { m_session = 0; }

private:
    int m_4[32];
    unsigned short m_session;
};

class CNavExLogdevTrailManagement {
public:
    CNavExLogdevTrailManagement(int instance);
    virtual ~CNavExLogdevTrailManagement();
    virtual void requestWP_TrailStore(const int &start, const int &count, const unsigned short &fields, const CNavWritable &filter, const CNavDataObject &name, const CNavSegmentId &segment) __asm__("FUN_08e285b0");
    virtual void requestWP_TrailStore(const int &start, const int &count, const unsigned short &fields, const CNavWritable &filter, const CNavDataBuffer &name, const CNavSegmentId &segment) __asm__("FUN_08e286b4");
    virtual void requestHRI_TrailStoreMetaInfo(const CNavSegmentId &segment, const CNavDataObject &name) __asm__("FUN_08e28760");
    virtual void requestHRI_TrailStoreMetaInfo(const CNavSegmentId &segment, const CNavDataBuffer &name) __asm__("FUN_08e28824");
    void requestHRI_TrailVisibility(const CNavSegmentId &segment, const int &visible) __asm__("FUN_08e288bc");
    void requestHRI_TrailDelete(const CNavSegmentId &segment) __asm__("FUN_08e28984");

private:
    CNavExLogdevTrailManagementClient m_client;
    unsigned char m_instance;
    CNavExLogicalDevice *m_device;
    CNavDataBuffer m_buffer;
};

#endif
