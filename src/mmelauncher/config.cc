/* cflags: -fno-zero-initialized-in-bss -Os -ffunction-sections -fno-exceptions -fno-builtin -fno-strict-aliasing -fno-crossjumping -fno-rerun-cse-after-loop -finline-limit=30 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "config.h"

const int K_MME_EXE = CFG_MME_EXE;
const int K_MME_HDD_PARAMS = CFG_MME_HDD_PARAMS;
const int K_MME_NOHDD_PARAMS = CFG_MME_NOHDD_PARAMS;
const int K_QDB_EXE = CFG_QDB_EXE;
const int K_QDB_HDD_PARAMS = CFG_QDB_HDD_PARAMS;
const int K_QDB_NOHDD_PARAMS = CFG_QDB_NOHDD_PARAMS;
const int K_QDBC_EXE = CFG_QDBC_EXE;
const int K_SCRIPT_PATH = CFG_SCRIPT_PATH;
const int K_HDDMGR_DEVICE = CFG_HDDMGR_DEVICE;
const int K_MME_DB = CFG_MME_DB;
const int K_MME_DB1 = CFG_MME_DB1;
const int K_MME_DB2 = CFG_MME_DB2;
const int K_MME_MEDIA_LINK = CFG_MME_MEDIA_LINK;
const int K_MME_MEDIA_REAL = CFG_MME_MEDIA_REAL;
const int K_CHECK_DB_INTEGRITY = CFG_CHECK_DB_INTEGRITY;
const int K_CHECK_CUSTOM_VERSION = CFG_CHECK_CUSTOM_VERSION;
const int K_CHECK_HDD_AVAILABILITY = CFG_CHECK_HDD_AVAILABILITY;
const int K_ON_DB_VERSION_MISMATCH = CFG_ON_DB_VERSION_MISMATCH;
const int K_DB_RECOVERY_METHOD = CFG_DB_RECOVERY_METHOD;
const int K_DB_CUSTOM_VERSION = CFG_DB_CUSTOM_VERSION;
const int K_HDD_TIMEOUT = CFG_HDD_TIMEOUT;
const int K_DINIT_MEDSTORE_EXE = CFG_DINIT_MEDSTORE_EXE;
const int K_DINIT_MEDSTORE_PARAMS = CFG_DINIT_MEDSTORE_PARAMS;
const int K_REMOUNT_HDD = CFG_REMOUNT_HDD;
const int K_QDB_START_BY_SRVSTARTER = CFG_QDB_START_BY_SRVSTARTER;
const int K_QDB_DB_ON_HDD = CFG_QDB_DB_ON_HDD;
const int K_DINIT_DB1_EXE = CFG_DINIT_DB1_EXE;
const int K_DINIT_DB1_PARAMS = CFG_DINIT_DB1_PARAMS;
const int K_DINIT_DB2_EXE = CFG_DINIT_DB2_EXE;
const int K_DINIT_DB2_PARAMS = CFG_DINIT_DB2_PARAMS;
const int K_MME_MEDIA_DEV = CFG_MME_MEDIA_DEV;
const char *const state_names[] = { state_idle, state_busy, state_done };

void cfg_init(cfg_entry **cfg)
{
    *cfg = (cfg_entry *)malloc(CFG_COUNT * sizeof(cfg_entry));
    if (*cfg == NULL)
        return;
    (*cfg)[CFG_MME_EXE].name = "mme_exe";
    (*cfg)[CFG_MME_HDD_PARAMS].name = "mme_hdd_params";
    (*cfg)[CFG_MME_NOHDD_PARAMS].name = "mme_nohdd_params";
    (*cfg)[CFG_QDB_EXE].name = "qdb_exe";
    (*cfg)[CFG_QDB_HDD_PARAMS].name = "qdb_hdd_params";
    (*cfg)[CFG_QDB_NOHDD_PARAMS].name = "qdb_nohdd_params";
    (*cfg)[CFG_QDBC_EXE].name = "qdbc_exe";
    (*cfg)[CFG_SCRIPT_PATH].name = "script_path";
    (*cfg)[CFG_HDDMGR_DEVICE].name = "hddmgr_device";
    (*cfg)[CFG_MME_DB].name = "mme_db";
    (*cfg)[CFG_MME_DB1].name = "mme_db1";
    (*cfg)[CFG_MME_DB2].name = "mme_db2";
    (*cfg)[CFG_MME_MEDIA_LINK].name = "mme_media_link";
    (*cfg)[CFG_MME_MEDIA_REAL].name = "mme_media_real";
    (*cfg)[CFG_MME_MEDIA_DEV].name = "mme_media_dev";
    (*cfg)[CFG_CHECK_DB_INTEGRITY].name = "check_db_integrity";
    (*cfg)[CFG_CHECK_CUSTOM_VERSION].name = "check_custom_version";
    (*cfg)[CFG_CHECK_HDD_AVAILABILITY].name = "check_hdd_availability";
    (*cfg)[CFG_ON_DB_VERSION_MISMATCH].name = "on_db_version_mismatch";
    (*cfg)[CFG_DB_RECOVERY_METHOD].name = "db_recovery_method";
    (*cfg)[CFG_DB_CUSTOM_VERSION].name = "db_custom_version";
    (*cfg)[CFG_HDD_TIMEOUT].name = "hdd_timeout";
    (*cfg)[CFG_DINIT_MEDSTORE_EXE].name = "dinit_medstore_exe";
    (*cfg)[CFG_DINIT_MEDSTORE_PARAMS].name = "dinit_medstore_params";
    (*cfg)[CFG_DINIT_DB1_EXE].name = "dinit_db1_exe";
    (*cfg)[CFG_DINIT_DB1_PARAMS].name = "dinit_db1_params";
    (*cfg)[CFG_DINIT_DB2_EXE].name = "dinit_db2_exe";
    (*cfg)[CFG_DINIT_DB2_PARAMS].name = "dinit_db2_params";
    (*cfg)[CFG_REMOUNT_HDD].name = "remount_hdd";
    (*cfg)[CFG_QDB_START_BY_SRVSTARTER].name = "qdb_start_by_srvstarter";
    (*cfg)[CFG_QDB_DB_ON_HDD].name = "qdb_db_on_hdd";
    (*cfg)[CFG_MME_EXE].value.i = 0;
    (*cfg)[CFG_MME_HDD_PARAMS].value.i = 0;
    (*cfg)[CFG_MME_NOHDD_PARAMS].value.i = 0;
    (*cfg)[CFG_QDB_EXE].value.i = 0;
    (*cfg)[CFG_QDB_HDD_PARAMS].value.i = 0;
    (*cfg)[CFG_QDB_NOHDD_PARAMS].value.i = 0;
    (*cfg)[CFG_QDBC_EXE].value.i = 0;
    (*cfg)[CFG_SCRIPT_PATH].value.i = 0;
    (*cfg)[CFG_HDDMGR_DEVICE].value.i = 0;
    (*cfg)[CFG_MME_DB].value.i = 0;
    (*cfg)[CFG_MME_DB1].value.i = 0;
    (*cfg)[CFG_MME_DB2].value.i = 0;
    (*cfg)[CFG_MME_MEDIA_LINK].value.i = 0;
    (*cfg)[CFG_MME_MEDIA_REAL].value.i = 0;
    (*cfg)[CFG_MME_MEDIA_DEV].value.i = 0;
    (*cfg)[CFG_CHECK_DB_INTEGRITY].value.i = 0;
    (*cfg)[CFG_CHECK_CUSTOM_VERSION].value.i = 0;
    (*cfg)[CFG_CHECK_HDD_AVAILABILITY].value.i = 0;
    (*cfg)[CFG_QDB_DB_ON_HDD].value.i = 1;
    (*cfg)[CFG_ON_DB_VERSION_MISMATCH].value.i = 1;
    (*cfg)[CFG_DB_RECOVERY_METHOD].value.i = 2;
    (*cfg)[CFG_DB_CUSTOM_VERSION].value.i = 0;
    (*cfg)[CFG_HDD_TIMEOUT].value.i = 10;
    (*cfg)[CFG_DINIT_MEDSTORE_EXE].value.i = 0;
    (*cfg)[CFG_DINIT_MEDSTORE_PARAMS].value.i = 0;
    (*cfg)[CFG_DINIT_DB1_EXE].value.i = 0;
    (*cfg)[CFG_DINIT_DB1_PARAMS].value.i = 0;
    (*cfg)[CFG_DINIT_DB2_EXE].value.i = 0;
    (*cfg)[CFG_DINIT_DB2_PARAMS].value.i = 0;
    (*cfg)[CFG_REMOUNT_HDD].value.i = 0;
    (*cfg)[CFG_QDB_START_BY_SRVSTARTER].value.i = 0;
}

void cfg_print(cfg_entry **cfg)
{
    unsigned i;
    const char *s;

    for (i = 0; i < CFG_COUNT; i++) {
        switch (i) {
        case CFG_MME_EXE:
        case CFG_MME_HDD_PARAMS:
        case CFG_MME_NOHDD_PARAMS:
        case CFG_QDB_EXE:
        case CFG_QDB_HDD_PARAMS:
        case CFG_QDB_NOHDD_PARAMS:
        case CFG_QDBC_EXE:
        case CFG_SCRIPT_PATH:
        case CFG_HDDMGR_DEVICE:
        case CFG_MME_DB:
        case CFG_MME_DB1:
        case CFG_MME_DB2:
        case CFG_MME_MEDIA_LINK:
        case CFG_MME_MEDIA_REAL:
        case CFG_MME_MEDIA_DEV:
        case CFG_DINIT_MEDSTORE_EXE:
        case CFG_DINIT_MEDSTORE_PARAMS:
        case CFG_DINIT_DB1_EXE:
        case CFG_DINIT_DB1_PARAMS:
        case CFG_DINIT_DB2_EXE:
        case CFG_DINIT_DB2_PARAMS:
            printf("%s = %s\n", (*cfg)[i].name, (*cfg)[i].value.s ? (*cfg)[i].value.s : "<null>");
            break;
        case CFG_CHECK_DB_INTEGRITY:
        case CFG_CHECK_CUSTOM_VERSION:
        case CFG_CHECK_HDD_AVAILABILITY:
        case CFG_REMOUNT_HDD:
        case CFG_QDB_START_BY_SRVSTARTER:
        case CFG_QDB_DB_ON_HDD:
            printf("%s = %s\n", (*cfg)[i].name, (*cfg)[i].value.i ? "true" : "false");
            break;
        case CFG_ON_DB_VERSION_MISMATCH:
            switch ((*cfg)[i].value.i) {
            case 1:
                s = "update";
                break;
            case 0:
                s = "invalid";
                break;
            case 2:
                s = "recover";
                break;
            default:
                s = "";
                fprintf(stderr, "Error: unhandled case element!");
                break;
            }
            printf("%s = %s\n", (*cfg)[i].name, s);
            break;
        case CFG_DB_RECOVERY_METHOD:
            switch ((*cfg)[i].value.i) {
            case 1:
                s = "format";
                break;
            case 0:
                s = "invalid";
                break;
            case 2:
                s = "remove";
                break;
            default:
                s = "";
                fprintf(stderr, "Error: unhandled case element!");
                break;
            }
            printf("%s = %s\n", (*cfg)[i].name, s);
            break;
        case CFG_DB_CUSTOM_VERSION:
        case CFG_HDD_TIMEOUT:
            printf("%s = %d\n", (*cfg)[i].name, (*cfg)[i].value.i);
            break;
        }
    }
}

int cfg_read(const char *file, cfg_entry **cfg)
{
    char line[200];
    char key[200];
    char value[200];
    int ret = 1;
    FILE *fp;
    int lineno = 0;
    unsigned i;
    unsigned j;
    bool found;

    if (file == NULL || *cfg == NULL)
        return 0;
    do {
        fp = fopen(file, "r");
    } while (errno == EINTR);
    if (fp == NULL) {
        ret = 0;
        fprintf(stderr, "Could not open config file %s. Error: %s\n", file, strerror(errno));
    } else {
        while (fgets(line, sizeof(line), fp) != NULL) {
            lineno++;
            if (line[0] == '#' || strncmp("\n", line, 1) == 0 || strncmp("\r\n", line, 2) == 0)
                continue;
            found = false;
            if (sscanf(line, "%s = %[^\r\n]+", key, value) == 2) {
                for (i = 0; !found && i < CFG_COUNT; i++) {
                    if (strcmp((*cfg)[i].name, key) == 0) {
                        switch (i) {
                        case CFG_MME_EXE:
                        case CFG_MME_HDD_PARAMS:
                        case CFG_MME_NOHDD_PARAMS:
                        case CFG_QDB_EXE:
                        case CFG_QDB_HDD_PARAMS:
                        case CFG_QDB_NOHDD_PARAMS:
                        case CFG_QDBC_EXE:
                        case CFG_SCRIPT_PATH:
                        case CFG_HDDMGR_DEVICE:
                        case CFG_MME_DB:
                        case CFG_MME_DB1:
                        case CFG_MME_DB2:
                        case CFG_MME_MEDIA_LINK:
                        case CFG_MME_MEDIA_REAL:
                        case CFG_MME_MEDIA_DEV:
                        case CFG_DINIT_MEDSTORE_EXE:
                        case CFG_DINIT_MEDSTORE_PARAMS:
                        case CFG_DINIT_DB1_EXE:
                        case CFG_DINIT_DB1_PARAMS:
                        case CFG_DINIT_DB2_EXE:
                        case CFG_DINIT_DB2_PARAMS:
                            if ((*cfg)[i].value.s != NULL)
                                free((*cfg)[i].value.s);
                            (*cfg)[i].value.s = strdup(value);
                            break;
                        case CFG_CHECK_DB_INTEGRITY:
                        case CFG_CHECK_CUSTOM_VERSION:
                        case CFG_CHECK_HDD_AVAILABILITY:
                        case CFG_REMOUNT_HDD:
                        case CFG_QDB_START_BY_SRVSTARTER:
                        case CFG_QDB_DB_ON_HDD:
                            (*cfg)[i].value.i = 0;
                            if (strcmp("1", value) == 0)
                                (*cfg)[i].value.i = 1;
                            else if (strcmp("0", value) == 0)
                                (*cfg)[i].value.i = 0;
                            else
                                goto bad;
                            break;
                        case CFG_ON_DB_VERSION_MISMATCH:
                            if (strcmp("update", value) == 0)
                                (*cfg)[i].value.i = 1;
                            else if (strcmp("recover", value) == 0)
                                (*cfg)[i].value.i = 2;
                            else
                                goto bad;
                            break;
                        case CFG_DB_RECOVERY_METHOD:
                            if (strcmp("format", value) == 0)
                                (*cfg)[i].value.i = 1;
                            else if (strcmp("remove", value) == 0)
                                (*cfg)[i].value.i = 2;
                            else
                                goto bad;
                            break;
                        case CFG_DB_CUSTOM_VERSION:
                        case CFG_HDD_TIMEOUT:
                            (*cfg)[i].value.i = atoi(value);
                            break;
                        default:
                            ret = 0;
                            fprintf(stderr, "Error: unhandled case element - This is a programming error - fix it!");
                            break;
                        bad:
                            fprintf(stderr, "Warning: Line %d contains a parameter error. Ignored\n-> <%s>\n", lineno, line);
                            break;
                        }
                        found = true;
                    }
                }
                if (!found)
                    fprintf(stderr, "Warning: Line %d contains an unrecognized statement. Ignored\n-> <%s>\n", lineno, line);
            } else {
                if (sscanf(line, "%s =%*[ \t\r\n]+", key) == 1) {
                    for (j = 0; !found && j < CFG_COUNT; j++) {
                        if (strcmp((*cfg)[j].name, key) == 0) {
                            switch (j) {
                            case CFG_MME_EXE:
                            case CFG_MME_HDD_PARAMS:
                            case CFG_MME_NOHDD_PARAMS:
                            case CFG_QDB_EXE:
                            case CFG_QDB_HDD_PARAMS:
                            case CFG_QDB_NOHDD_PARAMS:
                            case CFG_QDBC_EXE:
                            case CFG_SCRIPT_PATH:
                            case CFG_HDDMGR_DEVICE:
                            case CFG_MME_DB:
                            case CFG_MME_DB1:
                            case CFG_MME_DB2:
                            case CFG_MME_MEDIA_LINK:
                            case CFG_MME_MEDIA_REAL:
                            case CFG_MME_MEDIA_DEV:
                            case CFG_DINIT_MEDSTORE_EXE:
                            case CFG_DINIT_MEDSTORE_PARAMS:
                            case CFG_DINIT_DB1_EXE:
                            case CFG_DINIT_DB1_PARAMS:
                            case CFG_DINIT_DB2_EXE:
                            case CFG_DINIT_DB2_PARAMS:
                                if ((*cfg)[j].value.s != NULL) {
                                    free((*cfg)[j].value.s);
                                    (*cfg)[j].value.s = NULL;
                                }
                                break;
                            default:
                                break;
                            }
                            found = true;
                        }
                    }
                }
                if (!found)
                    fprintf(stderr, "Warning: Line %d has an incorrect syntax. Ignored\n-> <%s>\n", lineno, line);
            }
        }
        fclose(fp);
    }
    return ret;
}
