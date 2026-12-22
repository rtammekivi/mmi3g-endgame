#include "io_resmgr.h"

int io_notify_input(lvm_attr_t *attr) __asm__("FUN_080442a0");
int io_notify_output(lvm_attr_t *attr) __asm__("FUN_080442c0");
int io_notify_oband(lvm_attr_t *attr) __asm__("FUN_080442e0");

int io_notify_input(lvm_attr_t *attr)
{
    iofunc_notify_trigger(attr->notify, 1, IOFUNC_NOTIFY_INPUT);
    return 0;
}

int io_notify_output(lvm_attr_t *attr)
{
    iofunc_notify_trigger(attr->notify, 1, IOFUNC_NOTIFY_OUTPUT);
    return 0;
}

int io_notify_oband(lvm_attr_t *attr)
{
    iofunc_notify_trigger(attr->notify, 1, IOFUNC_NOTIFY_OBAND);
    return 0;
}

int io_notify(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *ocb)
{
    lvm_attr_t *attr = ocb->attr;
    int trig = _NOTIFY_COND_INPUT | _NOTIFY_COND_OUTPUT | _NOTIFY_COND_OBAND;
    io_trigger_t trigger;

    if (attr->obj->notify != NULL) {
        trigger.input = (void *)io_notify_input;
        trigger.output = (void *)io_notify_output;
        trigger.oband = (void *)io_notify_oband;
        trigger.inputArg = attr;
        trigger.outputArg = attr;
        trigger.obandArg = attr;
        trig = attr->obj->notify(attr->obj, &trigger);
    }
    return iofunc_notify(ctp, msg, attr->notify, trig, NULL, NULL);
}
