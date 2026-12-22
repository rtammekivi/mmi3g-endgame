#ifndef CDMNAVDBMEMORY_H
#define CDMNAVDBMEMORY_H

struct SCdmNavDbFile {
    int m_size;
    int m_attributes;
    const char *m_name;
    unsigned int m_sector : 24;
    unsigned int m_extension : 2;
    unsigned int m_common : 6;
};

int storeNavDb(char **buffer, unsigned int *size, int discs, int *index, const char *fileName) __asm__("FUN_08e95bc4");
int initNavDbs() __asm__("FUN_08e9508c");
int getNavDbDiscs(int index) __asm__("FUN_08e950ac");
void setNavDbDiscs(int index, int discs) __asm__("FUN_08e950d4");
int getNavDbMedium(int index) __asm__("FUN_08e95104");
int getNextNavDbFile(int index, int position) __asm__("FUN_08e9512c");
void setNavDbDiscCount(int disc, int count) __asm__("FUN_08e9515c");
const char *getNavDbHeader(int index) __asm__("FUN_08e9518c");
int getNavDbFile(int index, int position, SCdmNavDbFile *file) __asm__("FUN_08e951e4");
int getNavDbInfoOffset(int index) __asm__("FUN_08e9526c");
int getNavDbFilesOffset(int index) __asm__("FUN_08e952c4");
int compareNavDbFiles(const void *first, const void *second) __asm__("FUN_08e952ec");
int getNavDbFileCount(int index) __asm__("FUN_08e9534c");
int getNavDbInfoSize(int index) __asm__("FUN_08e953a4");
int findNavDbCopy(int index, int *copy) __asm__("FUN_08e954fc");
int copyNavDb(int target, int source) __asm__("FUN_08e9552c");
int getNavDbFileRegion(int index, int position, int *start, int *size) __asm__("FUN_08e95654");
int getNavDbFileAttributes(int index, int position, int *attributes) __asm__("FUN_08e95698");
int getNavDbLabel(int index, char *text, int size) __asm__("FUN_08e956c8");
const char *getNavDbInfo(int index, int *size) __asm__("FUN_08e9570c");
void addNavDbInfo(char **end, char *info, int size, const char *text) __asm__("FUN_08e9578c");
int buildNavDbFileName(const SCdmNavDbFile *file, char *name, int size) __asm__("FUN_08e958a4");
int getNavDbFileText(const SCdmNavDbFile *file, char *name, int size) __asm__("FUN_08e95928");
int getNavDbFileName(int index, int position, char *name, int size) __asm__("FUN_08e95a30");
int searchSkipDb(const char *begin, const char *end, int disc) __asm__("FUN_08e95a80");

#endif
