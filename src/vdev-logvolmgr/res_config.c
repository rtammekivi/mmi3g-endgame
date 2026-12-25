#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <libgen.h>
#include <sys/stat.h>
#include <unistd.h>
#include "lvm.h"
#include "lvm_util.h"
#include "res_config.h"
#include "res_env.h"
#include "tool.h"
#include "tool_crc.h"
#include "tool_scramble.h"

extern const char *res_config_nfm_items[] __asm__("d_0806c724");
extern const char *res_config_filedef_items[] __asm__("d_0806c738");

static int loader_config_nfm_item(const char *item)
{
    unsigned int i;

    if (item == NULL)
        return -1;
    for (i = 0; i < 4; i++) {
        if (strcmp(item, res_config_nfm_items[i]) == 0)
            return i;
    }
    return -1;
}

static void loader_config_nfm_parseline(res_config_nfm_t *config, const char *line)
{
    char *copy;
    char *args[5];
    int i;

    if (config == NULL)
        return;
    if (line == NULL)
        return;
    copy = malloc(strlen(line) + 2);
    if (copy != NULL)
        strcpy(copy, line);
    if (config->lines == 0) {
        strcpy(config->type, copy);
    } else if (config->lines == 1) {
        strcpy(config->name, copy);
    } else if (config->lines != 1 && copy != NULL) {
        lvm_strip(copy);
        args[0] = strtok(copy, "=#");
        for (i = 1; i < 5; i++)
            args[i] = strtok(NULL, "=#");
        if (args[0] != NULL && args[1] != NULL) {
            LVM_TRACE(LVM_LOG_DEBUG, 87, "ldr_confignfm: item %s, arg %s\n", args[0], args[1]);
            switch (loader_config_nfm_item(args[0])) {
            case 0:
                strncpy(config->format, args[1], 0xfe);
                break;
            case 1:
                strncpy(config->pkgpath, args[1], 0xfe);
                lvm_strip_newlines(config->pkgpath);
                break;
            case 2:
                strncpy(config->version, args[1], 0xfe);
                break;
            case 3:
                strncpy(config->userflags, args[1], 0xfe);
                break;
            }
        }
    }
    if (copy != NULL)
        free(copy);
}

int loader_config_nfm_read(const char *path, res_config_nfm_t *config)
{
    int ret = 0;
    char *line;
    FILE *fp;

    if (config == NULL || path == NULL)
        return -12;
    memset(config, 0, sizeof(*config));
    line = calloc(0x100, 1);
    config->lines = 0;
    if (line != NULL) {
        fp = fopen(path, "rt");
        if (fp != NULL) {
            while (!feof(fp)) {
                config->lines++;
                if (tool_assisted_fgets(line, 0xff, fp) != NULL) {
                    loader_config_nfm_parseline(config, line);
                } else {
                    if (!feof(fp)) {
                        LVM_TRACE(LVM_LOG_ERROR, 166, "Could not read line from configuration file %s\n", path);
                        config->format[0] = '\0';
                        ret = -1;
                        break;
                    }
                }
            }
            fclose(fp);
        } else {
            printf("error opening configuration file [%s], errno = %d\n", path, errno);
        }
        free(line);
    } else {
        LVM_TRACE(LVM_LOG_ERROR, 188, "Unable to allocate memory for config reading\n");
    }
    if (ret != 0) {
        LVM_TRACE(LVM_LOG_ERROR, 193, "IO Error while reading the configuration file\n");
        return -18;
    }
    if (lvm_has_parent_ref(config->pkgpath))
        return -10;
    if (config->version[0] == '\0' || config->pkgpath[0] == '\0' || config->name[0] == '\0' ||
        config->format[0] == '\0') {
        printf("Insufficient configuration data found\n");
        return -12;
    }
    return 0;
}

int res_config_expand_newlines(char *text)
{
    int out = 0;
    int len = strlen(text);
    int i;

    for (i = 0; i < len; i++) {
        if (text[i] == '\n') {
            text[out] = '\r';
            out++;
            text[out] = '\n';
        }
        out++;
    }
    text[out] = '\0';
    return out;
}

void res_config_strip_returns(char *text)
{
    int out = 0;
    int len = strlen(text);
    int i;

    for (i = 0; i < len; i++) {
        if (text[i] != '\r') {
            text[out] = text[i];
            out++;
        }
    }
    text[out] = '\0';
}

