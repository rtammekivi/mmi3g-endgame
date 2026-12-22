#ifndef CMOSTTUNERSEQUENCES_H
#define CMOSTTUNERSEQUENCES_H

#include "CMostSequenceProperties.h"

class CMostTunerSequence200 : public CMostSequenceProperty {
public:
    CMostTunerSequence200();
    virtual ~CMostTunerSequence200();

private:
    CMostByteField m_field0;
    CMostByteField m_field1;
    CMostByteField m_field2;
};

class CMostTunerSequence201 : public CMostSequenceProperty {
public:
    CMostTunerSequence201();
    virtual ~CMostTunerSequence201();

private:
    CMostStringField m_field0;
    CMostByteField m_field1;
    CMostLongField m_field2;
    CMostByteField m_field3;
    CMostWordField m_field4;
    CMostDataField m_field5;
    CMostByteField m_field6;
};

class CMostTunerSequencec06 : public CMostSequenceProperty {
public:
    CMostTunerSequencec06();
    virtual ~CMostTunerSequencec06();

private:
    CMostByteField m_field0;
    CMostLongField m_field1;
    CMostLongField m_field2;
    CMostLongField m_field3;
    CMostLongField m_field4;
    CMostLongField m_field5;
    CMostLongField m_field6;
    CMostLongField m_field7;
    CMostLongField m_field8;
    CMostLongField m_field9;
    CMostLongField m_field10;
    CMostLongField m_field11;
    CMostLongField m_field12;
};

class CMostTunerSequencec31 : public CMostSequenceProperty {
public:
    CMostTunerSequencec31();
    virtual ~CMostTunerSequencec31();

private:
    CMostStringField m_field0;
    CMostLongField m_field1;
    CMostStringField m_field2;
    CMostStringField m_field3;
    CMostStringField m_field4;
    CMostStringField m_field5;
    CMostStringField m_field6;
    CMostByteField m_field7;
    CMostStringField m_field8;
    CMostStringField m_field9;
    CMostStringField m_field10;
    CMostTextField m_field11;
};

class CMostTunerSequenceca5 : public CMostSequenceProperty {
public:
    CMostTunerSequenceca5();
    virtual ~CMostTunerSequenceca5();

private:
    CMostByteField m_field0;
    CMostWordField m_field1;
    CMostWordField m_field2;
};

class CMostTunerSequencee03 : public CMostSequenceProperty {
public:
    CMostTunerSequencee03();
    virtual ~CMostTunerSequencee03();

private:
    CMostByteField m_field0;
    CMostFlagField m_field1;
    CMostFlagField m_field2;
    CMostByteField m_field3;
};

class CMostTunerSequencee04 : public CMostSequenceProperty {
public:
    CMostTunerSequencee04();
    virtual ~CMostTunerSequencee04();

private:
    CMostFlagField m_field0;
    CMostStringField m_field1;
    CMostWordField m_field2;
    CMostStringField m_field3;
    CMostStringField m_field4;
    CMostStringField m_field5;
    CMostShortField m_field6;
};

class CMostTunerSequencef0c : public CMostSequenceProperty {
public:
    CMostTunerSequencef0c();
    virtual ~CMostTunerSequencef0c();

private:
    CMostStringField m_field0;
    CMostByteField m_field1;
    CMostLongField m_field2;
    CMostByteField m_field3;
    CMostWordField m_field4;
    CMostDataField m_field5;
    CMostByteField m_field6;
    CMostByteField m_field7;
    CMostByteField m_field8;
    CMostFlagField m_field9;
    CMostFlagField m_field10;
    CMostByteField m_field11;
    CMostByteField m_field12;
    CMostByteField m_field13;
    CMostStringField m_field14;
    CMostStringField m_field15;
    CMostStringField m_field16;
    CMostStringField m_field17;
};

#endif
