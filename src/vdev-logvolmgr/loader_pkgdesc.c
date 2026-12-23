#include <errno.h>
#include <libgen.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "lvm.h"
#include "lvm_util.h"
#include "res_config.h"
#include "res_env.h"
#include "tool.h"
#include "tool_crc.h"
#include "tool_scramble.h"

extern const char *res_config_package_items[] __asm__("d_0806c774");

static int loader_pkgdesc_item(const char *item)
{
    unsigned int i;

    for (i = 0; i < 16; i++) {
        if (strcmp(item, res_config_package_items[i]) == 0)
            return i;
    }
    return -1;
}

static void loader_pkgdesc_parseline(res_package_config_t *config, const char *line)
{
    char *args[5];
    int crc;
    char *raw = malloc(strlen(line) + 2);
    char *copy;
    char *value;
    int size;
    int off;
    int i;
    int skip = 0;

    raw = malloc(strlen(line) + 2);
    if (line == NULL)
        return;
    size = (strlen(line) + 4) & ~3;
    copy = calloc(size, 1);
    if (copy != NULL) {
        strcpy(copy, line);
        crc = config->crc;
        tool_crc_update(&crc, (const int *)copy, size);
    }
    if (config != NULL && raw != NULL && copy != NULL) {
        lvm_strip(copy);
        if (raw != NULL)
            strcpy(raw, copy);
        args[0] = strtok(copy, "=#");
        for (i = 1; i < 5; i++)
            args[i] = strtok(NULL, "=#");
        if (args[0] != NULL) {
            switch (loader_pkgdesc_item(args[0])) {
            case 9:
                config->in_set++;
                break;
            case 10:
                if (config->in_set > 0)
                    config->in_set--;
                break;
            }
        }
        if (args[0] != NULL && args[1] != NULL) {
            off = args[1] - copy;
            value = raw + off;
            LVM_TRACE(LVM_LOG_DEBUG, 157, "loader_pkgdesc: item %s, arg %s\n", args[0], args[1]);
            if (off > 0) {
                if (strchr(value, ' ') == NULL && strchr(value, '=') == NULL && strchr(value, ',') == NULL)
                    lvm_strip_quotes(args[1]);
                else if (*value == '"')
                    args[1] = value;
            }
            if (config->in_set) {
                switch (loader_pkgdesc_item(args[0])) {
                case 11:
                    config->current_disk = atol(args[1]);
                    break;
                case 12:
                    config->overall_disks = atol(args[1]);
                    break;
                case 13:
                    strncpy(config->next_package, args[1], 0xfe);
                    break;
                case 4:
                    strncpy(config->set_type, args[1], 0xe);
                    break;
                }
            } else {
                switch (loader_pkgdesc_item(args[0])) {
                case 1:
                    strncpy(config->customer, args[1], 0xfe);
                    break;
                case 0:
                    strncpy(config->version, args[1], 0xfe);
                    break;
                case 2:
                    strncpy(config->project, args[1], 0xfe);
                    break;
                case 3:
                    strncpy(config->market, args[1], 0xfe);
                    break;
                case 4:
                    strncpy(config->type, args[1], 0x1f);
                    break;
                case 5:
                    strncpy(config->description, args[1], 0xfe);
                    break;
                case 6:
                    if (config->nfiledefs < RES_PACKAGE_MAX) {
                        strncpy(config->filedefs[config->nfiledefs++], args[1], 0x2f);
                    } else {
                        LVM_TRACE(LVM_LOG_ERROR, 257, "discarding file definition %s, out of memory\n", args[1]);
                    }
                    break;
                case 14:
                    ;
                    char delim[2] = ",";
                    char *values[5];
                    char found;

                    values[0] = strtok(args[1], delim);
                    for (i = 1; i < 5; i++)
                        values[i] = strtok(NULL, delim);
                    if (values[0] != NULL && values[1] != NULL) {
                        found = 0;
                        for (i = 0; i < config->nfiledefs; i++) {
                            if (strcmp(config->filedefs[i], values[0]) == 0) {
                                config->filedef_crcs[i] = strtoll(values[1], NULL, 16);
                                config->has_filedef_crc[i] = -1;
                                found++;
                            }
                        }
                        if (!found)
                            config->error++;
                    }
                    break;
                case 7:
                    strncpy(config->name, args[1], 0xfe);
                    break;
                case 8:
                    strncpy(config->userflags, args[1], 0xfe);
                    break;
                case 15:
                    config->crc_expected = strtoll(args[1], NULL, 16);
                    config->has_crc = -1;
                    skip = 1;
                    break;
                }
            }
        }
    }
    if (!skip) {
        config->crc = crc;
    } else {
        LVM_TRACE(LVM_LOG_NOTICE, 314, "skipping line [%s], CRC\n", line);
    }
    if (copy != NULL)
        free(copy);
    if (raw != NULL)
        free(raw);
}

