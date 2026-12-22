#include <devctl.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/neutrino.h>
#include "adjblock.h"
#include "adjinfo.h"
#include "flash.h"
#include "slogcode.h"
#include "util.h"

#define FILE_NAME "dev-adjmanager.c"

typedef struct {
    unsigned accessMode;
    int error;
} adj_start_t;

typedef struct {
    unsigned startaddr;
    unsigned length;
    unsigned accessMode;
    unsigned reserved;
    int error;
} adj_restore_t;

typedef struct {
    char info[128];
    unsigned accessMode;
    int error;
} adj_packet_info_t;

typedef struct {
    char filename[128];
    unsigned param;
    unsigned accessMode;
    int error;
} adj_file_t;

#define DCMD_ADJ_SET_START      __DIOTF(_DCMD_MISC, 1, adj_start_t)
#define DCMD_ADJ_GET_INFO       __DIOTF(_DCMD_MISC, 1, adj_info_t)
#define DCMD_ADJ_RESTORE        __DIOTF(_DCMD_MISC, 1, adj_restore_t)
#define DCMD_ADJ_GET_PACKET     __DIOTF(_DCMD_MISC, 1, adj_packet_info_t)
#define DCMD_ADJ_GET_FILE       __DIOTF(_DCMD_MISC, 1, adj_file_t)
#define DCMD_ADJ_RESTORE_FILE   __DIOTF(_DCMD_MISC, 2, adj_file_t)

int ioDevctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08045700");

static inline void setAccessMode(unsigned *mode, unsigned value)
{
    *mode = value;
    if (value > ACCESS_DIRECT)
        *mode = ACCESS_FFS;
}

static int devAdjRestore(adj_restore_t *info)
{
    unsigned startaddr, length;
    int err;

    if (info == NULL) {
        slogf(SLOG_ERROR, TRACE_ERROR, "%s input parameter info given as null pointer [%s:%d] ", progname,
              FILE_NAME, 604);
        return -1;
    }
    setAccessMode(&accessMode, info->accessMode);
    startaddr = info->startaddr;
    length = info->length;
    if (verbose > 0)
        printf("** DevAdj_Restore: inputs: \n");
    if (verbose > 0)
        printf("                   info->startaddr: 0x%08X \n", info->startaddr);
    if (verbose > 0)
        printf("                   info->length:    0x%08X \n", info->length);
    err = bcRestoreAdjustData((unsigned char *)startaddr, length, 0);
    if (err != 0) {
        if (flashError != 0) {
            info->error = flashError;
            slogf(SLOG_ERROR, TRACE_ERROR, "%s flashio_err in DevAdj_Restore [%s:%d] ", progname, FILE_NAME, 631);
        } else {
            info->error = err;
            slogf(SLOG_ERROR, TRACE_ERROR, "%s DevAdj_Restore failed [%s:%d] ", progname, FILE_NAME, 638);
            return -1;
        }
    }
    if (cacheEnabled == 1) {
        slogf(SLOG_TRACE, TRACE_DEBUG, "%s: update adj data in cache ", progname);
        if (adjustCacheRead(1) != 0) {
            slogf(SLOG_ERROR, TRACE_ERROR, "%s: error: no adjdata found to cache [%s:%d] ", progname, FILE_NAME, 655);
            return -1;
        }
    } else {
        slogf(SLOG_TRACE, TRACE_DEBUG, "%s: adjust cache is switched off [%s:%d] ", progname, FILE_NAME, 663);
    }
    return 0;
}

