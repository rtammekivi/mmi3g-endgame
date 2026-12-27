/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhoneCmd {
    int id;
    long type;
    char pad08[0x48 - 0x08];
    int flags;
};

struct sPhone {
    void *owner;
    char pad04[0x0c - 0x04];
    void *phone;
    char pad10[0xe0 - 0x10];
    int notOpen;
    char pade4[0xef4 - 0xe4];
    unsigned int diagOpened;
    void *sema;
    long sysResult;
    char *dest;
    char partNumber[10];
    unsigned char hwWeek;
    unsigned char hwYear;
    unsigned char swWeek;
    unsigned char swYear;
    unsigned char supplier;
    unsigned char manuYear;
    unsigned char manuMonth;
    unsigned char manuDay;
    unsigned char serial[4];
    unsigned char btAddr[6];
    char btName[20];
    unsigned char signal;
    char padf35[0xf38 - 0xf35];
    int started;
    char padf3c[0x1018 - 0xf3c];
    int paused;
};

struct DiagExecuteData {
    struct sPhone *p;
    void *resp;
    void *strs;
};

extern const char res_ok[] __asm__("s_08326018");
extern const char res_notAllowed[] __asm__("s_0832b62c");
extern const char res_systemError[] __asm__("s_0832b838");
extern const char res_parameterError[] __asm__("s_0832b9e8");
extern const char res_notOpen[] __asm__("s_0832c870");
extern const char msg_deNotOpen[] __asm__("s_0832c568");
extern const char msg_dePaused[] __asm__("s_0832c5a4");
extern const char msg_deInit[] __asm__("s_0832c5dc");
extern const char msg_deGet[] __asm__("s_0832c620");
extern const char cmd_start[] __asm__("s_0832c664");
extern const char cmd_reset[] __asm__("s_0832c674");
extern const char cmd_compensator[] __asm__("s_0832c684");
extern const char cmd_connector[] __asm__("s_0832c69c");
extern const char key_command[] __asm__("s_0832c6b0");
extern const char fmt_hex4[] __asm__("s_0832c6b8");
extern const char key_serialNumber[] __asm__("s_0832c6cc");
extern const char fmt_hex6[] __asm__("s_0832c6dc");
extern const char key_btAddr[] __asm__("s_0832c6f8");
extern const char fmt_hex[] __asm__("s_08326028");
extern const char key_supplierId[] __asm__("s_0832c700");
extern const char key_hwVersionYear[] __asm__("s_0832c70c");
extern const char key_hwVersionWeek[] __asm__("s_0832c71c");
extern const char key_swVersionYear[] __asm__("s_0832c72c");
extern const char key_swVersionWeek[] __asm__("s_0832c73c");
extern const char key_partNumPart[] __asm__("s_0832c74c");
extern const char val_zero[] __asm__("s_0832c758");
extern const char key_analogRange[] __asm__("s_0832c75c");
extern const char key_digitalRange[] __asm__("s_0832c770");
extern const char key_supplyRange[] __asm__("s_0832c784");
extern const char key_btName[] __asm__("s_0832c798");
extern const char key_manuYear[] __asm__("s_0832c7ac");
extern const char key_manuMonth[] __asm__("s_0832c7bc");
extern const char key_manuDay[] __asm__("s_0832c7cc");
extern const char key_signal[] __asm__("s_0832c7d8");
extern const char msg_deInvalidMode[] __asm__("s_0832c7e8");
extern const char msg_deDiagNotOpen[] __asm__("s_0832c828");
extern const char msg_deResp[] __asm__("s_0832c888");
extern const char msg_deAborted[] __asm__("s_0832c8d4");
extern const char msg_deDiscarded[] __asm__("s_0832c924");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int StarRec_PAL_SemaWait(void *sema) __asm__("FUN_08047dd0");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int StarRec_PAL_sprintf(char *d, const char *fmt, ...) __asm__("FUN_08049298");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_Get(void *a, int i, char **s) __asm__("FUN_08047334");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendDiagExecuteResp(struct sPhone *p, void *resp, void *names, void *values, const char *result) __asm__("FUN_08134f18");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

enum DiagCmd {
    DIAG_CMD_NONE,
    DIAG_CMD_START,
    DIAG_CMD_RESET,
    DIAG_CMD_CONNECTOR,
    DIAG_CMD_COMPENSATOR
};

void sPhone_GcfMsgMgr_Call_DiagExecuteCB(void *arg, int status) __asm__("FUN_08135668");

