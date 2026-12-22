/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int GCFStruct_CreateRespHeader(struct GCFStruct *gcf, struct GCFStruct **resp);
int GCFStruct_InitListFV(void **list, const char *name);
int GCFStruct_AppendStringListFV(void *list, const char *value);
int GCFStruct_AppendListFV(void *list, void *fv);
int GCFStruct_FreeFV(void *fv);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *key, const char **value);
int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **inst,
                                const char **name) __asm__("FUN_080545d0");
int prompterCheckOTD(struct PromptInst *inst, const char *file, char **project, char **cpd, char **language,
                     char **country, const char *checkPrompts) __asm__("FUN_0805a1a0");

extern char s_0811e534[], s_0812d004[], s_08130174[], s_08130180[], s_081301b0[], s_081301d8[], s_08130208[],
    s_08130240[], s_08130268[], s_08130298[], s_081302cc[], s_081302fc[], s_0813030c[], s_08130344[], s_08130380[],
    s_08130388[], s_081303d8[], s_08130424[], s_08130438[], s_081304a0[], s_08130520[], s_08130528[], s_081305b8[],
    s_08130650[], s_081306d4[], s_08130750[], s_08130758[], s_081307e4[], s_08130878[], s_081308f8[], s_08130978[],
    s_08130980[], s_08130a10[], s_08130aa4[], s_08130b28[], s_08130ba8[], s_08130bb4[], s_08130c44[], s_08130cdc[],
    s_08130d60[], s_08130de0[], s_08130df4[], s_08130e60[], s_08130ed4[], s_08130f4c[], s_08130fb8[], s_08131024[],
    s_08131034[], s_0813109c[], s_081310e8[];

static inline int prompterSendCheckOTDResp(void *cdispatcher, struct GCFStruct *gcf, const char *status,
                                           const char *project, const char *cpd, const char *language, const char *country)
{
    int ret = 1;
    void *defList = 0;
    void *projectStrings = 0;
    void *cpdStrings = 0;
    void *languageStrings = 0;
    void *countryStrings = 0;
    void *needList = 0;
    void *needStrings = 0;

    if (cdispatcher == 0) {
        ret = 6;
    } else if (gcf == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_08130388);
        ret = 6;
    } else if (status == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_081303d8);
        ret = 6;
    } else if (GCFStruct_InitListFV(&defList, s_08130424) != 0) {
        CDispatcher_SendError2Router(cdispatcher, s_08130438);
        ret = 9;
    } else {
            if (project != 0) {
                if (GCFStruct_InitListFV(&projectStrings, 0) != 0) {
                    CDispatcher_SendError2Router(cdispatcher, s_081304a0);
                    ret = 9;
                } else if (GCFStruct_AppendStringListFV(projectStrings, s_08130520) != 0) {
                    CDispatcher_SendError2Router(cdispatcher, s_08130528);
                    ret = 9;
                } else if (GCFStruct_AppendStringListFV(projectStrings, project) != 0) {
                    CDispatcher_SendError2Router(cdispatcher, s_081305b8);
                    ret = 9;
                } else if (GCFStruct_AppendListFV(defList, projectStrings) != 0) {
                    CDispatcher_SendError2Router(cdispatcher, s_08130650);
                    ret = 9;
                }
            }
        if (ret == 1) {
            if (cpd != 0) {
                if (GCFStruct_InitListFV(&cpdStrings, 0) != 0) {
                    CDispatcher_SendError2Router(cdispatcher, s_081306d4);
                    ret = 9;
                } else if (GCFStruct_AppendStringListFV(cpdStrings, s_08130750) != 0) {
                    CDispatcher_SendError2Router(cdispatcher, s_08130758);
                    ret = 9;
                } else if (GCFStruct_AppendStringListFV(cpdStrings, cpd) != 0) {
                    CDispatcher_SendError2Router(cdispatcher, s_081307e4);
                    ret = 9;
                } else if (GCFStruct_AppendListFV(defList, cpdStrings) != 0) {
                    CDispatcher_SendError2Router(cdispatcher, s_08130878);
                    ret = 9;
                }
            }
        }
        if (ret == 1) {
            if (language != 0) {
                if (GCFStruct_InitListFV(&languageStrings, 0) != 0) {
                    CDispatcher_SendError2Router(cdispatcher, s_081308f8);
                    ret = 9;
                } else if (GCFStruct_AppendStringListFV(languageStrings, s_08130978) != 0) {
                    CDispatcher_SendError2Router(cdispatcher, s_08130980);
                    ret = 9;
                } else if (GCFStruct_AppendStringListFV(languageStrings, language) != 0) {
                    CDispatcher_SendError2Router(cdispatcher, s_08130a10);
                    ret = 9;
                } else if (GCFStruct_AppendListFV(defList, languageStrings) != 0) {
                    CDispatcher_SendError2Router(cdispatcher, s_08130aa4);
                    ret = 9;
                }
            }
        }
        if (ret == 1) {
            if (country != 0 && *country != 0) {
                if (GCFStruct_InitListFV(&countryStrings, 0) != 0) {
                    CDispatcher_SendError2Router(cdispatcher, s_08130b28);
                    ret = 9;
                } else if (GCFStruct_AppendStringListFV(countryStrings, s_08130ba8) != 0) {
                    CDispatcher_SendError2Router(cdispatcher, s_08130bb4);
                    ret = 9;
                } else if (GCFStruct_AppendStringListFV(countryStrings, country) != 0) {
                    CDispatcher_SendError2Router(cdispatcher, s_08130c44);
                    ret = 9;
                } else if (GCFStruct_AppendListFV(defList, countryStrings) != 0) {
                    CDispatcher_SendError2Router(cdispatcher, s_08130cdc);
                    ret = 9;
                }
            }
        }
        if (ret == 1) {
            if (project == 0 && cpd == 0 && language == 0 && country == 0) {
                if (GCFStruct_InitListFV(&countryStrings, 0) != 0) {
                    CDispatcher_SendError2Router(cdispatcher, s_08130b28);
                    ret = 9;
                } else if (GCFStruct_AppendListFV(defList, countryStrings) != 0) {
                    CDispatcher_SendError2Router(cdispatcher, s_08130d60);
                    ret = 9;
                }
            }
            if (GCFStruct_InitListFV(&needList, s_08130de0) != 0) {
                CDispatcher_SendError2Router(cdispatcher, s_08130df4);
                ret = 9;
            } else if (GCFStruct_InitListFV(&needStrings, 0) != 0) {
                CDispatcher_SendError2Router(cdispatcher, s_08130e60);
                ret = 9;
            } else if (GCFStruct_AppendListFV(needList, needStrings) != 0) {
                CDispatcher_SendError2Router(cdispatcher, s_08130ed4);
                ret = 9;
            }
        }
        if (ret == 1) {
            if (GCFStruct_AppendFV(gcf, defList) != 0) {
                CDispatcher_SendError2Router(cdispatcher, s_08130f4c);
                ret = 9;
            } else if (GCFStruct_AppendFV(gcf, needList) != 0) {
                CDispatcher_SendError2Router(cdispatcher, s_08130fb8);
                ret = 9;
            } else if (GCFStruct_AppendIdentFV(gcf, s_08131024, status) != 0) {
                CDispatcher_SendError2Router(cdispatcher, s_08131034);
                ret = 9;
            } else if (CDispatcher_SendGCFStruct2Router(cdispatcher, gcf) != 0) {
                CDispatcher_SendError2Router(cdispatcher, s_0813109c);
                ret = 9;
            } else {
                gcf = 0;
            }
        }
        if (ret != 1) {
            if (projectStrings != 0) {
                GCFStruct_FreeFV(projectStrings);
                projectStrings = 0;
            }
            if (cpdStrings != 0) {
                GCFStruct_FreeFV(cpdStrings);
                cpdStrings = 0;
            }
            if (languageStrings != 0) {
                GCFStruct_FreeFV(languageStrings);
                languageStrings = 0;
            }
            if (countryStrings != 0) {
                GCFStruct_FreeFV(countryStrings);
                countryStrings = 0;
            }
            if (defList != 0) {
                GCFStruct_FreeFV(defList);
                defList = 0;
            }
            if (needStrings != 0) {
                GCFStruct_FreeFV(needStrings);
                needStrings = 0;
            }
            if (needList != 0) {
                GCFStruct_FreeFV(needList);
                needList = 0;
            }
        }
    }
    if (gcf != 0)
        GCFStruct_FreeGCFStruct(gcf);
    return ret;
}

