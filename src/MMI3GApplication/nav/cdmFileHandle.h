#ifndef CDMFILEHANDLE_H
#define CDMFILEHANDLE_H

#include "cdmDriver.h"

void clearCdmFileHandle(SCdmFileHandle *file, SCdmDriver *driver) __asm__("FUN_08e9936c");
int getCdmHandleType(const SCdmFileHandle *file) __asm__("FUN_08e99398");
int getCdmFileName(const SCdmFileHandle *file, char *name, int size) __asm__("FUN_08e993f8");
int readCdmSectors(const SCdmFileHandle *file, long long offset, void *buffer, int length) __asm__("FUN_08e99490");

#endif