void sPhone_GcfMsgMgr_Call_DiagExecuteCB(void *arg, int status)
{
    struct DiagExecuteData *d = arg;
    struct sPhoneCmd cmd;
    char buf[32];
    int err = 0;
    void *names = 0;
    void *values = 0;
    char *str = 0;
    enum DiagCmd which = DIAG_CMD_NONE;
    const char *result = res_ok;

    if (d == 0)
        return;
    if (d->p != 0) {
        if (status == 1) {
            if (d->p->notOpen != 0) {
                CDispatcher_SendError2Router(d->p->owner, msg_deNotOpen);
                result = res_notAllowed;
            } else if (d->p->paused != 0) {
                CDispatcher_SendError2Router(d->p->owner, msg_dePaused);
                result = res_notAllowed;
            } else if (GCFStrArray_Init(&names) != 0) {
                CDispatcher_SendError2Router(d->p->owner, msg_deInit);
                result = res_systemError;
            } else if (GCFStrArray_Init(&values) != 0) {
                GCFStrArray_DeInit(&names);
                CDispatcher_SendError2Router(d->p->owner, msg_deInit);
                result = res_systemError;
            } else {
                switch (d->p->diagOpened) {
                case 1:
                    if (GCFStrArray_Get(d->strs, 0, &str) != 0) {
                        CDispatcher_SendError2Router(d->p->owner, msg_deGet);
                        result = res_systemError;
                            break;
                    }
                    if (StarRec_PAL_strcmp(cmd_start, str) == 0)
                        which = DIAG_CMD_START;
                    else if (StarRec_PAL_strcmp(cmd_reset, str) == 0)
                        which = DIAG_CMD_RESET;
                    else if (StarRec_PAL_strcmp(cmd_compensator, str) == 0)
                        which = DIAG_CMD_COMPENSATOR;
                    else if (StarRec_PAL_strcmp(cmd_connector, str) == 0)
                        which = DIAG_CMD_CONNECTOR;
                    switch (which) {
                    case DIAG_CMD_START:
                        if (d->p->started == 0) {
                            if (StarRec_PAL_SemaWait(d->p->sema) != 0)
                                result = res_systemError;
                            else
                                d->p->started = 1;
                        }
                        StarRec_PAL_memset(buf, 0, sizeof(buf));
                        StarRec_PAL_strcpy(buf, cmd_start);
                        if (GCFStrArray_Add(values, buf) != 0) {
                            result = res_systemError;
                            err = 1;
                        } else if (GCFStrArray_Add(names, key_command) != 0) {
                            result = res_systemError;
                            err = 1;
                        }
                        break;
                    case DIAG_CMD_RESET:
                        cmd.type = 83;
                        cmd.id = 0;
                        cmd.flags = 1;
                        d->p->sysResult = 0;
                        if (GPhone_Execute(d->p->phone, &cmd, 0) != 0) {
                            result = res_systemError;
                        } else if (StarRec_PAL_SemaWait(d->p->sema) != 0) {
                            result = res_systemError;
                        } else if (d->p->sysResult == 2) {
                            result = res_systemError;
                        }
                        StarRec_PAL_memset(buf, 0, sizeof(buf));
                        StarRec_PAL_strcpy(buf, cmd_reset);
                        if (GCFStrArray_Add(values, buf) != 0) {
                            result = res_systemError;
                            err = 1;
                        } else if (GCFStrArray_Add(names, key_command) != 0) {
                            result = res_systemError;
                            err = 1;
                        }
                        break;
                    case DIAG_CMD_CONNECTOR:
                        cmd.type = 80;
                        cmd.id = 0;
                        cmd.flags = 1;
                        d->p->sysResult = 0;
                        if (GPhone_Execute(d->p->phone, &cmd, 0) != 0) {
                            result = res_systemError;
                            err = 1;
                        } else if (StarRec_PAL_SemaWait(d->p->sema) != 0) {
                            result = res_systemError;
                            err = 1;
                        } else if (d->p->sysResult == 2) {
                            result = res_systemError;
                            err = 1;
                        }
                        if (err == 0) {
                            cmd.type = 81;
                            cmd.id = 0;
                            cmd.flags = 1;
                            d->p->sysResult = 0;
                            if (GPhone_Execute(d->p->phone, &cmd, 0) != 0) {
                                result = res_systemError;
                                err = 1;
                            } else if (StarRec_PAL_SemaWait(d->p->sema) != 0) {
                                result = res_systemError;
                                err = 1;
                            } else if (d->p->sysResult == 2) {
                                result = res_systemError;
                                err = 1;
                            }
                        }
                        StarRec_PAL_memset(buf, 0, sizeof(buf));
                        StarRec_PAL_strcpy(buf, cmd_connector);
                        if (GCFStrArray_Add(values, buf) != 0) {
                            result = res_systemError;
                            err = 1;
                        } else if (GCFStrArray_Add(names, key_command) != 0) {
                            result = res_systemError;
                            err = 1;
                        }
                        if (err == 0) {
                            StarRec_PAL_memset(buf, 0, sizeof(buf));
                            StarRec_PAL_sprintf(buf, fmt_hex4, d->p->serial[0], d->p->serial[1], d->p->serial[2], d->p->serial[3]);
                            if (GCFStrArray_Add(values, buf) != 0) {
                                result = res_systemError;
                                err = 1;
                            } else if (GCFStrArray_Add(names, key_serialNumber) != 0) {
                                result = res_systemError;
                                err = 1;
                            }
                        }
                        if (err == 0) {
                            StarRec_PAL_memset(buf, 0, sizeof(buf));
                            StarRec_PAL_sprintf(buf, fmt_hex6, d->p->btAddr[0], d->p->btAddr[1], d->p->btAddr[2], d->p->btAddr[3], d->p->btAddr[4], d->p->btAddr[5]);
                            if (GCFStrArray_Add(values, buf) != 0) {
                                result = res_systemError;
                                err = 1;
                            } else if (GCFStrArray_Add(names, key_btAddr) != 0) {
                                result = res_systemError;
                                err = 1;
                            }
                        }
                        if (err == 0) {
                            StarRec_PAL_memset(buf, 0, sizeof(buf));
                            StarRec_PAL_sprintf(buf, fmt_hex, d->p->supplier);
                            if (GCFStrArray_Add(values, buf) != 0) {
                                result = res_systemError;
                                err = 1;
                            } else if (GCFStrArray_Add(names, key_supplierId) != 0) {
                                result = res_systemError;
                                err = 1;
                            }
                        }
                        if (err == 0) {
                            StarRec_PAL_memset(buf, 0, sizeof(buf));
                            StarRec_PAL_sprintf(buf, fmt_hex, d->p->hwYear);
                            if (GCFStrArray_Add(values, buf) != 0) {
                                result = res_systemError;
                                err = 1;
                            } else if (GCFStrArray_Add(names, key_hwVersionYear) != 0) {
                                result = res_systemError;
                                err = 1;
                            }
                        }
                        if (err == 0) {
                            StarRec_PAL_memset(buf, 0, sizeof(buf));
                            StarRec_PAL_sprintf(buf, fmt_hex, d->p->hwWeek);
                            if (GCFStrArray_Add(values, buf) != 0) {
                                result = res_systemError;
                                err = 1;
                            } else if (GCFStrArray_Add(names, key_hwVersionWeek) != 0) {
                                result = res_systemError;
                                err = 1;
                            }
                        }
                        if (err == 0) {
                            StarRec_PAL_memset(buf, 0, sizeof(buf));
                            StarRec_PAL_sprintf(buf, fmt_hex, d->p->swYear);
                            if (GCFStrArray_Add(values, buf) != 0) {
                                result = res_systemError;
                                err = 1;
                            } else if (GCFStrArray_Add(names, key_swVersionYear) != 0) {
                                result = res_systemError;
                                err = 1;
                            }
                        }
                        if (err == 0) {
                            StarRec_PAL_memset(buf, 0, sizeof(buf));
                            StarRec_PAL_sprintf(buf, fmt_hex, d->p->swWeek);
                            if (GCFStrArray_Add(values, buf) != 0) {
                                result = res_systemError;
                                err = 1;
                            } else if (GCFStrArray_Add(names, key_swVersionWeek) != 0) {
                                result = res_systemError;
                                err = 1;
                            }
                        }
                        if (err == 0) {
                            StarRec_PAL_memset(buf, 0, sizeof(buf));
                            StarRec_PAL_strncpy(buf, d->p->partNumber, sizeof(d->p->partNumber));
                            if (GCFStrArray_Add(values, buf) != 0) {
                                result = res_systemError;
                                err = 1;
                            } else if (GCFStrArray_Add(names, key_partNumPart) != 0) {
                                result = res_systemError;
                                err = 1;
                            }
                        }
                        if (err == 0) {
                            StarRec_PAL_memset(buf, 0, sizeof(buf));
                            StarRec_PAL_strcpy(buf, val_zero);
                            if (GCFStrArray_Add(values, buf) != 0) {
                                result = res_systemError;
                                err = 1;
                            } else if (GCFStrArray_Add(names, key_analogRange) != 0) {
                                result = res_systemError;
                                err = 1;
                            }
                        }
                        if (err == 0) {
                            StarRec_PAL_memset(buf, 0, sizeof(buf));
                            StarRec_PAL_strcpy(buf, val_zero);
                            if (GCFStrArray_Add(values, buf) != 0) {
                                result = res_systemError;
                                err = 1;
                            } else if (GCFStrArray_Add(names, key_digitalRange) != 0) {
                                result = res_systemError;
                                err = 1;
                            }
                        }
                        if (err == 0) {
                            StarRec_PAL_memset(buf, 0, sizeof(buf));
                            StarRec_PAL_strcpy(buf, val_zero);
                            if (GCFStrArray_Add(values, buf) != 0) {
                                result = res_systemError;
                                err = 1;
                            } else if (GCFStrArray_Add(names, key_supplyRange) != 0) {
                                result = res_systemError;
                                err = 1;
                            }
                        }
                        if (err == 0) {
                            StarRec_PAL_memset(buf, 0, sizeof(buf));
                            StarRec_PAL_strncpy(buf, d->p->btName, sizeof(d->p->btName));
                            if (GCFStrArray_Add(values, buf) != 0) {
                                result = res_systemError;
                                err = 1;
                            } else if (GCFStrArray_Add(names, key_btName) != 0) {
                                result = res_systemError;
                                err = 1;
                            }
                        }
                        if (err == 0) {
                            StarRec_PAL_memset(buf, 0, sizeof(buf));
                            StarRec_PAL_sprintf(buf, fmt_hex, d->p->manuYear);
                            if (GCFStrArray_Add(values, buf) != 0) {
                                result = res_systemError;
                                err = 1;
                            } else if (GCFStrArray_Add(names, key_manuYear) != 0) {
                                result = res_systemError;
                                err = 1;
                            }
                        }
                        if (err == 0) {
                            StarRec_PAL_memset(buf, 0, sizeof(buf));
                            StarRec_PAL_sprintf(buf, fmt_hex, d->p->manuMonth);
                            if (GCFStrArray_Add(values, buf) != 0) {
                                result = res_systemError;
                                err = 1;
                            } else if (GCFStrArray_Add(names, key_manuMonth) != 0) {
                                result = res_systemError;
                                err = 1;
                            }
                        }
                        if (err == 0) {
                            StarRec_PAL_memset(buf, 0, sizeof(buf));
                            StarRec_PAL_sprintf(buf, fmt_hex, d->p->manuDay);
                            if (GCFStrArray_Add(values, buf) != 0) {
                                result = res_systemError;
                                err = 1;
                            } else if (GCFStrArray_Add(names, key_manuDay) != 0) {
                                result = res_systemError;
                                err = 1;
                            }
                        }
                        break;
                    case DIAG_CMD_COMPENSATOR:
                        cmd.type = 82;
                        cmd.id = 0;
                        cmd.flags = 1;
                        d->p->sysResult = 0;
                        if (GPhone_Execute(d->p->phone, &cmd, 0) != 0) {
                            result = res_systemError;
                            err = 1;
                        } else if (StarRec_PAL_SemaWait(d->p->sema) != 0) {
                            result = res_systemError;
                            err = 1;
                        } else if (d->p->sysResult == 2) {
                            result = res_systemError;
                            err = 1;
                        }
                        StarRec_PAL_memset(buf, 0, sizeof(buf));
                        StarRec_PAL_strcpy(buf, cmd_compensator);
                        if (GCFStrArray_Add(values, buf) != 0) {
                            result = res_systemError;
                            err = 1;
                        } else if (GCFStrArray_Add(names, key_command) != 0) {
                            result = res_systemError;
                            err = 1;
                        }
                        if (err == 0) {
                            StarRec_PAL_memset(buf, 0, sizeof(buf));
                            StarRec_PAL_sprintf(buf, fmt_hex, d->p->signal);
                            if (GCFStrArray_Add(values, buf) != 0) {
                                result = res_systemError;
                                err = 1;
                            } else if (GCFStrArray_Add(names, key_signal) != 0) {
                                result = res_systemError;
                                err = 1;
                            }
                        }
                        break;
                    }
                    break;
                case 2:
                    CDispatcher_SendError2Router(d->p->owner, msg_deInvalidMode);
                    result = res_parameterError;
                    break;
                case 0:
                    CDispatcher_SendError2Router(d->p->owner, msg_deDiagNotOpen);
                    result = res_notOpen;
                    break;
                default:
                    result = res_systemError;
                }
            }
            if (sPhone_SendDiagExecuteResp(d->p, d->resp, names, values, result) != 1)
                d->resp = 0;
        } else if (status == 2) {
            if (sPhone_SendDiagExecuteResp(d->p, d->resp, 0, 0, result) != 0)
                CDispatcher_SendError2Router(d->p->owner, msg_deResp);
            else
                d->resp = 0;
            CDispatcher_SendInfo2Router(d->p->owner, msg_deAborted);
        } else
            CDispatcher_SendInfo2Router(d->p->owner, msg_deDiscarded);
    }
    if (d->resp != 0)
        GCFStruct_FreeGCFStruct(d->resp);
    if (d->strs != 0)
        GCFStrArray_DeInit(&d->strs);
    internStarRec_PAL_free(d);
}
