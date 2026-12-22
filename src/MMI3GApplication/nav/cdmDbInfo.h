#ifndef CDMDBINFO_H
#define CDMDBINFO_H

#include "cdmDriver.h"

struct SCdmDbInfoIterator {
    SCdmFileHandle m_file;
    int m_entry;
    int m_position;
    int m_filtered;
    int m_specific;
    const char *m_pattern;
    const char *m_path;
    int m_flags;
};

int matchDbInfoLine(const char *line, const SCdmDbInfoIterator *iterator, char *text, unsigned int size)
    __asm__("FUN_08e969a0");
const char *skipDbInfoLine(const char *line) __asm__("FUN_08e96aa0");
const char *skipDbInfoWord(const char *text) __asm__("FUN_08e96aca");
const char *skipDbInfoSpaces(const char *text) __asm__("FUN_08e96afa");
int isDbInfoModel(const char *value, SCdmDbInfoIterator *iterator) __asm__("FUN_08e96b2c");
int isDbInfoLanguage(const char *value, SCdmDbInfoIterator *iterator) __asm__("FUN_08e96b68");
int isDbInfoSection(const char *value, SCdmDbInfoIterator *iterator) __asm__("FUN_08e96b9c");
int isDbInfoLabel(const char *value, SCdmDbInfoIterator *iterator) __asm__("FUN_08e96bc4");
int searchDbInfo(const char *begin, const char *end, SCdmDbInfoIterator *iterator, char *text, int size)
    __asm__("FUN_08e96bf0");
int initDbInfoIterator(SCdmDbInfoIterator *iterator, int disc, const char *pattern) __asm__("FUN_08e99c20");
void setDbInfoFlags(SCdmDbInfoIterator *iterator, int flags) __asm__("FUN_08e99cf4");
int getNextDbInfo(SCdmDbInfoIterator *iterator, char *text, int size) __asm__("FUN_08e99d08");

#endif
