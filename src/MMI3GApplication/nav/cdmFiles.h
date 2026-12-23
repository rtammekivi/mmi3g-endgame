#ifndef CDMFILES_H
#define CDMFILES_H

enum ECdmPathType {
    CDM_PATH_INVALID,
    CDM_PATH_DIRECTORY,
    CDM_PATH_FILE
};

int getCdmPathType(const char *path) __asm__("FUN_08e9c300");
int readCdmFile(int file, void *buffer, unsigned int length, long long offset) __asm__("FUN_08e93458");
int readCdmDevice(int file, void *buffer, unsigned int length, int changeTime, long long offset)
    __asm__("FUN_08e8ace0");

#endif
