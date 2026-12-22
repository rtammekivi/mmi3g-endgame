#ifndef CSMSPDU_H
#define CSMSPDU_H

#pragma interface

#include "CHBString.h"

enum CSmsMessageType {
    UnknownMessage,
    Deliver,
    DeliverReport,
    StatusReport,
    Command,
    Submit,
    SubmitReport,
};

enum CSmsResult {
    SmsOk,
    SmsWrongStorage,
    SmsMalformed,
    SmsUnsupported,
    SmsTooLong,
    SmsNoSpace,
    SmsNoAddress = 7,
    SmsNotPresent,
};

class CDateTime {
public:
    CDateTime();
    ~CDateTime();

private:
    int m_data[2];
};

class CSmsTimeStamp {
public:
    CSmsTimeStamp();
    CSmsTimeStamp &operator=(const CSmsTimeStamp &other) __asm__("FUN_08962b18");
    virtual ~CSmsTimeStamp();
    unsigned decode(unsigned size, const unsigned char *data) __asm__("FUN_08f77858");
    unsigned encode(unsigned size, unsigned char *data) const __asm__("FUN_08f77930");

private:
    int m_valid;
    CDateTime m_time;
    unsigned char m_zone;
};

class CSmsValidity {
public:
    enum Format {
        NotPresent,
        Relative,
        Enhanced,
        Absolute,
    };

    CSmsValidity(unsigned char period);
    CSmsValidity &operator=(const CSmsValidity &other) __asm__("FUN_08962b50");
    virtual ~CSmsValidity();
    unsigned decode(Format format, unsigned size, const unsigned char *data) __asm__("FUN_08f77628");
    unsigned encode(unsigned size, unsigned char *data) const __asm__("FUN_08f77690");
    Format format() const __asm__("FUN_08f77618");

private:
    Format m_format;
    unsigned char m_period;
    CSmsTimeStamp m_time;
};

struct CSmsDigits {
    unsigned char m_digits[20];
};

class CSmsAddress {
public:
    enum Type {
        UnknownType,
        International = 16,
        Alphanumeric = 80,
    };

    CSmsAddress();
    virtual ~CSmsAddress();
    CSmsAddress &operator=(const CSmsAddress &other)
    {
        m_type = other.m_type;
        m_plan = other.m_plan;
        m_length = other.m_length;
        m_digits = other.m_digits;
        return *this;
    }
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual unsigned decode(unsigned size, const unsigned char *data, unsigned count) __asm__("FUN_08f7d0c8");
    int setText(const CHBString &text) __asm__("FUN_08f7d11c");
    CHBString text() const __asm__("FUN_08f7d210");
    unsigned decodeServiceCentre(unsigned size, const unsigned char *data) __asm__("FUN_08f7d330");
    unsigned encodeServiceCentre(unsigned size, unsigned char *data) const __asm__("FUN_08f7d38c");
    unsigned decode(unsigned size, const unsigned char *data) __asm__("FUN_08f7d3f4");
    unsigned encode(unsigned size, unsigned char *data) const __asm__("FUN_08f7d420");
    unsigned length() const __asm__("FUN_08f7d470");

private:
    int m_type;
    int m_plan;
    unsigned m_length;
    CSmsDigits m_digits;
};

class CSmsUserText {
public:
    enum Coding {
        Gsm7 = 1,
        Ucs2,
        Binary,
    };

    CSmsUserText();
    CSmsUserText(const CHBString &text);
    virtual ~CSmsUserText();
    void setText(const CHBString &text) __asm__("FUN_08f78fc4");
    void decodeGsm7(unsigned bit, unsigned count, unsigned size, const unsigned char *data) __asm__("FUN_08f78ecc");
    unsigned encodeGsm7(unsigned bits, unsigned size, unsigned char *data) const __asm__("FUN_08f79088");
    void decodeBinary(unsigned size, const unsigned char *data) __asm__("FUN_08f79164");
    int decodeUcs2(unsigned count, unsigned size, const unsigned char *data) __asm__("FUN_08f791d8");
    unsigned encodeUcs2(unsigned size, unsigned char *data) const __asm__("FUN_08f792b4");
    unsigned fittingLength(unsigned from, unsigned octets) const __asm__("FUN_08f79428");
    CHBString text() const __asm__("FUN_08f793e0");
    unsigned units() const __asm__("FUN_08f79404");
    unsigned octets() const __asm__("FUN_08f79416");
    Coding coding() const __asm__("FUN_08f794b4");

private:
    CHBString m_text;
    Coding m_coding;
    unsigned m_octets;
};

struct CSmsConcatHeader8 {
    unsigned char m_reference;
    unsigned char m_partCount;
    unsigned char m_part;
};

struct CSmsConcatHeader16 {
    unsigned short m_reference;
    unsigned char m_partCount;
    unsigned char m_part;
};

struct CSmsPorts8 {
    unsigned char m_destination;
    unsigned char m_originator;
};

