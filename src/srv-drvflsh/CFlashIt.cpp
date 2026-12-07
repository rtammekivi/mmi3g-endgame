#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <devctl.h>
#include <sys/stat.h>
#include "CFlashIt.h"

struct f3s_arrayinfo
{
    unsigned int reserved;
    unsigned int totalSize;
    unsigned int unitSize;
    unsigned int flags;
};

struct f3s_erase
{
    unsigned int mode;
    unsigned int offset;
    unsigned int size;
};

#define DCMD_F3S_ERASE __DIOT(_DCMD_MEM, 0, struct f3s_erase)
#define DCMD_F3S_ARRAYINFO __DIOTF(_DCMD_MEM, 3, struct f3s_arrayinfo)

static char sBuffer[0x20000];

CFlashIt::CFlashIt()
{
}

CFlashIt::~CFlashIt()
{
}

char *CFlashIt::findOptsAndArgsInString(char *string, char option, int *length)
{
    char *result = 0;
    if (length == 0)
        return 0;
    *length = 0;
    memset(mArgument, 0, sizeof(mArgument));
    mArgument[0] = '-';
    mArgument[1] = option;
    char *p = strstr(string, mArgument);
    if (p != 0) {
        p += 2;
        memset(mArgument, 0, sizeof(mArgument));
        int i = 0;
        *length = 1;
        while (*p != '-' && *p != '\0' && i < 124) {
            if (*p > ' ') {
                mArgument[i] = *p;
                i++;
            }
            p++;
        }
        if (i == 0)
            mArgument[0] = '\0';
        else if (i > 123)
            mArgument[124] = '\0';
        else {
            mArgument[i] = '\0';
            *length = i;
            result = mArgument;
        }
    }
    return result;
}

int CFlashIt::pickOptsAndFlash(char *string)
{
    char spinner[] = "|/-\\";
    struct stat st;
    struct f3s_arrayinfo info;
    struct f3s_erase erase;
    char fileBuffer[128];
    char deviceBuffer[128];
    int length;
    int eraseFirst = 0;
    unsigned int address = 0x35ffffff;
    unsigned int size = 0;
    char *fileName = 0;
    int file = -1;
    int verbose = 0;
    char *device = "/dev/fs0";
    char *arg;

    arg = 0;
    length = 0;
    arg = findOptsAndArgsInString(string, 'a', &length);
    if (length != 0)
        if (arg != 0)
            address = atoh(arg);
    arg = 0;
    length = 0;
    arg = findOptsAndArgsInString(string, 'd', &length);
    if (length != 0)
        eraseFirst = 1;
    arg = 0;
    length = 0;
    arg = findOptsAndArgsInString(string, 'e', &length);
    if (length != 0)
        if (arg != 0)
            size = atoh(arg);
    arg = 0;
    length = 0;
    arg = findOptsAndArgsInString(string, 'f', &length);
    if (length != 0)
        if (arg != 0) {
            strncpy(fileBuffer, arg, length);
            fileBuffer[length] = '\0';
            fileName = fileBuffer;
        }
    arg = 0;
    length = 0;
    arg = findOptsAndArgsInString(string, 'p', &length);
    if (length != 0)
        if (arg != 0) {
            strncpy(deviceBuffer, arg, length);
            fileBuffer[length] = '\0';
            device = deviceBuffer;
        }
    arg = 0;
    length = 0;
    arg = findOptsAndArgsInString(string, 'v', &length);
    if (length != 0)
        verbose = 1;

    if ((fileName != 0 && size != 0) || (fileName == 0 && size == 0))
        return 1;
    if (fileName != 0) {
        file = open(fileName, O_RDONLY);
        if (file < 0)
            return 1;
        if (fstat(file, &st) != 0)
            return 1;
        size = st.st_size;
    }
    int flash = open(device, O_RDWR);
    if (flash < 0)
        return 1;
    int error = devctl(flash, DCMD_F3S_ARRAYINFO, &info, sizeof(info), 0);
    if (error != EOK)
        return 1;
    if (info.unitSize == 0)
        return 1;
    unsigned int end = address + size;
    if (end > info.totalSize) {
        printf("ERROR: Wr/Erase on FlashAddr 0x%X until 0x%X ( > total flashsize)\n", address, end);
        return 1;
    }
    if (address < 0x40000)
        printf("WARNING: Wr/Erase FlashAddr 0x%X (< 0x40000 => IPL could be killed !!)\n", address);
    if (verbose) {
        printf("Flash size: 0x%08x [= %d x 0x%x]\n", info.totalSize, info.totalSize / info.unitSize, info.unitSize);
        printf("Base addr:  0x%08x\n", address);
        printf("File size:  0x%08x (%d)\n", size, size);
        printf("End addr:   0x%08x\n", end);
    }
    if ((fileName != 0 && eraseFirst != 0) || fileName == 0) {
        unsigned int unit = info.unitSize;
        unsigned int start = address / unit * unit;
        if (verbose) {
            printf("%s/pOpt&Flsh: *** erasing:", "srv-drvflash");
            printf("     0x%08X .. 0x%08X [%08X] ", start, end - 1, (end + unit - 1) / unit * unit - 1);
        }
        erase.mode = 0;
        erase.size = unit;
        for (erase.offset = start; erase.offset < end; erase.offset += unit) {
            error = devctl(flash, DCMD_F3S_ERASE, &erase, sizeof(erase), 0);
            if (error != EOK)
                return 1;
            if (verbose)
                printf(".");
            fflush(stdout);
        }
        if (verbose)
            printf("\n");
    }
    if (fileName != 0 && size != 0) {
        if (verbose) {
            printf("%s/pOpt&Flsh: *** programming:", "srv-drvflash");
            printf(" 0x%08X .. 0x%08X            ", address, end - 1);
        }
        if (lseek(flash, address, SEEK_SET) != address)
            return 1;
        do {
            unsigned int chunk = size;
            if (chunk > sizeof(sBuffer))
                chunk = sizeof(sBuffer);
            int bytesRead = read(file, sBuffer, chunk);
            if (bytesRead <= 0)
                return 1;
            size -= bytesRead;
            int written = 0;
            do {
                int bytesWritten = write(flash, sBuffer + written, bytesRead - written);
                if (bytesWritten <= 0)
                    return 1;
                written += bytesWritten;
            } while (written < bytesRead);
            if (verbose)
                printf(".");
            fflush(stdout);
        } while (size != 0);
        if (verbose)
            printf("\n");
    }
    if (close(flash) != 0)
        return 1;
    if (fileName != 0 && file != -1) {
        if (close(file) != 0)
            return 1;
    }
    return 0;
}
