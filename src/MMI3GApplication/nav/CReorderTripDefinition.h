#ifndef CREORDERTRIPDEFINITION_H
#define CREORDERTRIPDEFINITION_H

#pragma interface

#include "CNavCoordinate.h"
#include "CRouteHandle.h"
#include "CScoutInOut.h"

class CGrmMostMsg;

class CReorderOptions {
public:
    enum { eShortestTour = 4, eSend = 16, eToDestination = 128 };

    CReorderOptions(unsigned char options);
    int isSet(int option) const __asm__("FUN_081fe5f4");

private:
    unsigned char m_options;
};

struct SReorderSender {
    int m_id;
    int m_handle;
};

struct SReorderRequest {
    int (*m_callback)(SReorderSender *sender, int type, const char *data, int size);
    SReorderSender m_sender;
    int m_trip;
    int m_count;
    int m_criterion;
    int m_mode;
    int m_filter;
    int m_options;
};

struct SReorderDistance {
    SReorderDistance();

    int m_length;
    int m_time;
    int m_air;
};

struct SReorderEntry {
    SReorderEntry();

    int m_index;
    SReorderDistance m_route;
    SReorderDistance m_destination;
};

class CDestinationTour {
public:
    void init() __asm__("FUN_08ecb414");
    void add(int destination) __asm__("FUN_08ecb4a0");

private:
    int m_data[21];
};

class CReorderTripDefinition : public CScoutInOut {
public:
    CReorderTripDefinition();

    void initEntries() __asm__("FUN_0821a7fa");
    int computeAirDistances(const CReorderOptions &options) __asm__("FUN_0821a838");
    int waitForScout() __asm__("FUN_0821a940");
    int waitForDbm() __asm__("FUN_0821a9f4");
    int computeFullDTI(SReorderDistance *distance) __asm__("FUN_0821ab08");
    int computeFullDTIStartToInterDest(int segment, SReorderDistance *distance) __asm__("FUN_0821acf0");
    int computeFullDTIInterDestToDest(int segment, SReorderDistance *distance) __asm__("FUN_0821ae98");
    void sendDTI(const CReorderOptions &options, const SReorderSender *sender, const SReorderEntry &entry, int count)
        __asm__("FUN_0821af54");
    void calcRealRoadDistance(const CReorderOptions &options, const SReorderSender *sender) __asm__("FUN_0821b020");
    void sortEntries(int first) __asm__("FUN_0821b0fc");
    void sortByRealRoadDistance(const CReorderOptions &options, const SReorderSender *sender) __asm__("FUN_0821b134");
    void sortByAirDistance(const CReorderOptions &options, const SReorderSender *sender) __asm__("FUN_0821b25c");
    void finishTour(int state, int error) __asm__("FUN_0821b308");
    int computeTour(const CReorderOptions &options) __asm__("FUN_0821b350");
    int prepareReorder(const SReorderRequest *request) __asm__("FUN_0821b468");
    void computeReorder(SReorderRequest *request, CGrmMostMsg *message) __asm__("FUN_0821b668");
    void clearCancelFlag() __asm__("FUN_0821a7e4");

private:
    enum { eEntries = 30, eTourFinished = 4 };

    int m_tripNumber;
    STripInfo m_info;
    int m_count;
    int m_allCount;
    SNavPosition m_start;
    int m_startTwid;
    CRouteHandle m_handle;
    SRouteDistance m_remaining;
    SRouteDistance m_offset;
    int m_routeIndex;
    CDestinationTour m_tour;
    int m_tourState;
    int m_tourError;
    int m_isTourFinished;
    SReorderEntry m_entries[eEntries];
    int m_isCancelled;
};

#endif
