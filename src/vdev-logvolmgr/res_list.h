#ifndef RES_LIST_H
#define RES_LIST_H

#include "res_object.h"

#define RES_LIST_SIZE 0x400
#define RES_RESULT_MAX 0x80
#define RES_LIST_NEXT(i) (((i) + 1 < RES_LIST_SIZE) ? (i) + 1 : -1)

typedef struct res_list_entry {
    res_object_t *obj;
    int reserved;
} res_list_entry_t;

extern res_list_entry_t res_list[RES_LIST_SIZE] __asm__("d_08070dd8");

typedef struct res_result {
    int max;
    int count;
    struct {
        const char *name;
        res_object_t *obj;
    } entries[RES_RESULT_MAX + 2];
} res_result_t;

int res_list_init(void) __asm__("FUN_08055d00");
void res_list_lock(void) __asm__("FUN_08055e80");
void res_list_lock_keyword(const char *keyword) __asm__("FUN_08055f80");
void res_list_unlock(void) __asm__("FUN_08056060");
const char *res_get_name(res_object_t *obj) __asm__("FUN_08056140");
int res_get_objects_by_specification(const char *name, const char *owner, int type, int state, int locked, res_result_t *result) __asm__("FUN_08056180");
int res_find_resource_by_name(const char *name, const char *owner, int type, int state, int locked, res_object_t **result) __asm__("FUN_08056540");
int res_remove_resource_by_reference(res_object_t *obj) __asm__("FUN_080569a0");
int res_destroy_resource_by_reference(res_object_t *obj) __asm__("FUN_08056c60");
int res_get_rid_of_resource_by_reference(res_object_t *obj) __asm__("FUN_08056d40");
int res_add_resource(res_object_t *obj) __asm__("FUN_08056da0");
int res_recalculate_dependencies(void) __asm__("FUN_08056f80");

#endif
