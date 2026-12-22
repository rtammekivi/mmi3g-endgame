#ifndef CMOSTRECORDPROPERTIES_H
#define CMOSTRECORDPROPERTIES_H

#pragma interface

#include "CMostField.h"
#include "CMostPropertyBase.h"

class CMostRecordProperty : public CMostPropertyBase {
public:
    CMostRecordProperty(CMostConnection *connection);
    virtual ~CMostRecordProperty();

    int m_4[3];
    int m_10;
    int m_14;
    unsigned short m_functionId;
    int m_opTypes;
    int m_20[50];
    int m_e8;
    CMostFieldList m_setFields;
    int m_114[5];
    CMostFieldList m_changeFields;
    CMostFieldList m_fields;
    CMostIndexRange m_fieldRange;
    CMostIndexRange m_indexRange;
    CMostIndexRange m_190;
    CMostIndexRange m_19c;
    int m_fieldCount;
    int m_1ac[3];
};

class CMostRecord605 : public CMostRecordProperty {
public:
    CMostRecord605();
    virtual ~CMostRecord605();

    CMostLongField m_field0;
    CMostLongField m_field1;
    CMostLongField m_field2;
    CMostLongField m_field3;
    CMostLongField m_field4;
    CMostLongField m_field5;
    CMostLongField m_field6;
    CMostLongField m_field7;
    CMostLongField m_field8;
    CMostLongField m_field9;
    CMostNumberVector m_vector;
};

class CMostRecord254 : public CMostRecordProperty {
public:
    CMostRecord254();
    virtual ~CMostRecord254();

    CMostWordField m_field0;
    CMostWordField m_field1;
    CMostWordField m_field2;
    CMostWordField m_field3;
    CMostWordField m_field4;
    CMostWordField m_field5;
    CMostWordField m_field6;
    CMostWordField m_field7;
    CMostNumberVector m_vector;
};

class CMostRecord117 : public CMostRecordProperty {
public:
    CMostRecord117();
    virtual ~CMostRecord117();

    CMostByteField m_field0;
    CMostByteField m_field1;
    CMostByteField m_field2;
    CMostByteField m_field3;
    CMostByteField m_field4;
    CMostByteField m_field5;
    CMostByteField m_field6;
    CMostByteField m_field7;
    CMostByteField m_field8;
    CMostByteField m_field9;
    CMostByteField m_field10;
    CMostByteField m_field11;
    CMostByteField m_field12;
    CMostByteField m_field13;
    CMostByteField m_field14;
    CMostByteField m_field15;
    CMostNumberVector m_vector;
};

class CMostRecord107 : public CMostRecordProperty {
public:
    CMostRecord107();
    virtual ~CMostRecord107();

    CMostByteField m_field0;
    CMostByteField m_field1;
    CMostByteField m_field2;
    CMostByteField m_field3;
    CMostByteField m_field4;
    CMostByteField m_field5;
    CMostByteField m_field6;
    CMostByteField m_field7;
    CMostByteField m_field8;
    CMostByteField m_field9;
    CMostByteField m_field10;
    CMostByteField m_field11;
    CMostByteField m_field12;
    CMostByteField m_field13;
    CMostByteField m_field14;
    CMostByteField m_field15;
    CMostNumberVector m_vector;
};

class CMostRecord558 : public CMostRecordProperty {
public:
    CMostRecord558();
    virtual ~CMostRecord558();

    CMostFlagField m_field0;
    CMostFlagField m_field1;
    CMostFlagField m_field2;
    CMostFlagField m_field3;
    CMostFlagField m_field4;
    CMostFlagField m_field5;
    CMostFlagField m_field6;
    CMostFlagField m_field7;
    CMostFlagVector m_vector;
};

class CMostRecord462 : public CMostRecordProperty {
public:
    CMostRecord462();
    virtual ~CMostRecord462();

    CMostFlagField m_field0;
    CMostFlagField m_field1;
    CMostFlagField m_field2;
    CMostFlagField m_field3;
    CMostFlagVector m_vector;
};

class CMostRecordd20 : public CMostRecordProperty {
public:
    CMostRecordd20();
    virtual ~CMostRecordd20();

    CMostByteField m_field0;
    CMostByteField m_field1;
    CMostByteField m_field2;
    CMostByteField m_field3;
    CMostByteField m_field4;
    CMostByteField m_field5;
    CMostByteField m_field6;
    CMostNumberVector m_vector;
};

class CMostRecord450 : public CMostRecordProperty {
public:
    CMostRecord450();
    virtual ~CMostRecord450();

    CMostSignedByteField m_field0;
    CMostSignedByteField m_field1;
    CMostSignedByteField m_field2;
    CMostSignedByteField m_field3;
    CMostSignedByteField m_field4;
    CMostSignedByteField m_field5;
    CMostSignedByteField m_field6;
    CMostNumberVector m_vector;
};

class CMostEmptyRecord107 : public CMostRecordProperty {
public:
    CMostEmptyRecord107();
    virtual ~CMostEmptyRecord107();

    CMostNumberVector m_vector;
};

#endif
