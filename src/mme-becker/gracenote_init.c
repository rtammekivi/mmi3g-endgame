#include "mmeint.h"

struct gn_config {
    char pad[52];
    char *database_path;
    char use_database_path;
    char pad57[0x8c - 57];
    char *cache_path;
    char use_cache_path;
    char pad91[0xcc - 0x91];
    char *registration_file;
    char use_registration_file;
    char pad_d1[3];
    const char *opt1;
    char use_opt1;
    char pad_d9[3];
    const char *opt2;
    char use_opt2;
};

#define gn_cfg (*(struct gn_config *)0x082281d8)
#define gracenote_enabled (*(char *)0x082281d4)
#define gracenote_keyfile ((char *)0x0822ccb0)
#define gracenote_dbpath ((char *)0x0822d0b4)
#define gracenote_regfile ((char *)0x0822d4b8)

int conf_get_str_from_element(void *e, const char *name, char *buf, int size, const char *def);
int gnconf_initialize_configuration(struct gn_config *cfg);
int gninit_initialize_ecddb(struct gn_config *cfg);
const char *gnerr_get_error_message(int err);
int gracenote_load_classical_config(void *elem);

int gracenote_init(void)
{
    char enabled;
    void *e;
    int rc;

    if (verbose > 1)
        mme_log(5, "gracenote_init", 204, 2, "Initializing MDS 'gracenote'.");
    e = conf_get_element("Database/Synchronization/MDS/gracenote");
    if (e == 0) {
        if (verbose > 0)
            mme_log(3, "gracenote_init", 208, 1, (const char *)0x081f9f44);
        return -1;
    }
    conf_get_bool_from_element_attr(e, (const char *)0x081f9f78, (const char *)0x081f9f7c, &enabled, 0);
    if (!enabled) {
        if (verbose > 0)
            mme_log(5, "gracenote_init", 218, 1, "Gracenote not initialized because it is disabled");
        return 1;
    }
    if (conf_get_str_from_element(e, "keyfile", gracenote_keyfile, 1024, 0) == -1 || gracenote_keyfile[0] == 0)
        return -1;
    if (conf_get_str_from_element(e, "databasepath", gracenote_dbpath, 1024, 0) == -1 || gracenote_dbpath[0] == 0)
        return -1;
    {
        char *path = gracenote_dbpath;
        int n;

        path[strlen(path)] = '/';
        path[1024] = 0;
        strncpy(gracenote_regfile, path, 1024);
        rc = strlen(gracenote_regfile);
        n = 1024 - rc;
        strncat(gracenote_regfile, "reg.xml", n);
    }
    rc = gnconf_initialize_configuration(&gn_cfg);
    if (rc != 0) {
        if (verbose > 0)
            mme_log(3, "gracenote_init", 270, 1, "Unable to initialize Gracenote configuration, %s", gnerr_get_error_message(rc));
        return -1;
    }
    gn_cfg.use_database_path = 1;
    gn_cfg.database_path = gracenote_dbpath;
    gn_cfg.use_registration_file = 1;
    gn_cfg.registration_file = gracenote_regfile;
    gn_cfg.use_cache_path = 1;
    gn_cfg.cache_path = gracenote_dbpath;
    gn_cfg.opt1 = "TRUE";
    gn_cfg.use_opt1 = 1;
    gn_cfg.opt2 = "TRUE";
    gn_cfg.use_opt2 = 1;
    rc = gninit_initialize_ecddb(&gn_cfg);
    if (rc != 0) {
        if (verbose > 0)
            mme_log(3, "gracenote_init", 303, 1, "Unable to initialize Gracenote database, %s", gnerr_get_error_message(rc));
        return -1;
    }
    if (gracenote_load_classical_config(e) == -1)
        return -1;
    gracenote_enabled = 1;
    return 1;
}