int res_config_free_filedef(res_filedef_config_t *config)
{
    int i;

    for (i = 0; i < RES_DIGEST_MAX; i++) {
        if (config->digests[i] != NULL)
            free(config->digests[i]);
    }
    return 0;
}

static int loader_filedef_item(const char *item)
{
    unsigned int i;

    for (i = 0; i < 13; i++) {
        if (strcmp(item, res_config_filedef_items[i]) == 0)
            return i;
    }
    return -1;
}

static void loader_filedef_parseline(res_filedef_config_t *config, const char *line)
{
    char *args[15];
    int crc;
    char *copy;
    int size;
    int crc_line = 0;
    int i;

    if (line == NULL)
        return;
    size = (strlen(line) + 4) & ~3;
    copy = calloc(size, 1);
    if (copy != NULL) {
        strcpy(copy, line);
        crc = config->crc;
        tool_crc_update(&crc, (const int *)copy, size);
    }
    if (config != NULL && copy != NULL) {
        lvm_strip(copy);
        args[0] = strtok(copy, "=#");
        for (i = 1; i < 15; i++)
            args[i] = strtok(NULL, "=#");
        if (args[0] != NULL && args[1] == NULL) {
            if (strstr(args[0], "[file]") != NULL)
                config->in_file = -1;
            if (strstr(args[0], "[/file]") != NULL)
                config->in_file = 0;
        }
        if (args[0] != NULL && args[1] != NULL) {
            LVM_TRACE(LVM_LOG_DEBUG, 194, "loader_filedef: item %s, arg %s\n", args[0], args[1]);
            strlwr(args[0]);
            switch (loader_filedef_item(args[0])) {
            case 0:
                if (config->in_file)
                    strncpy(config->target, args[1], 0xfe);
                else
                    strncpy(config->name, args[1], 0xfe);
                break;
            case 3:
                strncpy(config->target, args[1], 0xfe);
                break;
            case 4:
                strncpy(config->description, args[1], 0xfe);
                break;
            case 5:
                strncpy(config->version, args[1], 0xfe);
                break;
            case 6:
                strncpy(config->type, args[1], 0xfe);
                break;
            case 9:
                strncpy(config->check, args[1], 0xfe);
                break;
            case 7:
                config->size = atoll(args[1]);
                break;
            case 12:
                if (args[1] != NULL) {
                    char *auth[5];
                    char auth_delim[2] = ",";

                    auth[0] = strtok(args[1], auth_delim);
                    for (i = 1; i < 5; i++)
                        auth[i] = strtok(NULL, auth_delim);
                    if (auth[1] != NULL)
                        strncpy(config->authentication, auth[1], 0x20);
                    if (auth[0] != NULL)
                        config->auth_size = strtoll(auth[0], NULL, 0);
                }
                break;
            case 10:
                ;
                char delim[2] = ",";
                char *values[20] = { 0 };
                int blocks = 2;
                int first = 3;
                int n;

                config->digest_type = 'u';
                if (config->in_file) {
                    n = 0;
                    values[0] = strtok(args[1], delim);
                    for (i = 1; i < 20; i++)
                        values[i] = strtok(NULL, delim);
                    if (values[0] != NULL) {
                        if (strcmp("qa", values[0]) == 0) {
                            config->digest_type = 'a';
                            blocks = 1;
                            first = 2;
                        }
                        if (strcmp("qb", values[0]) == 0)
                            config->digest_type = 'b';
                        else if (strcmp("qp", values[0]) == 0)
                            config->digest_type = 'p';
                    }
                    if (values[blocks] != NULL)
                        config->digest_blocks = atol(values[blocks]);
                    while (values[first + n] != NULL && n < 10) {
                        config->digests[n] = calloc(0x41, 1);
                        if (config->digests[n] == NULL) {
                            config->digest_type = 'i';
                        } else {
                            strncpy(config->digests[n], values[n + first], 0x40);
                            LVM_TRACE(LVM_LOG_INFO, 334, "loading md5 %d, %s\n", n, config->digests[n]);
                            n++;
                        }
                    }
                    config->ndigests = n;
                }
                break;
            case 11:
                crc_line = 1;
                break;
            }
        }
    }
    if (!crc_line) {
        config->crc = crc;
    } else {
        config->crc_expected = strtoll(args[1], NULL, 16);
        config->has_crc = -1;
        LVM_TRACE(LVM_LOG_NOTICE, 357, "skipping line [%s], CRC\n", line);
    }
    if (copy != NULL)
        free(copy);
}

