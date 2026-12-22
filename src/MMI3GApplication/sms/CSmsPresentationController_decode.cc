/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CSmsEntryC1Ev=0x0907b0cc _ZN13CSmsTimeStampC1Ev=0x08f7774c _ZN13CSmsTimeStampC1ERKS_=0x08961e70 _ZN13CSmsTimeStampD1Ev=0x08f77780 _ZN7CSmsPduC1ERK17CSmsSubmitMessage=0x08f77a7c _ZN7CSmsPduD1Ev=0x08f77b60 _ZN11CSmsAddressC1Ev=0x08f7cf3c _ZN11CSmsAddressD1Ev=0x08f7cf68 _ZN9CDateTimeC1Ev=0x0832a81c _ZN9CDateTimeD1Ev=0x0832a8a6 _ZN5CDateC1Ev=0x0832ab32 _ZN5CTimeC1Ev=0x0832a7fc */
#include "CSmsPresentationController.h"

extern const CHBTraceInfo traceDecode __asm__("d_09d056f8");
extern const char sTimestampValid[] __asm__("s_096ec3ac");
extern const char sNoValidTimstampResetTo0[] __asm__("s_096ec3bc");
extern const char sUnkownState[] __asm__("s_096ec3dc");
extern const char sDeliverMsgHasASentState[] __asm__("s_096ec3ec");
extern const char sSubmitMsgHasAReadState[] __asm__("s_096ec40c");
extern const char sCon8[] __asm__("s_096ec428");
extern const char sCon16[] __asm__("s_096ec430");
extern const char sTextMsgIndexStateMti[] __asm__("s_096ec438");
extern const char sStatusReportMsgIndexStateMti[] __asm__("s_096ec45c");
extern const char sConcatTextIndexReferenceConIndexNrMsgs[] __asm__("s_096ec488");
extern const char sBinaryMsgIndexStateMti[] __asm__("s_096ec4c8");
extern const char sConcatBinaryIndexReferenceConIndexNrMsgs[] __asm__("s_096ec4ec");
extern const char sUnkownTypeIndex[] __asm__("s_096ec52c");

class CDate {
public:
    CDate();

    short m_year;
    unsigned char m_month;
    unsigned char m_day;
};

class CTime {
public:
    CTime();

    unsigned char m_hour;
    unsigned char m_minute;
    unsigned char m_second;
    short m_milliseconds;
};

struct CTimeZone {
    signed char m_offset[4];
};

class CDateTime {
public:
    CDateTime();
    ~CDateTime();
    void date(CDate &date) const __asm__("FUN_0832afb8");
    void time(CTime &time) const __asm__("FUN_0832aa88");

private:
    int m_data[2];
};

int decodeTimeStamp(const CSmsTimeStamp &stamp, CDateTime &time, CTimeZone &zone) __asm__("FUN_08f77a34");

static inline int statusRank(int status)
{
    int rank;
    switch (status) {
    case 1:
        rank = 0;
        break;
    case 2:
        rank = 1;
        break;
    case 4:
        rank = 2;
        break;
    case 3:
        rank = 3;
        break;
    default:
        rank = 4;
        break;
    }
    return rank;
}

int CSmsPresentationController::compare(const CSmsEntry &first, const CSmsEntry &second)
{
    int result = 0;
    int firstRank = statusRank(first.m_status);
    int secondRank = statusRank(second.m_status);
    if (firstRank < secondRank)
        result = 1;
    else if (firstRank > secondRank)
        result = -1;
    else if (first.m_time.m_year < second.m_time.m_year)
        result = -1;
    else if (first.m_time.m_year > second.m_time.m_year)
        result = 1;
    else if (first.m_time.m_month < second.m_time.m_month)
        result = -1;
    else if (first.m_time.m_month > second.m_time.m_month)
        result = 1;
    else if (first.m_time.m_day < second.m_time.m_day)
        result = -1;
    else if (first.m_time.m_day > second.m_time.m_day)
        result = 1;
    else if (first.m_time.m_hour < second.m_time.m_hour)
        result = -1;
    else if (first.m_time.m_hour > second.m_time.m_hour)
        result = 1;
    else if (first.m_time.m_minute < second.m_time.m_minute)
        result = -1;
    else if (first.m_time.m_minute > second.m_time.m_minute)
        result = 1;
    else if (first.m_time.m_second < second.m_time.m_second)
        result = -1;
    else if (first.m_time.m_second > second.m_time.m_second)
        result = 1;
    else if ((unsigned)first.m_index > (unsigned)second.m_index)
        result = 1;
    else if ((unsigned)first.m_index < (unsigned)second.m_index)
        result = -1;
    return result;
}

