#include <stdio.h>
#include "lvm.h"
#include "res_list.h"

int res_recalculate_dependencies(void)
{
    int i;

    res_list_lock_keyword(__FUNCTION__);
    for (i = 0; i != -1; i = RES_LIST_NEXT(i)) {
        res_object_t *obj;

        if (res_list[i].obj == NULL)
            continue;
        obj = res_list[i].obj;
        if (obj->ctl(obj, RES_CTL_LOCK, (void *)__FUNCTION__) == 0) {
            if (obj->ctl(obj, RES_CTL_GET_TYPE, NULL) == LVM_TPE_FILEDEF)
                obj->ctl(obj, RES_CTL_FILEDEF_RECALC, NULL);
            obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
        } else {
            printf("LOCKING FAILED HORRIBLY\n");
        }
    }
    for (i = 0; i != -1; i = RES_LIST_NEXT(i)) {
        res_object_t *obj;

        if (res_list[i].obj == NULL)
            continue;
        obj = res_list[i].obj;
        if (obj->ctl(obj, RES_CTL_LOCK, (void *)__FUNCTION__) != 0)
            continue;
        if (obj->ctl(obj, RES_CTL_GET_TYPE, NULL) == LVM_TPE_PACKAGE)
            obj->ctl(obj, RES_CTL_PACKAGE_RECALC, NULL);
        obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
    }
    LVM_TRACE(LVM_LOG_ERROR, 1231, "Done recalculating dependencies.\n");
    res_list_unlock();
    return 0;
}
