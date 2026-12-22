#ifndef CTMCSOURCESELECTION_H
#define CTMCSOURCESELECTION_H

#include "tmcJobs.h"

enum {
    TMC_JOB_SERVICES = 0x13f7,
    TMC_JOB_AVAILABLE_SERVICES = 0x13f8,
    TMC_JOB_SERVICE = 0x13f9,
    TMC_JOB_ACTIVE_SERVICES = 0x13fa,
    TMC_JOB_DRIVER_COMMAND = 0x1404,
    TMC_JOB_SOURCE_LIST = 0x140e
};

enum {
    TMC_SERVICE_TUNER = 2,
    TMC_SERVICE_PAY = 4,
    TMC_SERVICE_SATELLITE = 32,
    TMC_SERVICE_ONLINE = 64
};

typedef struct TmcServiceState {
    int m_type;
    int m_interval;
    int m_value;
    int m_services;
    int m_time;
} TmcServiceState;

typedef struct TmcDriverCommand {
    int m_kind;
    char m_command[256];
} TmcDriverCommand;

typedef struct TmcTextJob {
    int m_request;
    int m_type;
    char m_text[276];
} TmcTextJob;

typedef struct TmcSourceEntry {
    int m_selection;
    int m_source;
    int m_unique;
    unsigned char m_sourceCountry;
    unsigned char m_sourceTable;
    unsigned char m_sourceService;
    unsigned char m_country;
    unsigned char m_table;
    unsigned char m_service;
    unsigned char m_serviceKey;
    unsigned char m_groups;
    unsigned char m_groupValues;
    unsigned char m_reserved;
    unsigned short m_programme;
    int m_data;
} TmcSourceEntry;

typedef struct TmcSourceUpdate {
    unsigned char m_flags;
    int m_selection;
    int m_source;
    unsigned char m_unique;
    unsigned char m_sourceCountry;
    unsigned char m_sourceTable;
    unsigned char m_sourceService;
    unsigned char m_country;
    unsigned char m_table;
    unsigned char m_service;
    char m_parameters[256];
} TmcSourceUpdate;

typedef struct TmcSourceJob {
    int m_request;
    int m_type;
    TmcSourceUpdate m_source;
} TmcSourceJob;

typedef struct TmcSourceSelection {
    TmcServiceState m_available;
    TmcServiceState m_active;
    TmcServiceState m_selected;
    TmcServiceState m_received;
    int m_next;
    TmcJobQueue *m_queue;
} TmcSourceSelection;

void tmcMapServices(TmcSourceSelection *selection, unsigned services, int *value) __asm__("FUN_0825d3dc");
void tmcUpdateServices(TmcSourceSelection *selection, TmcServiceState *state, int time, int services) __asm__("FUN_0825d43c");
void tmcStartServices(TmcSourceSelection *selection, int time, int available, int active, int kind, int services) __asm__("FUN_0825d524");
void tmcInitialiseServices(TmcSourceSelection *selection) __asm__("FUN_0825d5a8");
void tmcRequestServices(TmcSourceSelection *selection, int type, int request, const int *services) __asm__("FUN_0825d614");
void tmcDriverCommand(TmcSourceSelection *selection, int type, int request, TmcDriverCommand *command) __asm__("FUN_0825d6c4");
void tmcParseParameters(TmcSourceSelection *selection, const char *parameters, TmcSourceEntry *entry) __asm__("FUN_0825d778");
int tmcSendSources(TmcSourceSelection *selection, int count) __asm__("FUN_0825d910");
void tmcUpdateSource(TmcSourceSelection *selection, int type, int request, TmcSourceUpdate *update) __asm__("FUN_0825dc04");


#endif
