/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin-memset */
/* asmtree-syms: _ZN16CTmcSiriusDriverC1EP18CTmcAmericanTablesi=0x08269250 _ZTV16CTmcSiriusDriver=0x09430268 _Znwj=0x0807e738 memset=0x0804b7cc memcpy=0x08049910 */
#pragma interface
#include "CTmcCountrySelection.h"
#include "CTmcSiriusDriver.h"
#include "tmcLogic.h"
#include "tmcSystem.h"
#include "tmcTrace.h"

struct STmcSiriusSource {
    unsigned char m_country;
    unsigned char m_table;
    unsigned char m_stream;
    unsigned char m_copy[3];
    int m_time;
    int m_kind;
};

class CTmcSiriusStore {
public:
    void clear() __asm__("FUN_0826f0bc");
};

extern CTmcSiriusDriver *tmcSiriusDriver __asm__("d_09c9a27c");
extern int tmcSiriusMaximum __asm__("d_09a32c10");
extern const char textSameFid[] __asm__("s_09430da0");
extern const char textNewFid[] __asm__("s_09430d8c");
extern const char textConfigState[] __asm__("s_094302c4");
extern const char textNoMask[] __asm__("s_09430300");
extern const char nameReception[] __asm__("s_09430324");
extern const char nameConfig[] __asm__("s_0943032c");
extern const char nameDataChannel[] __asm__("s_09430338");
extern const char nameMappingResult[] __asm__("s_09430348");
extern const char nameMaskResult[] __asm__("s_09430360");
extern const char nameGenericResult[] __asm__("s_09430374");
extern const char nameRateResult[] __asm__("s_0943038c");
extern const char nameData[] __asm__("s_094303a4");
extern const char nameMappingStart[] __asm__("s_094303ac");
extern const char nameMaskStart[] __asm__("s_094303c4");
extern const char nameGenericStart[] __asm__("s_094303d8");
extern const char nameRateStart[] __asm__("s_094303f0");
extern const char nameUnknown[] __asm__("s_09430404");
extern const char textNoSelectionChannel[] __asm__("s_094305d8");
extern const char textMaskAt[] __asm__("s_0943061c");
extern const char textMaskFid[] __asm__("s_0943063c");
extern const char textMask[] __asm__("s_09430668");
extern const char textDumpTitle[] __asm__("s_094307fc");
extern const char textDumpTime[] __asm__("s_09430828");
extern const char textDumpCalls[] __asm__("s_09430834");
extern const char textDumpState[] __asm__("s_09430844");
extern const char textDumpSpeedFlow[] __asm__("s_09430858");
extern const char textDumpReception[] __asm__("s_09430868");
extern const char textDumpChannel[] __asm__("s_09430880");
extern const char textDumpConfiguration[] __asm__("s_09430894");
extern const char textDumpAvailable[] __asm__("s_094308ac");
extern const char textDumpBits[] __asm__("s_094308c4");
extern const char textDumpMask[] __asm__("s_094308dc");
extern const char textDumpFilter[] __asm__("s_094308f4");
extern const char textDumpFid[] __asm__("s_0943090c");
extern const char textDumpEnd[] __asm__("s_09430918");
extern const char textSendFailed[] __asm__("s_09430944");
extern const char textSent[] __asm__("s_09430964");
extern const char textOutNotReady[] __asm__("s_09430978");
extern const char textInNotReady[] __asm__("s_094309b4");
extern const char textNotifyFailed[] __asm__("s_094309f0");
extern const char textSendRate[] __asm__("s_09430a3c");
extern const char textRateNoMask[] __asm__("s_09430a74");
extern const char textSendMask[] __asm__("s_09430ab0");
extern const char textMaskNotAvailable[] __asm__("s_09430ac0");
extern const char textSendMapping[] __asm__("s_09430aec");
extern const char textUnknownControl[] __asm__("s_09430d24");
extern const char textNoSelection[] __asm__("s_09430d44");
extern const char textUnknownSelection[] __asm__("s_09430d68");
extern const char textMappingReceived[] __asm__("s_09430e50");
extern const char textWrongUsi[] __asm__("s_09430e74");
extern const char textInit[] __asm__("s_09430e9c");
extern const char textRestart[] __asm__("s_09430eb0");
extern const char textMaximum[] __asm__("s_09430f24");
extern const char textGenericResult[] __asm__("s_09430f3c");
extern const char textWrongRequest[] __asm__("s_09430f60");