struct CSmsPorts16 {
    unsigned short m_destination;
    unsigned short m_originator;
};

class CSmsPdu;

class CSmsPduSettings {
public:
    virtual ~CSmsPduSettings();
    virtual int s2();
    virtual int s3();
    virtual int s4();
    virtual const CSmsAddress &serviceCentre();
    virtual int s6();
    virtual CSmsValidity validity();
    virtual int s8();
    virtual int statusReportRequested();
    virtual int s10();
    virtual unsigned char protocolId();
};

class CSmsPduMessage {
public:
    CSmsPduMessage(CSmsPdu *pdu);
    virtual ~CSmsPduMessage();
    virtual int reset();
    virtual int setStorage(const unsigned &storage);
    virtual int m4();
    virtual int m5();
    virtual int m6();
    virtual int m7();
    virtual int m8();
    virtual int m9();
    virtual int m10();
    virtual int m11();
    virtual int m12();
    virtual int m13();
    virtual int m14();
    virtual int m15();
    virtual int m16();
    virtual int m17();
    virtual int m18();
    virtual int m19();
    virtual int m20();
    virtual int m21();
    virtual int m22();
    virtual int m23();
    virtual int protocolId(unsigned char &id);
    virtual int setCoding(const int &coding);
    virtual int dataCoding(unsigned char &coding);
    virtual int m27();
    virtual int m28();
    virtual int m29();
    virtual int m30();
    virtual int m31();
    virtual int m32();
    virtual int m33();
    virtual int m34();
    virtual int m35();
    virtual int m36();
    virtual int userDataLength(unsigned char &length);
    virtual int m38();
    virtual int m39();
    virtual int setText(const CHBString &text);
    virtual int text(CHBString &text);
    virtual int m42();
    virtual int binary(CHBString &hex);
    virtual int m44();
    virtual int decode(unsigned char octet, unsigned size, const unsigned char *data);
    virtual int encode(CHBString &hex);
    virtual int decodeUserData(unsigned char coding, unsigned count, unsigned size, const unsigned char *data);
    virtual int encodeUserData(CHBString &hex);
    virtual int prepare();
    virtual int m50();
    virtual int parameterIndicator(unsigned char &indicator);
    virtual int setDataCoding(const unsigned char &coding);

protected:
    CSmsPdu *m_pdu;
};

class CSmsTextPdu : public CSmsPduMessage {
public:
    CSmsTextPdu(CSmsPdu *pdu);
    int clearText() __asm__("FUN_08f7b4d8");
    virtual int userDataLength(unsigned char &length) __asm__("FUN_08f7b774");
    virtual int setText(const CHBString &text) __asm__("FUN_08f7b598");
    virtual int text(CHBString &text) __asm__("FUN_08f7b5e4");
    virtual int binary(CHBString &hex) __asm__("FUN_08f7b65c");
    virtual int dataCoding(unsigned char &coding) __asm__("FUN_08f7b6f4");
    virtual int decodeUserData(unsigned char coding, unsigned count, unsigned size, const unsigned char *data)
        __asm__("FUN_08f7b85c");
    virtual int encodeUserData(CHBString &hex) __asm__("FUN_08f7b998");

protected:
    int m_messageClass;
    CSmsUserText m_text;
};

class CSmsDeliverPdu : public CSmsTextPdu {
public:
    CSmsDeliverPdu(CSmsPdu *pdu);
    virtual int reset() __asm__("FUN_08f7a3a8");
    virtual int setStorage(const unsigned &storage) __asm__("FUN_08f7a430");
    virtual int decode(unsigned char octet, unsigned size, const unsigned char *data) __asm__("FUN_08f7a590");
    virtual int encode(CHBString &hex) __asm__("FUN_08f7a674");

private:
    int m_noMoreMessages;
    int m_statusReportIndication;
    int m_replyPath;
    CSmsAddress m_originator;
    CSmsTimeStamp m_time;
};

class CSmsSubmitPdu : public CSmsTextPdu {
public:
    CSmsSubmitPdu(CSmsPdu *pdu);
    virtual int reset() __asm__("FUN_08f79d28");
    virtual int setStorage(const unsigned &storage) __asm__("FUN_08f79dc0");
    virtual int decode(unsigned char octet, unsigned size, const unsigned char *data) __asm__("FUN_08f79f9c");
    virtual int encode(CHBString &hex) __asm__("FUN_08f7a0b0");
    virtual int prepare() __asm__("FUN_08f7a2a8");

private:
    int m_rejectDuplicates;
    int m_statusReportRequest;
    int m_replyPath;
    unsigned char m_reference;
    CSmsAddress m_destination;
    CSmsValidity m_validity;
};

