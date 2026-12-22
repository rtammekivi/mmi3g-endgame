/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec */
#include "CTMCTunerDevController.h"

extern const char ringNotInit[] __asm__("s_09409880");
extern const char ringStoreNotOk[] __asm__("s_0940989c");
extern const char ringStoreFailed[] __asm__("s_094098c4");
extern const char byteFormat[] __asm__("s_094098e8");
extern const char dataSent[] __asm__("s_094098f0");
extern const char settingsSent[] __asm__("s_0940991c");
extern const char switchSent[] __asm__("s_0940992c");
extern const char statusSent[] __asm__("s_09409938");
extern const char filtersTooBig[] __asm__("s_0940996c");
extern const char filterSent[] __asm__("s_09409994");
extern const char stationSent[] __asm__("s_09409a04");
extern const char stationInfoSent[] __asm__("s_09409a2c");

struct CTmcDataMessage {
    unsigned short m_identification;
    unsigned char m_service;
    unsigned char m_locationTable;
    unsigned char m_group;
    unsigned char m_data[5];
};

struct CTmcFilterMessage {
    unsigned char m_index;
    unsigned char m_1;
    unsigned short m_mode;
    unsigned short m_identification;
    unsigned char m_service;
    unsigned char m_messageGeographicalScope;
    unsigned char m_country;
    unsigned char m_locationTable;
    unsigned char m_serviceTable;
};

struct CTmcFiltersMessage {
    int m_count;
    CTmcFilterMessage m_filters[4];
};

struct CTmcStationMessage {
    unsigned char m_flags;
    unsigned char m_selection;
    unsigned short m_identification;
    unsigned char m_service;
    unsigned char m_messageGeographicalScope;
    unsigned char m_alternativeFrequency;
    unsigned char m_locationTable;
    unsigned char m_serviceTable;
    unsigned char m_quality;
};

struct CTmcSendMessage {
    CTmcSendMessage() {}
    CTmcSendMessage(int id)
    {
        m_header.m_sequence = tmcTunerRing.nextSequence();
        m_header.m_id = id;
    }

    CSDTPHeader m_header;
    union {
        unsigned char m_value;
        unsigned short m_settings;
        CTmcDataMessage m_data;
        CTmcFiltersMessage m_filters;
        CTmcStationMessage m_station;
    } m_body;
};

void *setMemory(void *destination, int value, unsigned size) __asm__("FUN_0804b7cc");

void CTMCTunerDevController::storeData(const void *data, int size)
{
    if (!tmcTunerRing.isInit())
        m_logger.warning(2, ringNotInit);
    else if (!tmcTunerRing.isInitAndStoreIsOk(0))
        m_logger.warning(2, ringStoreNotOk);
    else if (tmcTunerRing.store(data, size))
        m_logger.error(2, ringStoreFailed);
}

void CTMCTunerDevController::sendData()
{
    int state = m_proxy->m_dataState;
    const CMostPayload &data = m_proxy->m_data;
    CHBByteReader reader(data);
    if (state != 2)
        return;
    if (data.size() == 0)
        return;
    CTmcSendMessage message(5003);
    reader.read(message.m_body.m_data.m_identification);
    reader.read(message.m_body.m_data.m_service);
    reader.read(message.m_body.m_data.m_locationTable);
    reader.read(message.m_body.m_data.m_group);
    CHBString text;
    for (int i = 0; i < 5; i++) {
        reader.read(message.m_body.m_data.m_data[i]);
        CHBString byte;
        byte.format(byteFormat, message.m_body.m_data.m_data[i]);
        text += byte;
    }
    m_logger.debug(3, dataSent, message.m_body.m_data.m_identification, message.m_body.m_data.m_service,
                   message.m_body.m_data.m_locationTable, message.m_body.m_data.m_group, text.c_str());
    storeData(&message, sizeof(message));
}

void CTMCTunerDevController::sendSettings()
{
    int state = m_proxy->m_settingsState;
    const unsigned short &settings = m_proxy->m_settings;
    if (state == 2) {
        CTmcSendMessage message(5008);
        message.m_body.m_settings = settings;
        m_logger.debug(3, settingsSent, message.m_body.m_settings);
        storeData(&message, sizeof(message));
    }
}