extern "C" void *memset(void *destination, int value, unsigned size);
extern "C" void *memcpy(void *destination, const void *source, unsigned size);
void *operator new(unsigned size) throw();
int navPrint(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
CTmcAmericanTables *tmcAmericanTables() __asm__("FUN_082617f4");
int tmcChannel(int kind, int country, int stream, int table, int first, int second) __asm__("FUN_08252e44");
int tmcAddSource(const STmcSiriusSource *source) __asm__("FUN_08260c4c");
int tmcFrequency(int time) __asm__("FUN_08256c90");
void tmcReloadTables() __asm__("FUN_0825f810");
CTmcSdtpQueue *tmcSdtpOut() __asm__("FUN_081fc148");
CTmcSdtpQueue *tmcSdtpIn() __asm__("FUN_081fc134");
void tmcSdtpReceived() __asm__("FUN_0826ab6c");
CTmcSiriusStore *tmcSiriusStore() __asm__("FUN_0826f088");
const char *tmcSiriusStateName(int state) __asm__("FUN_08269b58");
const char *tmcSdtpName(int id) __asm__("FUN_082693a0");
CTmcSiriusDriver *tmcCreateSiriusDriver(unsigned capabilities) __asm__("FUN_08269150");

CTmcSiriusDriver *tmcCreateSiriusDriver(unsigned capabilities)
{
    if (((capabilities >> 6) & 1) && !tmcSiriusDriver)
        tmcSiriusDriver = new CTmcSiriusDriver(tmcAmericanTables(), 1);
    return tmcSiriusDriver;
}

CTmcSiriusDriver::CTmcSiriusDriver(CTmcAmericanTables *tables, int isSpeedFlow)
    : m_out(0), m_in(0), m_isSpeedFlow(isSpeedFlow), m_receptionState(0), m_channelConfig(0), m_configurationId(0), m_isMaskAvailable(0),
      m_bits(0), m_tables(tables), m_selectTime(0), m_112(0), m_state(0), m_needsSelection(0), m_needsRate(0), m_mappingTime(0), m_fid(0),
      m_notifications(0), m_stateCalls(0), m_dumpTime(0), m_calls(0), m_resetTime(0), m_isReceiving(1)
{
    memset(m_mask, 0, sizeof(m_mask));
    memset(&m_selection, 0, sizeof(m_selection));
}

void CTmcSiriusDriver::configState(const STmcSdtpMessage *message)
{
    int before = m_channelConfig;
    m_channelConfig = message->m_config.m_channelConfig;
    m_configurationId = message->m_config.m_configurationId;
    navTrace(&tmcInfo, textConfigState, m_channelConfig, m_configurationId);
    int isOff = m_channelConfig == 0;
    if (isBoth(before != 0, isOff)) {
        navTrace(&tmcInfo, textNoMask);
        m_needsSelection = 0;
        m_isMaskAvailable = 0;
        m_isReceiving = 0;
    } else if (isBoth(m_channelConfig != 0, before == 0)) {
        navTrace(&tmcInfo, textNoMask);
        m_needsSelection = 1;
        m_isMaskAvailable = 0;
        m_isReceiving = 0;
    }
}

const char *tmcSdtpName(int id)
{
    switch (id) {
    case 5051:
        return nameReception;
    case 5052:
        return nameConfig;
    case 5049:
        return nameDataChannel;
    case 5054:
        return nameMappingResult;
    case 5056:
        return nameMaskResult;
    case 5058:
        return nameGenericResult;
    case 5060:
        return nameRateResult;
    case 5061:
        return nameData;
    case 5053:
        return nameMappingStart;
    case 5055:
        return nameMaskStart;
    case 5057:
        return nameGenericStart;
    case 5059:
        return nameRateStart;
    default:
        return nameUnknown;
    }
}

int CTmcSiriusDriver::selectStream(unsigned stream)
{
    unsigned index = 31 - (stream >> 3);
    unsigned char bit = 1 << (stream & 7);
    if ((bit & m_mask[index]) && !(bit & m_selection.m_filter[index])) {
        m_selection.m_filter[index] |= bit;
        return 1;
    }
    return 0;
}

int CTmcSiriusDriver::selectTable(int country, int table, int time)
{
    if ((unsigned)(table - 1) <= 30) {
        if (m_selection.m_count > 2)
            return 0;
        unsigned count = 0;
        unsigned char streams[2] = { 0, 0 };
        if (selectStream(table + 192))
            streams[count++] = 56;
        if (m_isSpeedFlow && selectStream(table + 224))
            streams[count++] = 55;
        for (unsigned i = 0; i < count; i++) {
            STmcSiriusSource source;
            memset(&source, 0, sizeof(source));
            source.m_country = country;
            source.m_table = table;
            source.m_stream = streams[i];
            memcpy(source.m_copy, &source, sizeof(source.m_copy));
            source.m_time = time;
            source.m_kind = 64;
            if (tmcAddSource(&source) > 0) {
                int frequency = tmcFrequency(source.m_time);
                int channel = tmcChannel(64, source.m_country, source.m_stream, source.m_table, frequency, 0);
                if (channel <= 0)
                    navTrace(&tmcWarning, textNoSelectionChannel, channel);
            }
        }
        if (count) {
            m_selection.m_count++;
            return 1;
        }
    }
    return 0;
}

int CTmcSiriusDriver::selectTable(const STmcSiriusTable *table)
{
    int country = table->m_country;
    if (country == 255)
        country = m_tables->country(table->m_table);
    if (isEither(country == 1, country == 12) || country == 15)
        return selectTable(country, table->m_table, table->m_time);
    return 0;
}

int CTmcSiriusDriver::hasMask()
{
    for (unsigned i = 0; i < sizeof(m_mask); i++) {
        if (m_mask[i]) {
            navTrace(&tmcNotice, textMaskAt, i);
            return 1;
        }
    }
    return 0;
}

void CTmcSiriusDriver::traceMask(const void *mask, int bits, unsigned fid, const char *name)
{
    char text[256];
    if (fid)
        navPrint(text, sizeof(text), textMaskFid, name, fid, bits);
    else
        navPrint(text, sizeof(text), textMask, name, bits);
    tmcTraceHex(text, 0, mask, 32);
}

void CTmcSiriusDriver::dump(int time)
{
    char text[256];
    navTrace(&tmcInfo, textDumpTitle);
    navTrace(&tmcInfo, textDumpTime, time);
    navTrace(&tmcInfo, textDumpCalls, m_calls);
    navTrace(&tmcInfo, textDumpState, tmcSiriusStateName(m_state));
    navTrace(&tmcInfo, textDumpSpeedFlow, m_isSpeedFlow);
    navTrace(&tmcInfo, textDumpReception, m_receptionState);
    navTrace(&tmcInfo, textDumpChannel, m_channelConfig);
    navTrace(&tmcInfo, textDumpConfiguration, m_configurationId);
    navTrace(&tmcInfo, textDumpAvailable, m_isMaskAvailable);
    navTrace(&tmcInfo, textDumpBits, m_bits);
    navPrint(text, sizeof(text), textDumpMask);
    tmcTraceHex(text, 0, m_mask, sizeof(m_mask));
    navPrint(text, sizeof(text), textDumpFilter);
    tmcTraceHex(text, 0, m_selection.m_filter, sizeof(m_selection.m_filter));
    navTrace(&tmcInfo, textDumpFid, m_fid);
    navTrace(&tmcInfo, textDumpEnd);
}

int CTmcSiriusDriver::send(const STmcSdtpMessage *message, int isTraced)
{
    int result = m_out->store(message, sizeof(*message));
    if (result < 0)
        navTrace(&tmcWarning, textSendFailed, tmcSdtpName(message->m_id));
    else if (isTraced)
        navTrace(&tmcInfo, textSent, tmcSdtpName(message->m_id));
    return result;
}

int CTmcSiriusDriver::sendNotification()
{
    STmcSdtpMessage message;
    memset(&message, 0, sizeof(message));
    message.m_0 = 0;
    message.m_id = 5049;
    message.m_isRequested = 1;
    return send(&message, 1) == 0;
}

int CTmcSiriusDriver::open()
{
    m_out = tmcSdtpOut();
    m_in = tmcSdtpIn();
    if (!m_out || !m_out->isReady()) {
        navTrace(&tmcInfo, textOutNotReady);
        return 0;
    }
    if (!m_in || !m_in->isReady()) {
        navTrace(&tmcInfo, textInNotReady);
        return 0;
    }
    if (m_in)
        m_in->m_callback = tmcSdtpReceived;
    if (!sendNotification()) {
        navTrace(&tmcInfo, textNotifyFailed);
        return 0;
    }
    return 1;
}

int CTmcSiriusDriver::sendRate()
{
    if (m_isMaskAvailable == 1) {
        STmcSdtpMessage message;
        message.m_0 = 0;
        message.m_id = 5059;
        message.m_rate.m_fid = m_fid;
        message.m_rate.m_count = 255;
        message.m_rate.m_time = 660;
        if (!send(&message, 0)) {
            navTrace(&tmcInfo, textSendRate, message.m_rate.m_fid, message.m_rate.m_count, message.m_rate.m_time);
            return 1;
        }
    } else {
        navTrace(&tmcInfo, textRateNoMask);
    }
    return 0;
}

int CTmcSiriusDriver::sendMask()
{
    int result = 0;
    if (m_isMaskAvailable == 1) {
        STmcSdtpMessage message;
        memset(&message, 0, sizeof(message));
        message.m_0 = 0;
        message.m_id = 5055;
        message.m_filter.m_fid = m_fid;
        message.m_filter.m_bits = m_bits;
        for (int i = 0; i < 32; i++)
            message.m_filter.m_mask[i] = m_selection.m_filter[i];
        traceMask(message.m_filter.m_mask, m_bits, m_fid, textSendMask);
        result = 6000;
        if (send(&message, 0) >= 0)
            result = 0;
    } else {
        navTrace(&tmcInfo, textMaskNotAvailable, m_isMaskAvailable);
    }
    return result;
}

int CTmcSiriusDriver::powerDown(int wait)
{
    if (m_isMaskAvailable == 1) {
        memset(&m_selection, 0, sizeof(m_selection));
        if (sendMask())
            return 0;
    }
    return 1;
}

void CTmcSiriusDriver::sendServiceMapping()
{
    navTrace(&tmcInfo, textSendMapping);
    STmcSdtpMessage message;
    memset(&message, 0, sizeof(message));
    message.m_0 = 0;
    message.m_id = 5053;
    message.m_rate.m_fid = 252;
    send(&message, 1);
}

void CTmcSiriusDriver::poll()
{
    if (m_selectTime && navTime() - m_selectTime >= 0)
        m_needsSelection = 1;
    checkMapping();
    if (m_needsRate && m_state == 1)
        handle(5, 0);
    if (m_needsSelection && m_state == 1)
        handle(7, 0);
    handle(8, 0);
}

int CTmcSiriusDriver::control(int command, void *)
{
    poll();
    switch (command) {
    case 0:
        return tmcConfig->m_locationTableOverlay == 2;
    case 1:
        return 0;
    case 2:
        return m_isMaskAvailable ? 2 : 1;
    case 3:
        return 1;
    case 4:
        return -1;
    default:
        navTrace(&tmcInfo, textUnknownControl);
        return -2;
    }
}

int CTmcSiriusDriver::select(int command, void *parameter)
{
    int result = -1;
    switch (command) {
    case 0:
        result = 0;
        break;
    case 1:
        result = m_state == 1;
        break;
    case 2:
        memset(&m_selection, 0, sizeof(m_selection));
        result = 0;
        break;
    case 3:
        result = 0;
        if (parameter) {
            result = selectTable((const STmcSiriusTable *)parameter);
            m_needsSelection = 1;
        } else {
            navTrace(&tmcProblem, textNoSelection);
        }
        break;
    case 4:
        result = 0;
        break;
    default:
        navTrace(&tmcProblem, textUnknownSelection, command);
        break;
    }
    poll();
    return result;
}

void CTmcSiriusDriver::dataChannel(const STmcSdtpMessage *message)
{
    unsigned fid = message->m_rate.m_fid;
    if (fid == 0) {
        m_fid = fid;
        handle(9, 0);
        return;
    }
    unsigned before = m_fid;
    if (before != fid) {
        m_fid = message->m_rate.m_fid;
        navTrace(&tmcInfo, textNewFid, fid);
        handle(1, 0);
    } else {
        navTrace(&tmcInfo, textSameFid, before);
        if (m_state == 2)
            handle(1, 0);
    }
}

void CTmcSiriusDriver::serviceMapping(const STmcSdtpMessage *message)
{
    if (isEither(message->m_filter.m_fid == 252, message->m_filter.m_fid == 0)) {
        m_bits = message->m_filter.m_bits;
        memcpy(m_mask, message->m_filter.m_mask, sizeof(m_mask));
        traceMask(message->m_filter.m_mask, message->m_filter.m_bits, 0, textMappingReceived);
        if (m_bits) {
            m_isMaskAvailable = 1;
            if (hasMask())
                m_isReceiving = 1;
            else
                m_isReceiving = 0;
            tmcReloadTables();
        } else {
            m_isReceiving = 0;
            m_isMaskAvailable = 0;
        }
    } else {
        navTrace(&tmcInfo, textWrongUsi, message->m_filter.m_fid);
    }
    handle(3, 0);
}

int CTmcSiriusDriver::init(int restarted)
{
    navTrace(&tmcInfo, textInit);
    m_isReceiving = 1;
    if (restarted) {
        tmcSiriusStore()->clear();
        navTrace(&tmcInfo, textRestart);
        m_receptionState = 0;
        m_channelConfig = 0;
        m_configurationId = 0;
        m_isMaskAvailable = 0;
        m_bits = 0;
        m_selectTime = 0;
        m_112 = 0;
        m_state = 0;
        m_needsSelection = 0;
        m_needsRate = 0;
        m_mappingTime = 0;
        m_fid = 0;
        m_notifications = 0;
        m_stateCalls = 0;
        m_dumpTime = 0;
        m_calls = 0;
        m_resetTime = 0;
    }
    return handle(0, 0);
}

int CTmcSiriusDriver::work(int events)
{
    int result = 0;
    events &= ~0x3000;
    int count = pending();
    if (count > tmcSiriusMaximum) {
        tmcSiriusMaximum = count;
        navTrace(&tmcInfo, textMaximum, count);
    }
    unsigned rounds = 0;
    while (count > 0) {
        STmcSdtpMessage *message = next();
        rounds++;
        count--;
        if (!message)
            break;
        int id = message->m_id;
        switch (id) {
        case 5051:
            receptionState(message);
            break;
        case 5052:
            configState(message);
            break;
        case 5054:
            serviceMapping(message);
            break;
        case 5056:
            maskResult(message);
            break;
        case 5058:
            navTrace(&tmcDebug, textGenericResult);
            break;
        case 5060:
            rateResult(message);
            break;
        case 5061:
            data(message);
            break;
        case 5050:
            dataChannel(message);
            break;
        default:
            navTrace(&tmcWarning, textWrongRequest, id, tmcSdtpName(id));
            break;
        }
        if (release() < 0)
            break;
        if (isBoth((events & 0x2aaaa) != 0, rounds > 3))
            break;
    }
    poll();
    count = pending();
    if (count > 8)
        result = 0x2000;
    else if (count > 0)
        result = 0x1000;
    return result;
}