static int devAdjRestoreFile(adj_file_t *info)
{
    unsigned length, total;
    unsigned char *buf;
    FILE *fp;
    size_t n;
    int err;

    if (info == NULL) {
        slogf(SLOG_ERROR, TRACE_ERROR, "%s input parameter info given as null pointer [%s:%d] ", progname,
              FILE_NAME, 708);
        return -1;
    }
    info->error = 0;
    length = info->param;
    if (verbose > 0)
        printf("** DevAdj_Restore_File inputs: \n");
    if (verbose > 0)
        printf("            info->filename: %s \n", info->filename);
    if (verbose > 0)
        printf("            info->length:    0x%08X \n", info->param);
    setAccessMode(&accessMode, info->accessMode);
    buf = malloc(length);
    if (buf == NULL) {
        info->error = 4;
        slogf(SLOG_ERROR, TRACE_ERROR, "%s DevAdj_RestoreFile: malloc err [%s:%d] ", progname, FILE_NAME, 732);
        return -1;
    }
    if (verbose > 0)
        printf("** DevAdj_GetFile: Open file %s\n", info->filename);
    fp = fopen(info->filename, "r");
    if (fp == NULL) {
        info->error = 3;
        slogf(SLOG_ERROR, TRACE_ERROR, "%s error open... [%s:%d] ", progname, FILE_NAME, 745);
        free(buf);
        return -1;
    }
    if (fseek(fp, 0, SEEK_SET) != 0) {
        info->error = 3;
        slogf(SLOG_ERROR, TRACE_ERROR, "%s error fseek... [%s:%d] ", progname, FILE_NAME, 754);
        free(buf);
        return -1;
    }
    if (fseek(fp, 0, SEEK_CUR) != 0) {
        info->error = 3;
        slogf(SLOG_ERROR, TRACE_ERROR, "%s error fseek... [%s:%d] ", progname, FILE_NAME, 763);
        free(buf);
        return -1;
    }
    total = 0;
    while (!feof(fp) && total < length) {
        n = fread(buf + total, 1, length - total, fp);
        if (ferror(fp)) {
            perror("error reading given file with new adjust data");
            free(buf);
            return -1;
        }
        total += n;
    }
    if (fclose(fp) != 0) {
        info->error = 3;
        slogf(SLOG_ERROR, TRACE_ERROR, "%s error fclose... [%s:%d] ", progname, FILE_NAME, 785);
        free(buf);
        return -1;
    }
    if (total < length) {
        slogf(SLOG_ERROR, TRACE_ERROR, "%s error: adj data file too short... [%s:%d] ", progname, FILE_NAME, 793);
        free(buf);
        return -1;
    }
    err = bcRestoreAdjustData(buf, length, 1);
    info->error = err;
    if (err != 0) {
        if (flashError != 0) {
            info->error = flashError;
            slogf(SLOG_ERROR, TRACE_ERROR, "%s flashio_err in DevAdj_Restore [%s:%d] ", progname, FILE_NAME, 814);
        } else {
            info->error = err;
            slogf(SLOG_ERROR, TRACE_ERROR, "%s DevAdj_Restore failed [%s:%d] ", progname, FILE_NAME, 821);
            free(buf);
            return -1;
        }
    }
    if (cacheEnabled == 1) {
        slogf(SLOG_TRACE, TRACE_DEBUG, "%s: update adj data in cache ", progname);
        if (adjustCacheRead(1) != 0) {
            slogf(SLOG_ERROR, TRACE_ERROR, "%s: error: no adjdata found to cache [%s:%d] ", progname, FILE_NAME, 839);
            free(buf);
            return -1;
        }
    } else {
        slogf(SLOG_TRACE, TRACE_DEBUG, "%s: adjust cache is switched off [%s:%d] ", progname, FILE_NAME, 848);
    }
    free(buf);
    return 0;
}