class CSmsStatusReportPdu : public CSmsPduMessage {
public:
    CSmsStatusReportPdu(CSmsPdu *pdu);
    virtual int reset() __asm__("FUN_08f79658");
    virtual int setStorage(const unsigned &storage) __asm__("FUN_08f7970c");
    virtual int dataCoding(unsigned char &coding) __asm__("FUN_08f79908");
    virtual int protocolId(unsigned char &id) __asm__("FUN_08f79950");
    virtual int decode(unsigned char octet, unsigned size, const unsigned char *data) __asm__("FUN_08f79978");
    virtual int encode(CHBString &hex) __asm__("FUN_08f79aa0");
    virtual int setDataCoding(const unsigned char &coding) __asm__("FUN_08f798e8");

private:
    int m_statusReportQualifier;
    int m_noMoreMessages;
    unsigned char m_reference;
    CSmsAddress m_recipient;
    CSmsTimeStamp m_submitTime;
    CSmsTimeStamp m_dischargeTime;
    unsigned char m_status;
    unsigned char m_parameterIndicator;
    unsigned char m_dataCoding;
};

class CSmsPdu {
public:
    CSmsPdu(CSmsPduSettings *settings);
    virtual ~CSmsPdu();
    virtual int reset(int type) __asm__("FUN_08f77d6c");
    virtual int p3();
    virtual int p4();
    virtual int p5();
    virtual int p6();
    virtual int p7();
    virtual int setServiceCentre(const CSmsAddress &address) __asm__("FUN_08f77fa0");
    virtual int serviceCentre(CSmsAddress &address) __asm__("FUN_08f77fd4");
    virtual int p10();
    virtual int p11();
    virtual int p12();
    virtual int p13();
    virtual int p14();
    virtual int p15();
    virtual int p16();
    virtual int p17();
    virtual int p18();
    virtual int p19();
    virtual int p20();
    virtual int p21();
    virtual int p22();
    virtual int setDestination(const CSmsAddress &address);
    virtual int p24();
    virtual int p25();
    virtual int p26();
    virtual int p27();
    virtual int p28();
    virtual int p29();
    virtual int p30();
    virtual int p31();
    virtual int p32();
    virtual int p33();
    virtual int p34();
    virtual int p35();
    virtual int p36();
    virtual int p37();
    virtual int p38();
    virtual int p39();
    virtual int p40();
    virtual int p41();
    virtual int p42();
    virtual int p43();
    virtual int setText(const CHBString &text);
    virtual int p45();
    virtual int p46();
    virtual int p47();
    virtual int p48();
    virtual int decode(int storage, const CHBString &hex) __asm__("FUN_08f78450");
    virtual int p50();
    virtual int p51();
    virtual int setConcatHeader(const CSmsConcatHeader8 &header) __asm__("FUN_08f786d8");
    virtual int concatHeader(CSmsConcatHeader8 &header) __asm__("FUN_08f7873c");
    virtual int setConcatHeader(const CSmsConcatHeader16 &header) __asm__("FUN_08f78780");
    virtual int concatHeader(CSmsConcatHeader16 &header) __asm__("FUN_08f787e8");
    virtual int setPorts(const CSmsPorts8 &ports);
    virtual int ports(CSmsPorts8 &ports) __asm__("FUN_08f78890");
    virtual int setPorts(const CSmsPorts16 &ports);
    virtual int ports(CSmsPorts16 &ports) __asm__("FUN_08f78934");
    virtual void setNext(CSmsPdu *next);
    virtual CSmsPdu *next();
    virtual int setType(unsigned storage, CSmsMessageType type) __asm__("FUN_08f77e8c");
    virtual int setCoding(const CSmsUserText::Coding &coding);
    virtual int encodeHeader(CHBString &hex) __asm__("FUN_08f7853c");
    virtual int decodeUserData(unsigned char coding, unsigned count, unsigned size, const unsigned char *data);
    virtual int encodeUserData(CHBString &hex);
    virtual unsigned decodeHeader(unsigned size, const unsigned char *data);
    virtual unsigned char *findElement(int id, int occurrence) __asm__("FUN_08f7898c");
    unsigned char *addElement(unsigned char id, unsigned length) __asm__("FUN_08f7868a");
    CSmsPdu *self() __asm__("FUN_08f77a6c") __attribute__((const));

    CSmsPduSettings *m_settings;
    CSmsDeliverPdu m_deliver;
    CSmsSubmitPdu m_submit;
    CSmsStatusReportPdu m_statusReport;
    CSmsPduMessage *m_message;
    unsigned m_storage;
    int m_status;
    CSmsAddress m_serviceCentre;
    int m_hasHeader;
    unsigned char m_protocolId;
    unsigned char m_headerLength;
    unsigned char m_header[140];
    int m_state;
};

unsigned smsHexToOctets(unsigned size, unsigned char *octets, const CHBString &text) __asm__("FUN_08f77c10");
void smsOctetsToHex(unsigned size, const unsigned char *octets, CHBString &hex) __asm__("FUN_08f77cb8");
CSmsMessageType smsMessageType(unsigned storage, unsigned char firstOctet) __asm__("FUN_08f77e18");

inline int bothSet(int a, int b)
{
    return a & b;
}

#endif
