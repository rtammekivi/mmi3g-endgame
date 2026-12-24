/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CGRouteEntryListC1Ei=0x0934256c _ZN16CGRouteEntryListD1Ev=0x09341d9c _ZN12CGRouteEntryC1Ev=0x09341df8 _ZN15CGRouteSettingsD1Ev=0x09341474 _ZN19CGRouteTrafficEntryC1Ev=0x09342678 _ZN19CGRouteTrafficEntryC1EP12CGRouteEntry=0x09342318 memcpy=0x08049910 */
extern "C" void *memcpy(void *to, const void *from, unsigned size);
#include "CGRouteData.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceUpdateRouteData __asm__("d_09d8aab4");

void CGRouteData::updateRouteData()
{
    CHBTrace trace(&traceUpdateRouteData);
    if (!m_jobs) {
        hbAssertFailed(1096, s_CGRouteData_cpp);
    } else {
        int i;
        int targets = 0;
        int routes = 0;
        int trails = 0;
        int traffic = 0;
        CGRouteLayers &layers = m_jobs->m_layers;
        int count = layers.count();
        resetDrawn();
        {
            CGRouteEntryList entries(count);
            for (i = 0; i < count; i++) {
                CGRouteTileLayer *layer = toRouteTileLayer(layers.at(i));
                if (layer) {
                    CGRoutePlace place(layer->m_place);
                    if (!findEntry(place, entries)) {
                        CGRouteEntry entry;
                        entry.m_place = place;
                        entry.m_state = layer->m_state;
                        entry.m_id = layer->m_layerId;
                        entry.m_segment = layer->m_id;
                        entry.m_length = layer->m_length;
                        memcpy(entry.m_area, layer->m_area, sizeof entry.m_area);
                        CGRouteEntry *known = findEntry(place, m_entries);
                        if (known && known->m_state == entry.m_state) {
                            entry.m_settings.assign(known->m_settings);
                            entry.m_accessor = known->m_accessor;
                            known->m_isDrawn = 1;
                        }
                        known = findEntry(place, m_guides);
                        if (known && known->m_state == entry.m_state)
                            entry.m_settings.assign(known->m_settings);
                        entries.append(entry);
                        switch (entry.m_length) {
                        case 1:
                        case 3:
                            targets++;
                            break;
                        case 2:
                            routes++;
                            traffic++;
                            break;
                        case 4:
                            targets++;
                            break;
                        case 5:
                            break;
                        case 6:
                            trails++;
                            break;
                        }
                    }
                }
            }
            for (i = 0; i < m_entries.count(); i++) {
                CGRouteEntry &entry = m_entries.at(i);
                if (!entry.m_isDrawn)
                    routeRemoved(entry.m_place, entry.m_state);
            }
            cancelJobs();
            m_entries = entries;
            m_position = CGRoutePlace();
        }
        m_entries.squeeze();
        m_guides.clear();
        removeUnknownPlaces();
        assignWidths();
        m_current = 0;
        m_isPositioned = 0;
        m_active = 0;
        m_targets.reserve(targets);
        m_targets.resize(0, 0);
        m_routes.reserve(routes);
        m_routes.resize(0, 0);
        m_trails.reserve(trails);
        m_trails.resize(0, 0);
        m_traffic.reserve(traffic);
        m_traffic.resize(0, CGRouteTrafficEntry());
        for (i = 0; i < m_entries.count(); i++) {
            CGRouteEntry &entry = m_entries.at(i);
            switch (entry.m_length) {
            case 1:
                m_active = &entry;
                m_targets.append(&entry);
                break;
            case 3:
                m_targets.append(&entry);
                break;
            case 2:
                m_routes.append(&entry);
                m_traffic.append(CGRouteTrafficEntry(&entry));
                break;
            case 4:
            case 5:
                m_targets.append(&entry);
                break;
            case 6:
                m_trails.append(&entry);
                break;
            }
        }
    }
    logRouteData();
}