static int devAdjGetFile(adj_file_t *info)
{
    unsigned flags, start, length, hdrAddr, origFlags, newFlags;
    void *buf;
    FILE *fp;

    if (info == NULL) {
        slogf(SLOG_ERROR, TRACE_ERROR, "%s input parameter info given as null pointer [%s:%d] ", progname,
              FILE_NAME, 891);
        return -1;
    }
    setAccessMode(&accessMode, info->accessMode);
    if (cacheEnabled == 1) {
        slogf(SLOG_TRACE, TRACE_DEBUG, "%s create file from cached adjust data [%s:%d] ", progname, FILE_NAME, 911);
        hdrAddr = cachedInfo.start - 12;
        length = cachedInfo.length;
        if (cachedInfo.error != 0) {
            info->error = 2;
            slogf(SLOG_ERROR, TRACE_ERROR, "%s no adjust data available in cache [%s:%d] ", progname, FILE_NAME, 921);
            return -1;
        }
        flags = 0;
        info->error = 0;
        flags = readLong(cache);
        if (verbose > 0)
            printf("** DevAdj_GetFile: flags read from actual block 0x%08X\n", flags);
        if (info->param != 1 && (flags & 0x01000000) != 0x01000000) {
            info->error = 1;
            slogf(SLOG_ERROR, TRACE_NOTICE,
                  "%s DevAdj_GetFile: adj data were already copied to file before [%s:%d] ", progname, FILE_NAME, 940);
            return -1;
        }
        if (verbose > 0)
            printf("** DevAdj_GetFile: Open file %s\n", info->filename);
        fp = fopen(info->filename, "wb+");
        if (fp == NULL) {
            info->error = 3;
            slogf(SLOG_ERROR, TRACE_ERROR, "%s error fopen... [%s:%d] ", progname, FILE_NAME, 957);
            return -1;
        }
        if (fseek(fp, 0, SEEK_SET) != 0) {
            info->error = 3;
            slogf(SLOG_ERROR, TRACE_ERROR, "%s error fseek... [%s:%d] ", progname, FILE_NAME, 965);
            return -1;
        }
        if (fseek(fp, 0, SEEK_CUR) != 0) {
            info->error = 3;
            slogf(SLOG_ERROR, TRACE_ERROR, "%s error fseek... [%s:%d] ", progname, FILE_NAME, 973);
            return -1;
        }
        if (fwrite((char *)cache + 12, 1, length, fp) != length) {
            info->error = 3;
            slogf(SLOG_ERROR, TRACE_ERROR, "%s error fwrite... [%s:%d] ", progname, FILE_NAME, 980);
            return -1;
        }
        if (fclose(fp) != 0) {
            info->error = 3;
            slogf(SLOG_ERROR, TRACE_ERROR, "%s error fclose... [%s:%d] ", progname, FILE_NAME, 987);
            return -1;
        }
        origFlags = flags;
        flags &= 0xfeffffff;
        if (verbose > 0)
            printf("** DevAdj_GetFile: actual AdjDataFlags        0x%08X\n", origFlags);
        if (origFlags != flags) {
            newFlags = flags;
            if (verbose > 0)
                printf("** DevAdj_GetFile: AdjDataFlags after change  0x%08X\n", newFlags);
            flags = readLong(&flags);
            slogf(SLOG_TRACE, TRACE_DEBUG, "%s write back adj_flags [%s:%d] ", progname, FILE_NAME, 1005);
            if (flashRawIo(0, FLASH_WRITE, hdrAddr, 4, &flags) != 0) {
                info->error = 3;
                slogf(SLOG_ERROR, TRACE_ERROR, "%s err wr adj hdr flags to flash [%s:%d] ", progname, FILE_NAME, 1013);
                return -1;
            }
            writeLong(cache, newFlags);
        }
        return 0;
    } else {
        flags = 0;
        info->error = 0;
        if (bcGetAdjustInfo(&start, &length) != 0) {
            if (flashError != 0) {
                info->error = flashError;
                slogf(SLOG_ERROR, TRACE_ERROR, "%s flashio_err in DevAdj_GetFile [%s:%d] ", progname, FILE_NAME, 1037);
                return -1;
            } else {
                info->error = 2;
                slogf(SLOG_ERROR, TRACE_ERROR, "%s DevAdj_GetFile: no valid adj data found [%s:%d] ", progname,
                      FILE_NAME, 1043);
                return -1;
            }
        }
        hdrAddr = start - 12;
        if (flashRawIo(0, FLASH_READ, hdrAddr, 4, &flags) != 0) {
            info->error = 3;
            slogf(SLOG_ERROR, TRACE_ERROR, "%s flashrd_err in DevAdj_GetFile [%s:%d] ", progname, FILE_NAME, 1058);
            return -1;
        }
        flags = readLong(&flags);
        if (verbose > 0)
            printf("** DevAdj_GetFile: flags read from actual block 0x%08X\n", flags);
        if (info->param != 1 && (flags & 0x01000000) != 0x01000000) {
            info->error = 1;
            if (verbose > 0)
                printf("** DevAdj_GetFile: adj data were already copied to ffs before \n");
            return 0;
        }
        buf = malloc(length);
        if (buf == NULL) {
            info->error = 4;
            slogf(SLOG_ERROR, TRACE_ERROR, "%s DevAdj_GetFile malloc err [%s:%d] ", progname, FILE_NAME, 1085);
            return -1;
        }
        if (flashRawIo(0, FLASH_READ, start, length, buf) != 0) {
            info->error = 3;
            slogf(SLOG_ERROR, TRACE_ERROR, "%s DevAdj_GetFile flashrd_err [%s:%d] ", progname, FILE_NAME, 1093);
            return -1;
        }
        if (verbose > 0)
            printf("** DevAdj_GetFile: Open file %s\n", info->filename);
        fp = fopen(info->filename, "wb+");
        if (fp == NULL) {
            info->error = 3;
            slogf(SLOG_ERROR, TRACE_ERROR, "%s error fopen... [%s:%d] ", progname, FILE_NAME, 1108);
            return -1;
        }
        if (fseek(fp, 0, SEEK_SET) != 0) {
            info->error = 3;
            slogf(SLOG_ERROR, TRACE_ERROR, "%s error fseek... [%s:%d] ", progname, FILE_NAME, 1116);
            return -1;
        }
        if (fseek(fp, 0, SEEK_CUR) != 0) {
            info->error = 3;
            slogf(SLOG_ERROR, TRACE_ERROR, "%s error fseek... [%s:%d] ", progname, FILE_NAME, 1124);
            return -1;
        }
        if (fwrite(buf, 1, length, fp) != length) {
            info->error = 3;
            slogf(SLOG_ERROR, TRACE_ERROR, "%s error fwrite... [%s:%d] ", progname, FILE_NAME, 1131);
            free(buf);
            return -1;
        }
        free(buf);
        if (fclose(fp) != 0) {
            info->error = 3;
            slogf(SLOG_ERROR, TRACE_ERROR, "%s error fclose... [%s:%d] ", progname, FILE_NAME, 1141);
            return -1;
        }
        if ((flags & 0x01000000) != 0x01000000) {
            if (verbose > 0)
                printf("** DevAdj_GetFile: transfer mode forced was called \n");
            if (verbose > 0)
                printf("                   adjust data copied successful\n");
        } else {
            origFlags = flags;
            if (verbose > 0)
                printf("** DevAdj_GetFile: actual AdjDataFlags        0x%08X\n", flags);
            flags &= 0xfeffffff;
            if (origFlags != flags) {
                if (verbose > 0)
                    printf("** DevAdj_GetFile: AdjDataFlags after change  0x%08X\n", flags);
                flags = readLong(&flags);
                if (flashRawIo(0, FLASH_WRITE, hdrAddr, 4, &flags) != 0) {
                    info->error = 3;
                    slogf(SLOG_ERROR, TRACE_ERROR, "%s err wr adj hdr flags to flash [%s:%d] ", progname, FILE_NAME,
                          1175);
                    return -1;
                }
            }
        }
        return 0;
    }
}

