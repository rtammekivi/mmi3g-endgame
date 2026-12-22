/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int ConfigMgr_GetValueIntegerElemDef(void *c, const char *section, const char *key, int index, int min, int max,
                                     int def, int *value);

struct PromptDomain *prompterCreatePreProcDataDomainArrayElem(struct PromptInst *inst, void *config,
                                                              const char *domain, const char *mode) __asm__("FUN_08055c9c");

extern char s_08120460[], s_081204c0[], s_0812052c[], s_08120578[], s_081205c4[], s_0812060c[], s_08120654[],
    s_08120698[], s_081206e8[], s_08120740[], s_08120790[], s_081207e8[], s_08120834[], s_0812083c[], s_08120854[],
    s_0812089c[], s_081208f0[], s_08120948[];

struct PromptDomain *prompterCreatePreProcDataDomainArrayElem(struct PromptInst *inst, void *config,
                                                              const char *domain, const char *mode)
{
    struct PromptDomain *elem = 0;
    dynstring_t *key = 0;
    int count = 0;
    int ok = 0;
    unsigned int len;
    unsigned int modelen;
    unsigned int i;
    struct PromptHandle *handles;

    if (inst != 0 && inst->cdispatcher != 0) {
        if (inst->params == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08120460);
        } else if (inst->params->svcName == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_081204c0);
        } else if (domain == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_0812052c);
        } else if (mode == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08120578);
        } else {
            len = StarRec_PAL_strlen(domain);
            modelen = StarRec_PAL_strlen(mode);
            if (len == 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_081205c4);
            } else if (modelen == 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0812060c);
            } else if (dynstring_init(&key) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08120654);
            } else {
                elem = internStarRec_PAL_calloc(1, sizeof(struct PromptDomain));
                if (elem == 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08120698);
                } else if ((elem->mode = internStarRec_PAL_calloc(modelen + 1, 1)) == 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_081206e8);
                } else if (StarRec_PAL_strcpy(elem->mode, mode) == 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08120740);
                } else if ((elem->name = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08120790);
                } else if (StarRec_PAL_strcpy(elem->name, domain) == 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_081207e8);
                } else if (dynstring_sprintf(key, s_08120834, s_0812083c, elem->name) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08120854);
                } else if (ConfigMgr_GetValueIntegerElemDef(config, inst->params->svcName, key->str, 0, 0, 20, 1,
                                                            &count) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_0812089c);
                } else if (count > 0) {
                    elem->count = count;
                    handles = internStarRec_PAL_calloc(count, sizeof(struct PromptHandle));
                    if (handles == 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_081208f0);
                    } else {
                        elem->handles = handles;
                        for (i = 0; i < elem->count; i++) {
                            elem->handles[i].f0 = 0;
                            elem->handles[i].f4 = 0;
                            elem->handles[i].f8 = 0;
                        }
                        ok = 1;
                    }
                } else
                    ok = 1;
            }
            if (key != 0) {
                if (dynstring_deInit(&key) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08120948);
                }
            }
            if (ok == 1) {
            } else if (elem != 0) {
                if (elem->mode != 0) {
                    internStarRec_PAL_free(elem->mode);
                    elem->mode = 0;
                }
                if (elem->name != 0) {
                    internStarRec_PAL_free(elem->name);
                    elem->name = 0;
                }
                if (elem->handles != 0) {
                    internStarRec_PAL_free(elem->handles);
                    elem->handles = 0;
                }
                internStarRec_PAL_free(elem);
                elem = 0;
            }
        }
    }
    return elem;
}
