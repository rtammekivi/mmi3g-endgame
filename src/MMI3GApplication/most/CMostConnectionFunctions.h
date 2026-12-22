#ifndef CMOSTCONNECTIONFUNCTIONS_H
#define CMOSTCONNECTIONFUNCTIONS_H

#pragma interface
#include "CHBFunctionPropArrayOfRecord.h"
#include "CHBRecordColumn.h"

class CMostConnectionStatusListFunction : public CHBFunctionPropArrayOfRecord {
public:
    CMostConnectionStatusListFunction();
    virtual ~CMostConnectionStatusListFunction();
    virtual void reset();
    virtual void createRecords(unsigned char count);

    int setState(int index, int state);

private:
    CHBNumberColumn m_states;
    CHBStreamColumn m_addresses;
    CHBNumberColumn m_signalLevels;
    CHBNumberColumn m_transmitPowers;
};

class CMostConnectionsFunction : public CHBFunctionPropArrayOfRecord {
public:
    CMostConnectionsFunction();
    virtual ~CMostConnectionsFunction();
    virtual void reset();
    virtual void createRecords(unsigned char count);

    int setState(int index, int state);

private:
    CHBNumberColumn m_states;
    CHBNumberColumn m_connectReasons;
    CHBNumberColumn m_disconnectReasons;
    CHBStreamColumn m_addresses;
    CHBNumberColumn m_profiles;
    CHBNumberColumn m_instances;
};

class CMostPairedDeviceListFunction : public CHBFunctionPropArrayOfRecord {
public:
    CMostPairedDeviceListFunction();
    virtual ~CMostPairedDeviceListFunction();
    virtual void reset();
    virtual void createRecords(unsigned char count);

    int setAddress(int index, const CHBMessageStream &address);

private:
    CHBStringColumn m_names;
    CHBStreamColumn m_addresses;
    CHBStreamColumn m_deviceClasses;
    CHBNumberColumn m_kinds;
    CHBNumberColumn m_states;
};

#endif
