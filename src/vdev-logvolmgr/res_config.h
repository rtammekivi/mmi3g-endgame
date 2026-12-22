#ifndef RES_CONFIG_H
#define RES_CONFIG_H

#include "res_base.h"

int res_config_read_nfm(const char *path, res_config_nfm_t *config) __asm__("FUN_08044e40");
int res_config_read_filedef(const char *path, void *config) __asm__("FUN_08045400");
int res_config_read_package(const char *path, res_package_config_t *config) __asm__("FUN_08046280");

#endif
