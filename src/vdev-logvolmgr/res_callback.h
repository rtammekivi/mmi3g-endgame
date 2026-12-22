#ifndef RES_CALLBACK_H
#define RES_CALLBACK_H

#include "res_object.h"

typedef struct res_cb_create {
    res_object_t *obj;
    const char *name;
} res_cb_create_t;

typedef struct res_cb_change {
    int f00;
    int f04;
    const char *name;
    res_object_t *obj;
} res_cb_change_t;

typedef struct res_cb_recalc {
    res_object_t *obj;
    int f04;
    int type;
    const char *name;
    res_object_t *result;
} res_cb_recalc_t;

typedef struct res_cb_lookup {
    int f00;
    int f04;
    int cmd;
    int type;
    const char *name;
    const char *owner;
    res_object_t *result;
} res_cb_lookup_t;

typedef struct res_callbacks {
    int (*create)(int cmd, int flags, res_cb_create_t *arg);
    int (*destroy)(int cmd, int flags, res_cb_create_t *arg);
    int (*renamed)(int cmd, int flags, res_cb_change_t *arg);
    int (*changing)(int cmd, int flags, res_cb_change_t *arg);
    int (*changed)(int cmd, int flags, res_cb_change_t *arg);
    int (*idle)(void);
    int (*recalc)(res_cb_recalc_t *arg);
    int (*lookup)(res_cb_lookup_t *arg);
} res_callbacks_t;

int res_cb_on_lookup(res_cb_lookup_t *arg) __asm__("FUN_08047de0");
int res_cb_on_recalc_dependencies(res_cb_recalc_t *arg) __asm__("FUN_08047e40");
int res_cb_on_object_create(int cmd, int flags, res_cb_create_t *arg) __asm__("FUN_08047f60");
int res_cb_on_object_destroy(int cmd, int flags, res_cb_create_t *arg) __asm__("FUN_080480a0");
int res_cb_on_object_changing(int cmd, int flags, res_cb_change_t *arg) __asm__("FUN_080480e0");
int res_cb_on_object_renamed(int cmd, int flags, res_cb_change_t *arg) __asm__("FUN_08048100");
int res_cb_on_idle(void) __asm__("FUN_08048200");
int res_cb_on_object_changed(int cmd, int flags, res_cb_change_t *arg) __asm__("FUN_08048220");

#endif
