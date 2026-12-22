#ifndef CGTMCFILTERS_H
#define CGTMCFILTERS_H

#pragma interface

#include "CTmcRejectedEventCodes.h"
#include "CTmcStorage.h"

class CTmcRouteStorage : public CTmcStorageBase {
public:
    CTmcRouteStorage(int indexed, int mode);

private:
    int m_data[13];
};

class CTmcRadiusStorage : public CTmcStorageBase {
public:
    CTmcRadiusStorage(int indexed, int mode);

private:
    int m_data[13];
};

class CTmcAreaStorage : public CTmcStorageBase {
public:
    CTmcAreaStorage(int indexed, int mode);

private:
    int m_data[13];
};

class CGTmcFilter : public CTmcStorageBase {
protected:
    CTmcStorageBase *m_accepted;
    CTmcStorageBase *m_refused;
    CTmcSource *m_source;
    int m_position;
};

class CGTmcRouteFilter : public CGTmcFilter {
public:
    CGTmcRouteFilter(CTmcStorageBase *accepted, CTmcStorageBase *refused);
};

class CGTmcSdarsNoFreeFlowingFilter : public CGTmcFilter {
public:
    CGTmcSdarsNoFreeFlowingFilter(CTmcStorageBase *accepted, CTmcStorageBase *refused);
};

class CGTmcIsAreaFilter : public CGTmcFilter {
public:
    CGTmcIsAreaFilter(CTmcStorageBase *accepted, CTmcStorageBase *refused);
};

class CGTmcHasCoordFilter : public CGTmcFilter {
public:
    CGTmcHasCoordFilter(CTmcStorageBase *accepted, CTmcStorageBase *refused);
};

class CGTmcSdarsIncidentFilter : public CGTmcFilter {
public:
    CGTmcSdarsIncidentFilter(CTmcStorageBase *accepted, CTmcStorageBase *refused);
};

class CGTmcIsExtremeUrgentFilter : public CGTmcFilter {
public:
    CGTmcIsExtremeUrgentFilter(CTmcStorageBase *accepted, CTmcStorageBase *refused);
};

class CGTmc50kmRadiusFilter : public CGTmcFilter {
public:
    CGTmc50kmRadiusFilter(CTmcStorageBase *accepted, CTmcStorageBase *refused);

private:
    int m_region[5];
};

class CGTmcClassFilter : public CGTmcFilter {
public:
    CGTmcClassFilter(int roadClass, CTmcStorageBase *accepted, CTmcStorageBase *refused);

private:
    int m_roadClass;
};

class CGTmcCountryFilter : public CGTmcFilter {
public:
    CGTmcCountryFilter(int country, CTmcStorageBase *accepted, CTmcStorageBase *refused);

private:
    int m_country;
};

class CGTmcRejectedEventCodeFilter : public CGTmcFilter {
public:
    CGTmcRejectedEventCodeFilter(CTmcEventCodeList *codes, int rejected, CTmcStorageBase *accepted, CTmcStorageBase *refused);

private:
    CTmcEventCodeList m_codes;
    int m_rejected;
};

#endif