int loader_filedef_read(const char *path, res_filedef_config_t *config)
{
    char temp[0x400];
    int ret = 0;
    int refused = 0;
    int scrambled;
    const char *name;
    char *line;
    FILE *fp = NULL;
    int len;
    int fd;
    int i;
    int j;

    memset(config, 0, sizeof(*config));
    line = calloc(0x801, 1);
    config->lines = 0;
    if (line != NULL) {
        memset(temp, 0, sizeof(temp));
        scrambled = tool_scramble_check(path);
        if (scrambled == 0) {
            LVM_TRACE(LVM_LOG_ERROR, 396, "Warning: file %s is not scrambled\n", path);
            if (!res_env_test_global(0x100000)) {
                fp = fopen(path, "rt");
            } else {
                LVM_TRACE(LVM_LOG_ERROR, 404, "Refusing to open unscrambled file.\n");
                refused = -1;
            }
        } else if (scrambled == 1) {
            name = basename((char *)path);
            if (name != NULL) {
                mkdir("/tmp/lvm", 0777);
                len = snprintf(temp, 0x3ff, "/tmp/lvm/%s.descram", name);
                if (len == strlen(temp)) {
                    LVM_TRACE(LVM_LOG_ERROR, 424, "Descrambling to %s\n", temp);
                    tool_scramble_file(path, temp, -1, res_env_get_key());
                    fp = fopen(temp, "rt");
                }
            }
        } else {
            LVM_TRACE(LVM_LOG_ERROR, 433, "Error reading configuration file [%s]\n", path);
            ret = -1;
        }
        if (fp != NULL) {
            while (!feof(fp)) {
                config->lines++;
                if (tool_assisted_fgets(line, 0x800, fp) != NULL) {
                    len = strlen(line);
                    res_config_strip_returns(line);
                    res_config_expand_newlines(line);
                    i = 0;
                    j = 0;
                    while (i < len) {
                        do
                            j++;
                        while (j < len);
                        break;
                    }
                    loader_filedef_parseline(config, line);
                } else {
                    if (!feof(fp)) {
                        LVM_TRACE(LVM_LOG_ERROR, 469, "Could not read line from configuration file %s\n", path);
                        config->error = 1;
                        ret = -1;
                        break;
                    }
                }
            }
            fd = fileno(fp);
            if (fd != -1) {
                struct stat st;

                if (fstat(fd, &st) == 0) {
                    if (tool_calc_md5(fd, 0, config->md5, st.st_size) == 0) {
                        LVM_TRACE(LVM_LOG_ERROR, 494, "md5: ");
                        for (i = 0; i < 16; i++)
                            printf("%02x", config->md5[i]);
                        printf("\n");
                    } else {
                        LVM_TRACE(LVM_LOG_ERROR, 503, "error calculating md5\n");
                    }
                }
            }
            fclose(fp);
        }
        if (scrambled == 1)
            unlink(temp);
        free(line);
    }
    if (ret != 0) {
        LVM_TRACE(LVM_LOG_ERROR, 519, "IO Error while reading the configuration file\n");
        return -18;
    }
    if (refused != 0) {
        LVM_TRACE(LVM_LOG_ERROR, 525, "Incompatible file\n");
        return -30;
    }
    if (lvm_has_parent_ref(config->target)) {
        LVM_TRACE(LVM_LOG_ERROR, 531, "Illegal name\n");
        return -10;
    }
    if (lvm_has_parent_ref(config->name)) {
        LVM_TRACE(LVM_LOG_ERROR, 537, "Illegal file name in file definition\n");
        return -10;
    }
    LVM_TRACE(LVM_LOG_ERROR, 541, "CRC of file %s is %08lX\n", path, config->crc);
    if (config->crc != config->crc_expected && config->has_crc) {
        LVM_TRACE(LVM_LOG_ERROR, 551, "CRC mismatch in configuration file %s\n", path);
        return -12;
    }
    if (config->target[0] == '\0' || config->name[0] == '\0' || config->description[0] == '\0' ||
        config->digest_type == 'i' || config->error != 0) {
        res_config_free_filedef(config);
        LVM_TRACE(LVM_LOG_ERROR, 562, "Invalid or broken configuration file (%s)\n", path);
        return -12;
    }
    return 0;
}
