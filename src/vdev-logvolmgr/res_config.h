#ifndef RES_CONFIG_H
#define RES_CONFIG_H

#include "res_base.h"

int loader_config_nfm_read(const char *path, res_config_nfm_t *config) __asm__("FUN_08044e40");
int res_config_expand_newlines(char *text) __asm__("FUN_08045300");
void res_config_strip_returns(char *text) __asm__("FUN_08045360");
int res_config_free_filedef(res_filedef_config_t *config) __asm__("FUN_080453a0");
int res_config_read_filedef(const char *path, res_filedef_config_t *config) __asm__("FUN_08045400");
int res_config_read_package(const char *path, res_package_config_t *config) __asm__("FUN_08046280");

#endif