int loader_pkgdesc_read(const char *path, res_package_config_t *config)
{
    char temp[0x400];
    int refused = 0;
    int scrambled;
    int ret = 0;
    const char *name;
    char *line;
    FILE *fp = NULL;
    int len;
    int fd;
    int i;

    memset(config, 0, sizeof(*config));
    line = calloc(0x100, 1);
    config->lines = 0;
    if (line != NULL) {
        memset(temp, 0, sizeof(temp));
        scrambled = tool_scramble_check(path);
        if (scrambled == 0) {
            LVM_TRACE(LVM_LOG_ERROR, 353, "Warning: file %s is not scrambled\n", path);
            if (!res_env_test_global(0x80000)) {
                fp = fopen(path, "rt");
            } else {
                LVM_TRACE(LVM_LOG_ERROR, 361, "Refusing to open unscrambled file.\n");
                refused = -1;
            }
        } else if (scrambled == 1) {
            name = basename((char *)path);
            if (name != NULL) {
                mkdir("/tmp/lvm", 0777);
                len = snprintf(temp, 0x3ff, "/tmp/lvm/%s.descram", name);
                if (len == strlen(temp)) {
                    LVM_TRACE(LVM_LOG_ERROR, 381, "Descrambling to %s\n", temp);
                    tool_scramble_file(path, temp, -1, res_env_get_key());
                    fp = fopen(temp, "rt");
                }
            }
        } else {
            LVM_TRACE(LVM_LOG_ERROR, 390, "Error reading configuration file [%s]\n", path);
            ret = -1;
        }
        if (fp != NULL) {
            while (!feof(fp)) {
                config->lines++;
                if (tool_assisted_fgets(line, 0xff, fp) != NULL) {
                    res_config_strip_returns(line);
                    res_config_expand_newlines(line);
                    loader_pkgdesc_parseline(config, line);
                } else {
                    if (!feof(fp)) {
                        LVM_TRACE(LVM_LOG_ERROR, 414, "Could not read line from configuration file %s\n", path);
                        config->error = 1;
                        ret = 1;
                        break;
                    }
                }
            }
            fd = fileno(fp);
            if (fd != -1) {
                struct stat st;

                if (fstat(fd, &st) == 0) {
                    if (tool_calc_md5(fd, 0, config->md5, st.st_size) == 0) {
                        LVM_TRACE(LVM_LOG_ERROR, 437, "md5: ");
                        for (i = 0; i < 16; i++)
                            printf("%02x", config->md5[i]);
                        printf("\n");
                    } else {
                        LVM_TRACE(LVM_LOG_ERROR, 446, "error calculating md5\n");
                    }
                }
            }
            fclose(fp);
        }
        if (scrambled == 1)
            unlink(temp);
        free(line);
        if (ret != 0) {
            LVM_TRACE(LVM_LOG_ERROR, 462, "IO Error while reading the configuration file\n");
            return -18;
        }
        if (refused != 0) {
            LVM_TRACE(LVM_LOG_ERROR, 468, "Incompatible file\n");
            return -30;
        }
        if (scrambled == 1)
            config->scrambled++;
    }
    if (lvm_has_parent_ref(config->name)) {
        LVM_TRACE(LVM_LOG_ERROR, 478, "Illegal name\n");
        return -10;
    }
    LVM_TRACE(LVM_LOG_ERROR, 482, "CRC of file %s is %08lX\n", path, config->crc);
    if (config->crc != config->crc_expected && config->has_crc) {
        LVM_TRACE(LVM_LOG_ERROR, 492, "CRC mismatch in configuration file %s\n", path);
        return -12;
    }
    if (config->version[0] == '\0' || config->type[0] == '\0' || config->nfiledefs <= 0 ||
        config->customer[0] == '\0' || config->error != 0)
        return -12;
    return 0;
}