int prompt_CheckOTD(void *arg, struct GCFStruct *gcf) __asm__("FUN_0806055c");

int prompt_CheckOTD(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    struct GCFStruct *resp = 0;
    const char *status = s_08130174;
    const char *file = 0;
    const char *checkPrompts = 0;
    char *project = 0;
    char *cpd = 0;
    char *language = 0;
    char *country = 0;
    const char *name = 0;
    int idle = 0;
    int ret = 0;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08130180);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_081301b0);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_081301d8);
            ret = 1;
        } else {
            if (prompterGetPrompterInstance(comp, s_0811e534, &inst, &name) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08130208);
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08130240);
            } else {
                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08130268);
                }
                if (inst->runningDomain == 0)
                    idle = 1;
                else if (StarRec_PAL_strcmp(inst->runningDomain, s_0811e534) != 0)
                    idle = 1;
                if (inst->running != 1 && idle == 1) {
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08130298);
                    }
                    if (GCFStruct_GetString(gcf, s_0812d004, &file) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_081302cc);
                    } else if (GCFStruct_GetIdentifier(gcf, s_081302fc, &checkPrompts) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0813030c);
                    } else {
                        if (file != 0 && checkPrompts != 0) {
                            if (prompterCheckOTD(inst, file, &project, &cpd, &language, &country, checkPrompts) != 1) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_08130344);
                            } else {
                                status = s_08130380;
                            }
                        }
                        if (project != 0) {
                            internStarRec_PAL_free(project);
                            project = 0;
                        }
                        if (cpd != 0) {
                            internStarRec_PAL_free(cpd);
                            cpd = 0;
                        }
                        if (language != 0) {
                            internStarRec_PAL_free(language);
                            language = 0;
                        }
                        if (country != 0) {
                            internStarRec_PAL_free(country);
                            country = 0;
                        }
                    }
                }
            }
            if (prompterSendCheckOTDResp(comp->cdispatcher, resp, status, project, cpd, language, country) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_081310e8);
                GCFStruct_FreeGCFStruct(resp);
                ret = 1;
                resp = 0;
            } else {
                resp = 0;
            }
        }
    }
    return ret;
}
