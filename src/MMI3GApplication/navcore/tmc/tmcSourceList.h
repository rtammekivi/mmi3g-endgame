#ifndef TMCSOURCELIST_H
#define TMCSOURCELIST_H

#include "tmcSourceSelection.h"

typedef struct TmcMappingState {
    unsigned char m_state;
    unsigned char m_programme;
    unsigned char m_reserved[3];
} TmcMappingState;

typedef struct TmcSourceMapping {
    unsigned m_mode : 7;
    unsigned m_stale : 1;
    unsigned char m_sourceCountry;
    unsigned char m_sourceTable;
    unsigned char m_sourceService;
    unsigned char m_country;
    unsigned char m_table;
    unsigned char m_service;
    TmcMappingState m_state;
} TmcSourceMapping;

typedef struct TmcService {
    unsigned char m_country;
    unsigned char m_table;
    unsigned char m_service;
} TmcService;

typedef struct TmcSourceCursor {
    TmcSourceEntry m_entry;
    int m_index;
    int m_version;
} TmcSourceCursor;

enum { TMC_MAX_SOURCES = 144, TMC_ANY = 255 };

typedef struct TmcSourceList {
    unsigned m_mappingCount;
    int m_count;
    int m_state;
    int m_version;
    int m_updateIndex;
    int m_changed;
    TmcSourceEntry m_entries[TMC_MAX_SOURCES];
    TmcSourceMapping m_mappings[TMC_MAX_SOURCES];
} TmcSourceList;

int tmcCheckSources(TmcSourceList *list) __asm__("FUN_0825682c");
int tmcNextListMapping(TmcSourceList *list, unsigned *index, TmcSourceMapping *mapping) __asm__("FUN_082565a4");
int tmcFirstListMapping(TmcSourceList *list, unsigned *index, TmcSourceMapping *mapping) __asm__("FUN_082565e0");
int tmcFindMapping(TmcSourceList *list, int country, int table, int service, TmcSourceMapping *mapping) __asm__("FUN_082565f8");
unsigned tmcSelectionOf(TmcSourceList *list, unsigned selection, unsigned sources, int sourceCountry, int sourceTable,
                        int sourceService, int country, int table, int service) __asm__("FUN_082566c8");
void tmcReleaseMappings(TmcSourceList *list) __asm__("FUN_082567e0");
int tmcNextListSource(TmcSourceList *list, TmcSourceCursor *cursor) __asm__("FUN_08256860");
int tmcAddSource(TmcSourceList *list, const TmcSourceEntry *entry) __asm__("FUN_08256930");
int tmcReplaceSource(TmcSourceList *list, const TmcSourceEntry *entry) __asm__("FUN_082569a8");
void tmcClearSources(TmcSourceList *list) __asm__("FUN_08256a74");
int tmcSetSourceData(TmcSourceList *list, int index, int data) __asm__("FUN_08256d48");
int tmcGetSource(TmcSourceList *list, int index, TmcSourceEntry *entry) __asm__("FUN_08256e54");
void tmcDumpSources(TmcSourceList *list, const char *name) __asm__("FUN_08256f7c");
int tmcIsIdentity(TmcSourceList *list, int index) __asm__("FUN_082570b0");
int tmcIsTranslation(TmcSourceList *list, int index) __asm__("FUN_08257110");
int tmcIsTableSearch(TmcSourceList *list, int index) __asm__("FUN_082571e2");
int tmcHasMapping(TmcSourceList *list, int index) __asm__("FUN_0825729c");
void tmcCreateMapping(TmcSourceList *list, int index, TmcSourceMapping *mapping) __asm__("FUN_0825732c");
int tmcReadMappingState(TmcSourceList *list, int index, int *programme, int *state) __asm__("FUN_0825738c");
void tmcMarkMappings(TmcSourceList *list) __asm__("FUN_08257410");
int tmcStoreMapping(TmcSourceList *list, const TmcSourceMapping *mapping, int add) __asm__("FUN_08257458");
int tmcChangeMapping(TmcSourceList *list, const TmcSourceMapping *mapping) __asm__("FUN_08257564");
void tmcRemoveMappings(TmcSourceList *list, int all) __asm__("FUN_082575fc");
int tmcSetMapping(TmcSourceList *list, const TmcSourceMapping *mapping) __asm__("FUN_08257718");
void tmcUpdateMappings(TmcSourceList *list) __asm__("FUN_0825785c");
void tmcCompleteSources(TmcSourceList *list) __asm__("FUN_08257988");
void tmcInstallDefaultSources(TmcSourceList *list, int keep) __asm__("FUN_082579bc");
int tmcEndSourceUpdate(TmcSourceList *list) __asm__("FUN_08257acc");

TmcSourceList *tmcSourceList() __asm__("FUN_08256adc");
int tmcSourceListLocked() __asm__("FUN_08256d10");
int tmcSourceListValid() __asm__("FUN_08256d2c");
int tmcNextSourceMapping(unsigned *index, TmcSourceMapping *mapping) __asm__("FUN_08256b10");
int tmcFirstSourceMapping(unsigned *index, TmcSourceMapping *mapping) __asm__("FUN_08256b5c");
unsigned tmcSelectionOfSource(unsigned selection, unsigned sources, int country, int table, int service,
                           const TmcService *decoder) __asm__("FUN_08256ba8");
int tmcChangeSourceMapping(const TmcSourceMapping *mapping) __asm__("FUN_08257584");
void tmcFormatGroups(const TmcSourceEntry *entry, char *text, unsigned size) __asm__("FUN_08256f08");
int tmcParseGroups(TmcSourceEntry *entry, const char *text) __asm__("FUN_08257c00");

#endif
