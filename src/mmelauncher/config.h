#ifndef CONFIG_H
#define CONFIG_H

enum cfg_key {
    CFG_MME_EXE,
    CFG_MME_HDD_PARAMS,
    CFG_MME_NOHDD_PARAMS,
    CFG_QDB_EXE,
    CFG_QDB_HDD_PARAMS,
    CFG_QDB_NOHDD_PARAMS,
    CFG_QDBC_EXE,
    CFG_SCRIPT_PATH,
    CFG_HDDMGR_DEVICE,
    CFG_MME_DB,
    CFG_MME_DB1,
    CFG_MME_DB2,
    CFG_MME_MEDIA_LINK,
    CFG_MME_MEDIA_REAL,
    CFG_CHECK_DB_INTEGRITY,
    CFG_CHECK_CUSTOM_VERSION,
    CFG_CHECK_HDD_AVAILABILITY,
    CFG_ON_DB_VERSION_MISMATCH,
    CFG_DB_RECOVERY_METHOD,
    CFG_DB_CUSTOM_VERSION,
    CFG_HDD_TIMEOUT,
    CFG_DINIT_MEDSTORE_EXE,
    CFG_DINIT_MEDSTORE_PARAMS,
    CFG_REMOUNT_HDD,
    CFG_QDB_START_BY_SRVSTARTER,
    CFG_QDB_DB_ON_HDD,
    CFG_DINIT_DB1_EXE,
    CFG_DINIT_DB1_PARAMS,
    CFG_DINIT_DB2_EXE,
    CFG_DINIT_DB2_PARAMS,
    CFG_MME_MEDIA_DEV,
    CFG_COUNT
};

struct cfg_entry {
    const char *name;
    union {
        char *s;
        int i;
    } value;
};

void cfg_init(cfg_entry **cfg);
void cfg_print(cfg_entry **cfg);
int cfg_read(const char *file, cfg_entry **cfg);

#endif
