#include <errno.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include "lvm.h"
#include "res_error.h"
#include "res_list.h"

#define RES_INVALID_NAME "INVALID_RESOURCE_NAME"

extern pthread_t res_list_threads[] __asm__("d_08070124");
extern const char *res_list_keywords[] __asm__("d_08070524");
extern int res_list_depth __asm__("d_08070924");
extern int res_list_initialised __asm__("d_08070928");
extern pthread_mutex_t res_list_mutex __asm__("d_08070dd0");

int res_list_init(void)
{
    pthread_mutexattr_t attr;

    if (res_list_initialised)
        return 0;
    if (pthread_mutexattr_init(&attr) != 0)
        LVM_TRACE(LVM_LOG_ERROR, 25, "error initializing list mutex attributes, err = %s\n", strerror(errno));
    if (pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE) != 0)
        LVM_TRACE(LVM_LOG_ERROR, 30, "error setting mutex type, err = %s\n", strerror(errno));
    if (pthread_mutex_init(&res_list_mutex, &attr) != 0)
        LVM_TRACE(LVM_LOG_ERROR, 35, "error initializing list mutex, err = %s\n", strerror(errno));
    res_list_initialised = 1;
    return 0;
}

void res_list_lock(void)
{
    if (!res_list_initialised)
        res_list_init();
    if (pthread_mutex_trylock(&res_list_mutex) != 0) {
        if (pthread_mutex_lock(&res_list_mutex) != 0)
            LVM_TRACE(LVM_LOG_ERROR, 75, "ERROR AQUIRING LIST MUTEX\n");
    }
    res_list_depth++;
    res_list_keywords[res_list_depth - 1] = "unknown";
}

void res_list_lock_keyword(const char *keyword)
{
    res_list_lock();
    res_list_keywords[res_list_depth - 1] = keyword;
    res_list_threads[res_list_depth - 1] = pthread_self();
}

void res_list_unlock(void)
{
    if (!res_list_initialised)
        res_list_init();
    if (res_list_depth == 0) {
        LVM_TRACE(LVM_LOG_ERROR, 96, "UNBALANCED UNLOCK OF RESOURCE LIST, ABNORMAL END\n");
        exit(-13);
    }
    res_list_keywords[res_list_depth - 1] = "none";
    res_list_threads[res_list_depth - 1] = 0;
    res_list_depth--;
    pthread_mutex_unlock(&res_list_mutex);
}

const char *res_get_name(res_object_t *obj)
{
    if (res_ptr_valid(obj)) {
        const char *name = (const char *)obj->ctl(obj, RES_CTL_GET_NAME, NULL);

        if (!res_ptr_valid(name))
            goto invalid;
        return name;
    }
invalid:
    return RES_INVALID_NAME;
}

int res_get_objects_by_specification(const char *name, const char *owner, int type, int state, int locked, res_result_t *result)
{
    int ret = RES_E_NOT_FOUND;
    int found;
    int i;

    if (result == NULL)
        return RES_E_PARAMETER;
    res_list_lock();
    for (i = 0; i != -1; i = RES_LIST_NEXT(i)) {
        res_object_t *obj;

        if (res_list[i].obj != NULL) {
            const char *match = NULL;

            obj = res_list[i].obj;
            if (obj->ctl(obj, RES_CTL_LOCK, (void *)__FUNCTION__) == 0) {
                found = 1;
                if (name != NULL) {
                    match = res_get_name(obj);
                    if (strstr(match, name) == NULL) {
                        found = 0;
                        ret = RES_E_NOT_FOUND;
                    }
                }
                if (found && res_ptr_valid(owner)) {
                    const char *own;

                    found = 0;
                    own = (const char *)obj->ctl(obj, RES_CTL_GET_OWNER, NULL);
                    if (res_ptr_valid(own)) {
                        if (strcmp(own, owner) == 0)
                            found = 1;
                    }
                }
                if (found) {
                    int current = obj->ctl(obj, RES_CTL_GET_STATE, NULL);

                    if (current != state) {
                        found = 0;
                        ret = RES_E_CONDITION;
                    }
                    if (current == state || state == RES_ANY)
                        found = 1;
                }
                if (found) {
                    if (locked == 0)
                        obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
                    if (result->count >= result->max)
                        break;
                    result->entries[result->count].obj = obj;
                    result->entries[result->count].name = match;
                    result->count++;
                } else {
                    obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
                }
            }
        }
    }
    if (result->count > 0)
        ret = RES_E_NONE;
    res_list_unlock();
    return ret;
}