void CTMCTunerDevController::sendSwitch()
{
    int state = m_proxy->m_switchState;
    const int &on = m_proxy->m_switch;
    if (state == 2) {
        CTmcSendMessage message(5004);
        message.m_body.m_value = on;
        m_logger.debug(3, switchSent, message.m_body.m_value);
        storeData(&message, sizeof(message));
    }
}

void CTMCTunerDevController::sendStatus()
{
    int state = m_proxy->m_statusState;
    const int &status = m_proxy->m_status;
    if (state == 2) {
        CTmcSendMessage message(5005);
        message.m_body.m_value = status;
        m_logger.debug(3, statusSent, message.m_body.m_value);
        storeData(&message, sizeof(message));
    }
}

void CTMCTunerDevController::sendSelectionFilters()
{
    int state = m_proxy->m_filtersState;
    const CTmcFilterList &filters = m_proxy->m_filters;
    if (state == 2) {
        CTmcSendMessage message(5007);
        setMemory(&message.m_body, 0, sizeof(message.m_body));
        int count = filters.size();
        if (count > 4) {
            m_logger.warning(2, filtersTooBig, count, 4);
            count = 4;
        }
        message.m_body.m_filters.m_count = count;
        for (int i = 0; i < count; i++) {
            const CTmcSelectionFilter &filter = filters.at(i);
            CTmcFilterMessage &entry = message.m_body.m_filters.m_filters[i];
            entry.m_index = i;
            entry.m_1 = 0;
            unsigned short mode = filter.m_mode;
            entry.m_mode = mode;
            unsigned short identification = filter.m_identification;
            entry.m_identification = identification;
            entry.m_service = filter.m_data.m_service & 0x3f;
            entry.m_messageGeographicalScope = filter.m_data.m_messageGeographicalScope & 0xf;
            entry.m_country = filter.m_data.m_country;
            entry.m_locationTable = filter.m_data.m_locationTable & 0x3f;
            entry.m_serviceTable = filter.m_data.m_serviceTable;
            m_logger.debug(3, filterSent, mode, identification, entry.m_service,
                           entry.m_messageGeographicalScope, entry.m_country, entry.m_locationTable,
                           entry.m_serviceTable);
        }
        storeData(&message, sizeof(message));
    }
}

void CTMCTunerDevController::sendStations()
{
    int state = m_proxy->m_stationsState;
    const CTmcStationList &stations = m_proxy->m_stations;
    if (state == 2) {
        CTmcSendMessage message;
        message.m_header.m_sequence = tmcTunerRing.nextSequence();
        const CTmcStationList *list = &stations;
        message.m_header.m_id = 5002;
        int count = list->size();
        if (count == 0) {
            message.m_body.m_station.m_flags = 4;
            storeData(&message, sizeof(message));
        } else {
            for (int i = 0; i < count; i++) {
                message.m_body.m_station.m_flags = 0;
                if (i == 0)
                    message.m_body.m_station.m_flags = 1;
                if (i == count - 1)
                    message.m_body.m_station.m_flags |= 2;
                const CTmcStation &station = stations.at(i);
                message.m_body.m_station.m_selection = station.m_selection;
                unsigned short identification = station.m_identification;
                message.m_body.m_station.m_identification = identification;
                message.m_body.m_station.m_quality = station.m_quality;
                m_logger.debug(3, stationSent, message.m_body.m_station.m_selection,
                               identification, message.m_body.m_station.m_quality);
                const CMostPayload &data = station.m_data;
                if (data.size() > 4) {
                    message.m_body.m_station.m_service = data.data()[0] & 0x3f;
                    message.m_body.m_station.m_messageGeographicalScope = data.data()[1] & 0xf;
                    message.m_body.m_station.m_alternativeFrequency = data.data()[2] & 1;
                    message.m_body.m_station.m_locationTable = data.data()[4] & 0x3f;
                    message.m_body.m_station.m_serviceTable = data.data()[5];
                    m_logger.debug(3, stationInfoSent, message.m_body.m_station.m_service,
                                   message.m_body.m_station.m_messageGeographicalScope,
                                   message.m_body.m_station.m_alternativeFrequency,
                                   message.m_body.m_station.m_locationTable,
                                   message.m_body.m_station.m_serviceTable);
                }
                storeData(&message, sizeof(message));
            }
        }
    }
}