void CSmsPresentationController::convertTime(CSmsTimeStamp stamp, CSmsTime &converted)
{
    CTimeZone zone;
    CDateTime dateTime;
    CDate date;
    CTime time;
    decodeTimeStamp(stamp, dateTime, zone);
    dateTime.date(date);
    dateTime.time(time);
    converted.m_year = date.m_year;
    converted.m_month = date.m_month;
    converted.m_day = date.m_day;
    converted.m_hour = time.m_hour;
    converted.m_minute = time.m_minute;
    converted.m_second = time.m_second;
}

CSmsEntry CSmsPresentationController::decode(const CSmsObject &object)
{
    CHBTrace trace(&traceDecode);
    CSmsEntry entry;
    CSmsPdu pdu(m_submit);
    CSmsDataCoding coding;
    pdu.decode(object.m_status, object.m_number);
    {
        CSmsTimeStamp time;
        if (pdu.submitTime(time) == 0) {
            trace.info(sTimestampValid);
            convertTime(time, entry.m_time);
        } else {
            trace.info(sNoValidTimstampResetTo0);
            entry.m_time.m_year = 0;
            entry.m_time.m_month = 0;
            entry.m_time.m_day = 0;
            entry.m_time.m_hour = 0;
            entry.m_time.m_minute = 0;
            entry.m_time.m_second = 0;
        }
    }
    entry.m_index = object.m_index;
    switch (object.m_status) {
    case 1:
        entry.m_status = 2;
        break;
    case 0:
        entry.m_status = 1;
        break;
    case 3:
        entry.m_status = 3;
        break;
    case 2:
        entry.m_status = 4;
        break;
    default:
        trace.error(sUnkownState);
        entry.m_status = 0;
        break;
    }
    entry.m_type = 0;
    entry.m_reference = 0;
    entry.m_partCount = 0;
    entry.m_part = 0;
    int type;
    pdu.type(type);
    if (type == 3)
        entry.m_type = 5;
    if (type == 5) {
        CSmsAddress address;
        pdu.destination(address);
        entry.m_number = address.text();
    }
    if (type == 3) {
        CSmsAddress address;
        pdu.recipient(address);
        entry.m_number = address.text();
    }
    if (type == 1) {
        CSmsAddress address;
        pdu.originator(address);
        entry.m_number = address.text();
    }
    if (type == 1 && (entry.m_status == 3 || entry.m_status == 4))
        trace.warning(sDeliverMsgHasASentState);
    if (type == 5 && (entry.m_status == 1 || entry.m_status == 2))
        trace.warning(sSubmitMsgHasAReadState);
    CSmsConcatHeader8 header;
    CSmsConcatHeader16 longHeader;
    if (entry.m_type == 0) {
        if (pdu.concatHeader(header) == 0) {
            trace.info(sCon8);
            entry.m_reference = header.m_reference;
            entry.m_partCount = header.m_partCount;
            entry.m_part = header.m_part;
            entry.m_type = 3;
        }
    }
    if (entry.m_type == 0) {
        if (pdu.concatHeader(longHeader) == 0) {
            trace.info(sCon16);
            entry.m_reference = longHeader.m_reference;
            entry.m_partCount = longHeader.m_partCount;
            entry.m_part = longHeader.m_part;
            entry.m_type = 3;
        }
    }
    if (entry.m_type == 0) {
        pdu.dataCoding(coding);
        if (coding.isBinary())
            entry.m_type = 1;
    }
    if (entry.m_type == 3) {
        pdu.dataCoding(coding);
        if (coding.isBinary())
            entry.m_type = 4;
    }
    switch (entry.m_type) {
    case 0:
        trace.info(sTextMsgIndexStateMti, entry.m_index, entry.m_status, type);
        break;
    case 5:
        trace.info(sStatusReportMsgIndexStateMti, entry.m_index, entry.m_status, type);
        break;
    case 3:
        trace.info(sConcatTextIndexReferenceConIndexNrMsgs, entry.m_index, entry.m_reference,
                   entry.m_part, entry.m_partCount);
        break;
    case 1:
        trace.info(sBinaryMsgIndexStateMti, entry.m_index, entry.m_status, type);
        break;
    case 4:
        trace.info(sConcatBinaryIndexReferenceConIndexNrMsgs, entry.m_index,
                   entry.m_reference, entry.m_part, entry.m_partCount);
        break;
    default:
        trace.info(sUnkownTypeIndex, entry.m_index);
        break;
    }
    return entry;
}
