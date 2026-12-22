/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin-memset */
/* asmtree-syms: _ZN13CTmcRdsDriverC1Ev=0x0826abac _ZTV13CTmcRdsDriver=0x09430f8c _ZN12CTmcRdsQueueC1Ev=0x0826ab90 _ZN15CTmcCarResolverC1Ev=0x0826d3a8 memset=0x0804b7cc memcpy=0x08049910 memcmp=0x0804b44c __movstrSI12_i4=0x0804d180 */
#pragma interface
#include "CTmcRdsDriver.h"
#include "tmcLogic.h"
#include "tmcSystem.h"
#include "tmcTrace.h"

struct STmcSettings {
    int m_0[48];
    int m_level;
};

class CTmcServiceName {
public:
    void station(const STmcRdsStation *station) __asm__("FUN_0826f210");
};

extern const STmcSettings tmcSettings __asm__("d_0987496c");
extern const char nameRds[] __asm__("s_09431014");
extern const char textStatus[] __asm__("s_09431050");
extern const char textMode[] __asm__("s_0943106c");
extern const char textStationKey[] __asm__("s_0943109c");
extern const char textStation[] __asm__("s_094310f0");
extern const char textStationsDone[] __asm__("s_09431134");
extern const char textList[] __asm__("s_09431148");
extern const char textSelect[] __asm__("s_09431164");
extern const char textSelectValid[] __asm__("s_094311ac");
extern const char textStationsStart[] __asm__("s_0943127c");
extern const char textOn[] __asm__("s_094311f4");
extern const char textOff[] __asm__("s_094311f8");
extern const char textSwitch[] __asm__("s_094311fc");
extern const char textTuner[] __asm__("s_09431214");

extern "C" void *memset(void *destination, int value, unsigned size);
extern "C" void *memcpy(void *destination, const void *source, unsigned size);
extern "C" int memcmp(const void *left, const void *right, unsigned size);
int navTraceEnabled(CTmcTraceLevel *level) __asm__("FUN_08e8319c");
void *navRdsChannel() __asm__("FUN_081fc9b4");
char tmcVariantFlags(int variant) __asm__("FUN_0826b0b0");
const char *tmcModeName(int mode) __asm__("FUN_0826acfc");
void tmcRdsReceived() __asm__("FUN_0826b124");
CTmcServiceName *tmcServiceName() __asm__("FUN_0826f1ec");
int tmcHasSource(int kind, int country, int table) __asm__("FUN_082560f0");
char tmcVariant(int variant) __asm__("FUN_0826b0ea");
int tmcSendReport(const STmcRdsReport *report) __asm__("FUN_08258f18");

CTmcRdsDriver::CTmcRdsDriver()
    : m_hasTime(0), m_resolver(0), m_store(0), m_input(0), m_maximum(0), m_fieldTime(0), m_tunerTime(0), m_isTunerOn(0), m_hasField(0),
      m_mode(0), m_reportTime(0)
{
    memset(&m_report, 0, sizeof(m_report));
    m_stationCount = 0;
    m_listState = 0;
    m_isSwitchOn = 0;
    m_tunerState = 0;
    m_statusTime = 0;
    m_level = 0;
    m_used = 0;
    m_listTime = 0;
    m_selection = 0;
    m_service = 0;
    m_code = 0;
    m_isStarting = 1;
    m_startTime = 30000;
    memset(m_stations, 0, sizeof(m_stations));
    memset(m_recent, 0, sizeof(m_recent));
    memset(m_entries, 0, sizeof(m_entries));
}

static inline int isSent(int result)
{
    bool isOk = result >= 0;
    return isOk & 1;
}

void CTmcRdsDriver::report()
{
    int time = navTime();
    STmcRdsReport report;
    memset(&report, 0, sizeof(report));
    report.m_0 = 1;
    report.m_id = 1;
    if (!m_isTunerOn && time - m_tunerTime > 18000)
        report.m_tuner = 0;
    else
        report.m_tuner = m_mode;
    report.m_hasField = m_hasField && time - m_fieldTime < 18000 ? 1 : 0;
    if ((memcmp(&m_report, &report, sizeof(report)) || !m_reportTime || time - m_reportTime > 3000) && isSent(tmcSendReport(&report))) {
        memcpy(&m_report, &report, sizeof(report));
        m_reportTime = time | 1;
    }
}

