/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CTmcFilterListC1Ei=0x081b1c54 _ZN14CTmcFilterListD1Ev=0x081b1b88 _ZN19CTmcSelectionFilterC1Ev=0x08e4a318 _ZN19CTmcSelectionFilterD1Ev=0x08e4a39c _ZN15CTmcStationListC1Ei=0x081b1be4 _ZN15CTmcStationListD1Ev=0x081b1b2c _ZN11CTmcStationC1Ev=0x08e49fb0 _ZN11CTmcStationD1Ev=0x08e4a04c */
#include "CHBTrace.h"
#include "CTMCTunerEventBroker.h"

extern const CHBTraceInfo brokerTrace __asm__("d_09a75db4");
extern const char arraySizeText[] __asm__("s_09409578");
extern const char arrayTooBigText[] __asm__("s_094095a4");

void CTMCTunerEventBroker::processSelectionFilter()
{
    if (m_tuner) {
        CTmcFilterFunction *function = m_tuner->filterFunction();
        int count = function->count();
        if (count) {
            CTmcFilterList filters(count);
            for (int i = 0; i < count; i++) {
                CTmcSelectionFilter filter;
                filter.m_mode = function->mode(i);
                filter.m_identification = function->identification(i);
                filter.m_24 = function->quality(i);
                readFilterData(function->data(i), filter.m_data);
                filters.append(filter);
            }
            updateFilters(filters);
        }
    }
}

void CTMCTunerEventBroker::processStations()
{
    if (m_tuner) {
        CHBTrace trace(&brokerTrace);
        CTmcStationsFunction *function = m_tuner->stationsFunction();
        int capacity = function->capacity();
        int count = function->count();
        if (count > capacity)
            trace.error(arraySizeText, count, capacity);
        if (capacity > 100u)
            trace.error(arrayTooBigText);
        count = 0;
        for (int i = 0; i < capacity; i++) {
            if (!function->identification(i))
                break;
            count++;
        }
        if (count) {
            CTmcStationList stations(count);
            for (int i = 0; i < count; i++) {
                CTmcStation station;
                station.m_selection = function->selection(i);
                station.m_identification = function->identification(i);
                station.m_name = function->name(i);
                station.m_16 = function->number(i);
                station.m_data = function->data(i);
                station.m_quality = function->quality(i);
                stations.append(station);
            }
            updateStations(stations);
        }
    }
}
