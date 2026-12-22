#ifndef CDMFILEHANDLE_H
#define CDMFILEHANDLE_H

#include "cdmDriver.h"

void clearCdmFileHandle(SCdmFileHandle *file, SCdmDriver *driver) __asm__("FUN_08e9936c");
int getCdmHandleType(const SCdmFileHandle *file) __asm__("FUN_08e99398");
int getCdmFileInfo(const SCdmFileHandle *file, int *type, char *name, int size, int *length, int *attributes)
    __asm__("FUN_08e993bc");
int getCdmFileName(const SCdmFileHandle *file, char *name, int size) __asm__("FUN_08e993f8");
int readCdmSectors(const SCdmFileHandle *file, long long offset, void *buffer, int length) __asm__("FUN_08e99490");
int isSameCdmFile(const SCdmFileHandle *first, const SCdmFileHandle *second) __asm__("FUN_08e99528");
int isNavCdRoot(const SCdmFileHandle *file) __asm__("FUN_08e9958c");
int getCdmRoot(SCdmFileHandle *root, int disc) __asm__("FUN_08e8becc");

#endif
