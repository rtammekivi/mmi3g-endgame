#include "lvm.h"
#include "res_callback.h"
#include "res_env.h"
#include "res_error.h"
#include "res_list.h"

int res_cb_on_lookup(res_cb_lookup_t *arg)
{
    res_object_t *obj;
    int ret;

    if (RES_BADOBJ(arg))
        return RES_E_INVALID;
    if (arg->cmd != 1)
        return RES_E_UNKNOWN;
    ret = res_find_resource_by_name(arg->name, arg->owner, arg->type, RES_ANY, 1, &obj);
    if (ret == 0)
        arg->result = obj;
    return ret;
}

int res_cb_on_object_create(int cmd, int flags, res_cb_create_t *arg)
{
    if (RES_BADOBJ(arg) || RES_BADOBJ(arg->obj))
        return RES_E_INVALID;
    LVM_TRACE(LVM_LOG_DEBUG, 125, "object %s has been created\n", arg->name);
    if (arg->obj->type != LVM_TPE_STORAGE) {
        res_callbacks_t callbacks = { 0 };

        callbacks.create = res_cb_on_object_create;
        callbacks.destroy = res_cb_on_object_destroy;
        callbacks.changing = res_cb_on_object_changing;
        callbacks.renamed = res_cb_on_object_renamed;
        callbacks.changed = res_cb_on_object_changed;
        callbacks.idle = res_cb_on_idle;
        callbacks.lookup = res_cb_on_lookup;
        if (arg->obj->type == LVM_TPE_PACKAGE)
            callbacks.recalc = res_cb_on_recalc_dependencies;
        arg->obj->ctl(arg->obj, RES_CTL_SET_CALLBACKS, &callbacks);
    }
    switch (arg->obj->type) {
    case LVM_TPE_FILEDEF:
    case LVM_TPE_FILEDB:
    case LVM_TPE_PACKAGE:
        break;
    default:
        res_add_resource(arg->obj);
        break;
    }
    return RES_E_NONE;
}

int res_cb_on_object_destroy(int cmd, int flags, res_cb_create_t *arg)
{
    if (RES_BADOBJ(arg))
        return RES_E_INVALID;
    res_remove_resource_by_reference(arg->obj);
    return RES_E_NONE;
}

int res_cb_on_object_changing(int cmd, int flags, res_cb_change_t *arg)
{
    if (RES_BADOBJ(arg))
        return RES_E_INVALID;
    return RES_E_NONE;
}

int res_cb_on_object_renamed(int cmd, int flags, res_cb_change_t *arg)
{
    const char *owner;

    if (RES_BADOBJ(arg) || RES_BADOBJ(arg->obj))
        return RES_E_INVALID;
    switch (arg->obj->type) {
    case LVM_TPE_FILEDEF:
    case LVM_TPE_FILEDB:
    case LVM_TPE_PACKAGE:
        owner = (const char *)arg->obj->ctl(arg->obj, RES_CTL_GET_OWNER, NULL);
        if (res_ptr_valid(owner)) {
            if (res_find_resource_by_name(arg->name, owner, arg->obj->type, RES_ANY, 0, NULL) == 0)
                return RES_E_EXISTS;
        }
        res_add_resource(arg->obj);
    case LVM_TPE_STORAGE:
        if (res_env_test_flags(1))
            res_recalculate_dependencies();
        break;
    }
    return RES_E_NONE;
}

int res_cb_on_idle(void)
{
    return 0;
}

int res_cb_on_object_changed(int cmd, int flags, res_cb_change_t *arg)
{
    if (RES_BADOBJ(arg) || RES_BADOBJ(arg->obj))
        return RES_E_INVALID;
    switch (arg->obj->type) {
    case LVM_TPE_FILEDEF:
    case LVM_TPE_STORAGE:
    case LVM_TPE_PACKAGE:
        if (res_env_test_flags(1))
            res_recalculate_dependencies();
        break;
    }
    return RES_E_NONE;
}

int res_cb_on_recalc_dependencies(res_cb_recalc_t *arg)
{
    res_object_t *obj = NULL;
    const char *owner;

    if (RES_BADOBJ(arg) || RES_BADOBJ(arg->obj))
        return RES_E_INVALID;
    arg->obj->ctl(arg->obj, RES_CTL_LOCK, (void *)__FUNCTION__);
    owner = (const char *)arg->obj->ctl(arg->obj, RES_CTL_GET_OWNER, NULL);
    if (res_find_resource_by_name(arg->name, owner, arg->type, 2, 0, &obj) == 0) {
found:
        arg->result = obj;
        arg->obj->ctl(arg->obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
        return 0;
    }
    if (res_find_resource_by_name(arg->name, NULL, arg->type, 2, 0, &obj) == 0) {
        if (!res_env_test_global(2))
            goto found;
    }
    arg->result = NULL;
    arg->obj->ctl(arg->obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
    return -1;
}