int res_find_resource_by_name(const char *name, const char *owner, int type, int state, int locked, res_object_t **result)
{
    int ret = RES_E_NOT_FOUND;
    int found = 0;
    int i;

    if (RES_BADOBJ(name)) {
        LVM_TRACE(LVM_LOG_ERROR, 281, "Invalid name passed\n");
        return RES_E_INVALID;
    }
    res_list_lock();
    for (i = 0; i != -1; i = RES_LIST_NEXT(i)) {
        res_object_t *obj;

        if (res_list[i].obj != NULL) {
            obj = res_list[i].obj;
            if (obj->ctl(obj, RES_CTL_LOCK, "fr1") == 0) {
                found = 1;
                if (strcmp(res_get_name(obj), name) != 0) {
                    found = 0;
                    ret = RES_E_NOT_FOUND;
                }
                if (found && res_ptr_valid(owner)) {
                    const char *own;

                    found = 0;
                    own = (const char *)obj->ctl(obj, RES_CTL_GET_OWNER, NULL);
                    if (res_ptr_valid(own)) {
                        if (strcmp(own, owner) == 0)
                            found = 1;
                        else
                            ret = RES_E_NOT_FOUND;
                    }
                }
                if (found) {
                    int current = obj->ctl(obj, RES_CTL_GET_STATE, NULL);

                    if (current != state) {
                        found = 0;
                        ret = RES_E_CONDITION;
                    }
                    if (current == state || state == RES_ANY) {
                        if (res_ptr_valid(result))
                            *result = obj;
                        found = 1;
                    }
                    if (found) {
                        int kind = obj->ctl(obj, RES_CTL_GET_TYPE, NULL);

                        if (kind == type || type == RES_ANY) {
                            if (locked == 0)
                                obj->ctl(obj, RES_CTL_UNLOCK, "frn.1");
                            break;
                        }
                        found = 0;
                    }
                }
                obj->ctl(obj, RES_CTL_UNLOCK, "frn.2");
            }
        }
    }
    if (found)
        ret = RES_E_NONE;
    res_list_unlock();
    return ret;
}

int res_remove_resource_by_reference(res_object_t *obj)
{
    int i;

    res_list_lock();
    for (i = 0; i != -1; i = RES_LIST_NEXT(i)) {
        if (res_list[i].obj != NULL && res_list[i].obj == obj) {
            res_list[i].obj = NULL;
            obj->ctl(obj, RES_CTL_LOCK, (void *)__FUNCTION__);
            LVM_TRACE(LVM_LOG_ERROR, 478, "Resource %s has been removed from the resource collector\n", res_get_name(obj));
            obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
        }
    }
    res_list_unlock();
    return 0;
}

int res_destroy_resource_by_reference(res_object_t *obj)
{
    int ret;

    if (res_ptr_valid(obj)) {
        obj->ctl(obj, RES_CTL_LOCK, (void *)__FUNCTION__);
        if (obj->ctl(obj, RES_CTL_DESTROY, NULL) == 0) {
            if (lvm_loglevel <= LVM_LOG_TRACE) {
                const char *name;

                lvm_log_enter(__FUNCTION__, 533);
                name = (const char *)obj->ctl(obj, RES_CTL_GET_NAME, NULL);
                printf("Resource %s has been successfully destroyed\n", res_ptr_valid(name) ? name : RES_INVALID_NAME);
                fflush(stdout);
            }
            ret = RES_E_NONE;
            goto out;
        }
    }
    ret = RES_E_OBJECT;
out:
    return ret;
}

int res_get_rid_of_resource_by_reference(res_object_t *obj)
{
    if (res_ptr_valid(obj)) {
        obj->ctl(obj, RES_CTL_LOCK, (void *)__FUNCTION__);
        res_remove_resource_by_reference(obj);
        res_destroy_resource_by_reference(obj);
        obj->ctl(obj, RES_CTL_FREE, NULL);
    }
    return 0;
}

int res_add_resource(res_object_t *obj)
{
    int ret = RES_E_NO_MEMORY;
    int i;

    res_list_lock();
    for (i = 0; i != -1; i = RES_LIST_NEXT(i)) {
        if (res_list[i].obj == NULL) {
            res_list[i].obj = obj;
            ret = RES_E_NONE;
            break;
        }
    }
    res_list_unlock();
    return ret;
}
