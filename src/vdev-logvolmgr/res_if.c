#include "lvm.h"
#include "res_if.h"
#include "res_list.h"

int res_if_quick_check(const char *name, const char *owner)
{
    res_object_t *obj;
    int ret;

    res_list_lock_keyword(__FUNCTION__);
    ret = res_find_resource_by_name(name, owner, RES_ANY, RES_ANY, 1, &obj);
    if (ret == 0) {
        ret = obj->ctl(obj, RES_CTL_QUICK_CHECK, NULL);
        obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
    }
    res_recalculate_dependencies();
    res_list_unlock();
    return ret;
}