void CTmcRdsDriver::note(int event)
{
    if (event == 0) {
        m_fieldTime = navTime();
        m_hasField = 1;
    } else if (event == 1) {
        m_mode = 0;
    } else if (event == 2) {
        m_mode = 1;
    } else if (event == 3) {
        m_mode = 2;
    } else if (event == 4) {
        if (m_isTunerOn)
            m_tunerTime = navTime();
        m_isTunerOn = 0;
    } else if (event == 5) {
        m_tunerTime = navTime();
        m_isTunerOn = 1;
    }
}

void CTmcRdsDriver::setData(const STmcDriverData *data)
{
    if (!data->m_base || (data->m_offset & 3) || data->m_offset + sizeof(STmcRdsStore) > data->m_size)
        return;
    STmcRdsStore *store = (STmcRdsStore *)(data->m_base + data->m_offset);
    int isNew = 1;
    if (data->m_fresh || store->m_head != 0x3a8aa8a3 || store->m_tail != (int)0x8a3aa3a8) {
        memset(store, 0, sizeof(*store));
        store->m_head = 0x3a8aa8a3;
        store->m_tail = 0x8a3aa3a8;
        store->m_level = tmcSettings.m_level - 1;
    } else {
        isNew = 0;
    }
    m_store = store;
    openResolver(isNew);
}

CTmcRdsQueue *CTmcRdsDriver::output()
{
    if (!m_output.m_channel) {
        m_output.open(navRdsChannel(), nameRds, 1);
        if (!m_output.m_channel)
            return 0;
    }
    return &m_output;
}

int CTmcRdsDriver::powerDown(int wait)
{
    if (wait) {
        if (m_store) {
            if (m_store->m_level < m_level)
                m_store->m_level = m_level;
        }
        if (requestSwitch(0) < 0)
            return 0;
    }
    return 1;
}

int CTmcRdsDriver::requestStatus()
{
    CTmcRdsQueue *queue = output();
    if (!queue)
        return -1;
    STmcRdsRequest request;
    memset(&request, 0, sizeof(request));
    request.m_0 = 1;
    request.m_id = 5001;
    navTrace(&tmcInfo, textStatus);
    return queue->send(&request, sizeof(request), 10);
}

int CTmcRdsDriver::request(unsigned index, const STmcRdsStation *station, int mode, unsigned char variant, const char *name)
{
    if (index > 3)
        return -1;
    STmcRdsEntry entry;
    memset(&entry, 0, sizeof(entry));
    if (isEither(station == 0, mode == 1)) {
        entry.m_mode = 1;
        entry.m_code = index + 1;
        entry.m_table = 0;
        entry.m_service = 0;
        entry.m_variant = tmcVariantFlags(0);
    } else {
        entry.m_mode = mode;
        entry.m_code = station->m_code;
        entry.m_table = station->m_table;
        entry.m_service = station->m_service;
        entry.m_variant = tmcVariantFlags((signed char)variant);
    }
    int isChanged = 0;
    if (memcmp(&m_entries[index], &entry, sizeof(entry))) {
        m_entries[index] = entry;
        m_entries[index].m_isChanged = 1;
        isChanged = 1;
    }
    if (name)
        navTrace(&tmcInfo, textMode, name, tmcModeName(mode), entry.m_code, isChanged);
    return 0;
}

void CTmcRdsDriver::clearRequests()
{
    for (int i = 0; i < 4; i++)
        request(i, 0, 1, 0, 0);
}

