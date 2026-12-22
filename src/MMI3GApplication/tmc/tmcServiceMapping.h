#ifndef TMCSERVICEMAPPING_H
#define TMCSERVICEMAPPING_H

#include "CTmcCarResolver.h"

struct STmcMappingIterator {
    int m_position;
};

int tmcFirstMapping(STmcMappingIterator *iterator, STmcServiceMapping *mapping) __asm__("FUN_08256b5c");
int tmcNextMapping(STmcMappingIterator *iterator, STmcServiceMapping *mapping) __asm__("FUN_08256b10");
int tmcStoreMapping(const STmcServiceMapping *mapping) __asm__("FUN_08257584");
int tmcSearchMapping(int country, int table, int service, STmcServiceMapping *mapping, int *toCountry, int *toTable) __asm__("FUN_0826d680");
int tmcMapFictiveTable(STmcResolvedKey *key) __asm__("FUN_0826d824");
int tmcEncryptionMode(const char *data, int *mode) __asm__("FUN_0826d8f0");
int tmcServiceIdentifier(const char *data) __asm__("FUN_0826d9a8");
int tmcIsDecodable(const STmcServiceEntry *entry) __asm__("FUN_0826dc8c");
int tmcInvalidate(STmcServiceEntry *entry) __asm__("FUN_0826e26c");

#endif