static int devAdjSetStart(adj_start_t *info)
{
    if (info == NULL) {
        slogf(SLOG_ERROR, TRACE_ERROR, "%s input parameter info given as null pointer [%s:%d] ", progname,
              FILE_NAME, 1206);
        return -1;
    }
    setAccessMode(&accessMode, info->accessMode);
    if (verbose > 0)
        printf("** DevAdj_bcSetStart: executing bcSetStart\n");
    info->error = bcSetStart();
    if (info->error != 0) {
        if (flashError != 0) {
            info->error = flashError;
            slogf(SLOG_ERROR, TRACE_ERROR, "%s flashio_err in DevAdj_bcSetStart [%s:%d] ", progname, FILE_NAME, 1228);
        } else {
            slogf(SLOG_ERROR, TRACE_ERROR, "%s change of pattern failed in DevAdj_bcSetStart [%s:%d] ", progname,
                  FILE_NAME, 1233);
        }
        return -1;
    }
    return 0;
}

static int devAdjGetPacketInfo(adj_packet_info_t *info)
{
    if (info == NULL) {
        slogf(SLOG_ERROR, TRACE_ERROR, "%s input parameter info given as null pointer [%s:%d] ", progname,
              FILE_NAME, 1266);
        return -1;
    }
    setAccessMode(&accessMode, info->accessMode);
    info->error = 0;
    if (verbose > 0)
        printf("** DevAdj_GetPacketInfo: executing bcGetPacketInfo\n");
    if (bcGetBiosPacketInfo(info->info) != 0) {
        printf(" error in bcGetBiosPacketInfo [%s:%d]", FILE_NAME, 1283);
        if (flashError != 0) {
            info->error = flashError;
            slogf(SLOG_ERROR, 2, "%s: flashio_err in DevAdj_GetPacketInfo", progname);
            fprintf(stderr, "** DevAdj_bcGetPacketInfo: error with flash_io function \n");
        } else {
            info->error = 5;
            slogf(SLOG_ERROR, 2, "%s: no PacketInfo found in DevAdj_GetPacketInfo", progname);
            fprintf(stderr, "** DevAdj_bcGetPacketInfo: no valid BiosPacketInfo found\n");
        }
        return -1;
    }
    fprintf(stderr, "** DevAdj_GetPacketInfo:\n");
    fprintf(stderr, "      BiosPacketInfo: %s \n", info->info);
    return 0;
}

int ioDevctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
    int status, nbytes;
    void *data;

    if (msg == NULL) {
        slogf(SLOG_ERROR, TRACE_ERROR, "%s input parameter msg given as null pointer [%s:%d] ", progname,
              FILE_NAME, 289);
        return 1;
    }
    if (ctp == NULL) {
        slogf(SLOG_ERROR, TRACE_ERROR, "%s input parameter ctp given as null pointer [%s:%d] ", progname,
              FILE_NAME, 295);
        return 1;
    }
    if ((status = iofunc_devctl_default(ctp, msg, ocb)) != _RESMGR_DEFAULT)
        return status;
    nbytes = 0;
    status = 0;
    data = _DEVCTL_DATA(msg->i);
    switch (msg->i.dcmd) {
    case DCMD_ADJ_GET_INFO:
        devAdjGetInfo(data, 1);
        nbytes = sizeof(adj_info_t);
        break;
    case DCMD_ADJ_RESTORE:
        devAdjRestore(data);
        nbytes = sizeof(adj_restore_t);
        break;
    case DCMD_ADJ_GET_FILE:
        devAdjGetFile(data);
        nbytes = sizeof(adj_file_t);
        break;
    case DCMD_ADJ_RESTORE_FILE:
        devAdjRestoreFile(data);
        nbytes = sizeof(adj_file_t);
        break;
    case DCMD_ADJ_SET_START:
        devAdjSetStart(data);
        nbytes = sizeof(adj_start_t);
        break;
    case DCMD_ADJ_GET_PACKET:
        devAdjGetPacketInfo(data);
        nbytes = sizeof(adj_packet_info_t);
        break;
    default:
        return ENOSYS;
    }
    memset(&msg->o, 0, sizeof(msg->o));
    msg->o.ret_val = status;
    msg->o.nbytes = nbytes;
    SETIOV(ctp->iov, &msg->o, sizeof(msg->o) + nbytes);
    return _RESMGR_NPARTS(1);
}