void tmcTraceStations(const STmcRdsStation *stations, unsigned count)
{
    if (!navTraceEnabled(&tmcInfo))
        return;
    for (unsigned i = 0; i < count; i++) {
        const STmcRdsStation *station = &stations[i];
        int isMapped = 0;
        if (tmcCodeCountry(station->m_code) != station->m_key.m_country || station->m_table != station->m_key.m_table
            || station->m_service != station->m_key.m_service)
            isMapped = 1;
        if (isMapped)
            navTrace(&tmcInfo, textStationKey, station->m_isEncrypted, station->m_code, station->m_table, station->m_service, station->m_variant,
                     (station->m_flags >> 3) & 1, (station->m_flags >> 2) & 1, (station->m_flags >> 1) & 1, station->m_flags & 1,
                     station->m_key.m_country, station->m_key.m_table, station->m_key.m_service, station->m_quality);
        else
            navTrace(&tmcInfo, textStation, station->m_isEncrypted, station->m_code, station->m_table, station->m_service, station->m_variant,
                     (station->m_flags >> 3) & 1, (station->m_flags >> 2) & 1, (station->m_flags >> 1) & 1, station->m_flags & 1,
                     station->m_quality);
    }
    navTrace(&tmcInfo, textStationsDone);
}

int CTmcRdsDriver::requestList(int isRetried)
{
    CTmcRdsQueue *queue = output();
    if (queue) {
        STmcRdsRequest request;
        memset(&request, 0, sizeof(request));
        request.m_0 = 1;
        request.m_id = 5000;
        navTrace(&tmcNotice, textList);
        if (queue->send(&request, sizeof(request), 10) >= 0) {
            m_listTime = 0;
            return 1;
        }
    }
    if (isRetried) {
        m_listTime = navTime();
        if (!m_listTime)
            m_listTime = 1;
    } else {
        m_listTime = 0;
    }
    return 0;
}

int CTmcRdsDriver::sendRequests(int isAll)
{
    int result = 0;
    for (int i = 0; i < 4; i++) {
        if (isAll || m_entries[i].m_isChanged) {
            if (sendRequest(i) < 0)
                result--;
        }
    }
    return result;
}

void CTmcRdsDriver::setSwitch(int isOn)
{
    if (m_isSwitchOn != isOn)
        navTrace(&tmcInfo, textSwitch, m_isSwitchOn ? textOn : textOff, isOn ? textOn : textOff);
    m_isSwitchOn = isOn;
}

void CTmcRdsDriver::setTuner(int isOn)
{
    if (m_tunerState != isOn)
        navTrace(&tmcInfo, textTuner, m_tunerState, isOn);
    m_tunerState = isOn;
    if (!isOn)
        note(4);
    else
        note(5);
}

static inline void setKey(STmcServiceKey *key, const STmcRdsStation *station)
{
    key->m_country = tmcCodeCountry(station->m_code);
    key->m_table = station->m_table;
    key->m_service = station->m_service;
}

void CTmcRdsDriver::completeStation(STmcRdsStation *station)
{
    setKey(&station->m_key, station);
    station->m_frequency = 0xffff;
    if (station->m_isEncrypted) {
        if (!m_resolver)
            station->m_isEncrypted = 0;
        else if (!m_resolver->map(tmcServiceKey(station->m_code, station->m_service), (STmcResolvedKey *)&station->m_key))
            station->m_isEncrypted = 0;
    }
}

int CTmcRdsDriver::init(int restarted)
{
    int result = 0;
    m_statusTime = -1;
    m_isSwitchOn = 0;
    m_tunerState = 0;
    m_stationCount = 0;
    m_listState = 0;
    if (m_store)
        m_level = m_store->m_level;
    else
        m_level = tmcSettings.m_level - 1;
    if (m_level < 0)
        m_level = 0;
    if (m_level > 3)
        m_level = 3;
    m_listTime = 0;
    m_selection = 0;
    m_code = 0;
    m_service = 0;
    m_isStarting = 1;
    m_startTime = navTime() + 30000;
    memset(m_recent, 0, sizeof(m_recent));
    STmcRdsInput *queue = input();
    if (!queue || !output()) {
        result = -1;
    } else {
        queue->m_callback = tmcRdsReceived;
        result = 1;
    }
    clearReport();
    if (!m_resolver)
        openResolver(0);
    else if (restarted)
        m_resolver->reset();
    else
        m_resolver->restore();
    clearRequests();
    sendRequests(1);
    return result;
}

int CTmcRdsDriver::sendRequest(unsigned index)
{
    if (index > 3)
        return -1;
    CTmcRdsQueue *queue = output();
    if (!queue)
        return -1;
    STmcRdsRequest request;
    memset(&request, 0, sizeof(request));
    request.m_0 = 1;
    request.m_id = 5006;
    request.m_x = index;
    request.m_y = 0;
    switch (m_entries[index].m_mode) {
    case 1:
        request.m_mask = 1;
        break;
    case 3:
    case 5:
        request.m_mask = 48;
        break;
    case 4:
        request.m_mask = 52;
        break;
    default:
        request.m_mask = 1;
        break;
    }
    request.m_code = m_entries[index].m_code;
    request.m_country = tmcCodeCountry(m_entries[index].m_code);
    request.m_service = m_entries[index].m_service;
    request.m_table = m_entries[index].m_table;
    request.m_variant = m_entries[index].m_variant;
    if (index == 0) {
        STmcRdsStation station;
            station.m_code = m_entries[index].m_code;
            station.m_table = m_entries[index].m_table;
            station.m_service = m_entries[index].m_service;
            station.m_variant = m_entries[index].m_variant;
        completeStation(&station);
        tmcServiceName()->station(&station);
    }
    int result = 0;
    if (m_entries[index].m_isChanged) {
        navTrace(&tmcInfo, textSelect, request.m_x, request.m_y, request.m_mask, request.m_code, request.m_service,
                 request.m_table, request.m_variant);
        result = queue->send(&request, sizeof(request), 10);
        if (result >= 0)
            m_entries[index].m_isChanged = 0;
    } else if ((int)index <= m_level) {
        navTrace(&tmcInfo, textSelectValid, request.m_x, request.m_y, request.m_mask, request.m_code, request.m_service,
                 request.m_table, request.m_variant);
    }
    return result;
}

static inline void startList(CTmcRdsDriver *driver, char state)
{
    driver->m_stationCount = 0;
    driver->m_listState = state;
    driver->m_isStarting = 0;
}

void CTmcRdsDriver::station(const STmcRdsStationMessage *message)
{
    if (message->m_mark.isEmpty()) {
        m_listState = 2;
        m_stationCount = 0;
        navTrace(&tmcInfo, textStationsStart);
        navTrace(&tmcInfo, textStationsDone);
        note(1);
        return;
    }
    if (message->m_mark.isFirst()) {
        startList(this, -1);
        navTrace(&tmcInfo, textStationsStart);
    }
    if (m_stationCount <= 29) {
        m_stations[m_stationCount].m_code = message->m_code;
        m_stations[m_stationCount].m_service = message->m_service;
        m_stations[m_stationCount].m_table = message->m_table;
        m_stations[m_stationCount].m_flags = message->m_flags;
        m_stations[m_stationCount].m_mask = message->m_mask;
        m_stations[m_stationCount].m_quality = message->m_quality;
        m_stations[m_stationCount].m_variant = tmcVariant(message->m_variant);
        m_stations[m_stationCount].m_isEncrypted = message->m_quality != 0;
        completeStation(&m_stations[m_stationCount]);
        m_stationCount++;
        m_listState = -1;
    }
    if (message->m_mark.isLast()) {
        int i = m_stationCount - 1;
        m_listState = 2;
        for (; i >= 0; i--) {
            if (m_stations[i].m_isEncrypted) {
                const STmcServiceKey *key = &m_stations[i].m_key;
                if (tmcHasSource(6, key->m_country, key->m_table) > 0)
                    break;
            }
        }
        if (i >= 0)
            note(2);
        else
            note(1);
        tmcTraceStations(m_stations, m_stationCount);
    }
}
