/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "callback.h"

int CreateConfigMessage(struct SPM *spm, struct GCFStruct *gcf, struct SPMMsg **out) __asm__("FUN_0807134c");

extern char s_08143978[], s_0814398c[], s_081439d4[], s_081439e0[], s_08143a1c[], s_08143a28[], s_08143a30[],
    s_08143a6c[], s_08143a78[], s_08143ab8[], s_08143ac0[], s_08143ac8[], s_08143ad4[], s_08143b14[], s_08143b20[],
    s_08143b30[], s_08143b40[], s_08143b50[], s_08143b5c[], s_08143b6c[], s_08143b7c[], s_08143b8c[], s_08143b9c[],
    s_08143bac[], s_08143be4[], s_08143c14[], s_08143c44[], s_08143c50[], s_08143c94[], s_08143ca4[], s_08143ce8[],
    s_08143cf0[], s_08143cfc[], s_08143d08[], s_08143d14[], s_08143d48[], s_08143d8c[], s_08143dc4[], s_08143e00[],
    s_08143e38[], s_08143e74[], s_08143eb0[], s_08143eec[], s_08143f30[], s_08143f6c[], s_08143f80[];

int CreateConfigMessage(struct SPM *spm, struct GCFStruct *gcf, struct SPMMsg **out)
{
    const char *flag = 0;
    const char *alg = 0;
    const char *enc = 0;
    int *nAltern = 0;
    int *priority = 0;
    int *strlenMax = 0;
    int ret = 1;
    int partMatch = 0;
    int sort = 0;
    struct SPMMsg *msg = 0;
    int encoding = 0;
    int res = 0;
    int *matrixNo = 0;
    int compare = 0;
    void *function;

    if (spm == 0) {
        ret = 6;
    } else if (gcf == 0) {
        ret = 6;
    } else if (out == 0) {
        ret = 6;
    } else if (GCFStruct_GetInteger(gcf, s_08143978, &matrixNo) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_0814398c);
        ret = 6;
    } else if (GCFStruct_GetInteger(gcf, s_081439d4, &priority) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081439e0);
        ret = 6;
    } else if (GCFStruct_GetInteger(gcf, s_08143a1c, &strlenMax) != 0 || GCFStruct_GetInteger(gcf, s_08143a28,
                                                                                              &nAltern) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08143a30);
        ret = 6;
    } else if (GCFStruct_GetIdentifier(gcf, s_08143a6c, &flag) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08143a78);
        ret = 6;
    } else if (StarRec_PAL_strcmp(flag, s_08143ab8) == 0) {
        partMatch = 1;
    } else if (StarRec_PAL_strcmp(flag, s_08143ac0) == 0) {
        partMatch = 0;
    } else {
        partMatch = 0;
    }
    if (ret == 1 && spm != 0) {
        if (GCFStruct_GetIdentifier(gcf, s_08143ac8, &alg) != 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08143ad4);
            ret = 6;
        } else if (StarRec_PAL_strcmp(alg, s_08143b14) == 0) {
            compare = 0;
        } else if (StarRec_PAL_strcmp(alg, s_08143b20) == 0) {
            compare = 1;
        } else if (StarRec_PAL_strcmp(alg, s_08143b30) == 0) {
            compare = 2;
        } else if (StarRec_PAL_strcmp(alg, s_08143b40) == 0) {
            compare = 3;
        } else if (StarRec_PAL_strcmp(alg, s_08143b50) == 0) {
            compare = 4;
        } else if (StarRec_PAL_strcmp(alg, s_08143b5c) == 0) {
            compare = 5;
            function = spm->callbacks->compare[0];
            if (function == 0) {
                CDispatcher_SendError2Router(spm->cdispatcher, s_08143be4);
                ret = 6;
            } else {
                if (SPMMatch_SetCompareFunct(spm->matcher, function) != 1) {
                    CDispatcher_SendError2Router(spm->cdispatcher, s_08143bac);
                    ret = 6;
                }
            }
        } else if (StarRec_PAL_strcmp(alg, s_08143b6c) == 0) {
            compare = 6;
            function = spm->callbacks->compare[1];
            if (function != 0) {
                if (SPMMatch_SetCompareFunct(spm->matcher, function) != 1) {
                    CDispatcher_SendError2Router(spm->cdispatcher, s_08143bac);
                    ret = 6;
                }
            } else {
                CDispatcher_SendError2Router(spm->cdispatcher, s_08143be4);
                ret = 6;
            }
        } else if (StarRec_PAL_strcmp(alg, s_08143b7c) == 0) {
            function = spm->callbacks->compare[2];
            compare = 7;
            if (function != 0) {
                if (SPMMatch_SetCompareFunct(spm->matcher, function) != 1) {
                    CDispatcher_SendError2Router(spm->cdispatcher, s_08143bac);
                    ret = 6;
                }
            } else {
                CDispatcher_SendError2Router(spm->cdispatcher, s_08143be4);
                ret = 6;
            }
        } else if (StarRec_PAL_strcmp(alg, s_08143b8c) == 0) {
            compare = 8;
            if ((function = spm->callbacks->compare[3]) != 0) {
                if (SPMMatch_SetCompareFunct(spm->matcher, function) != 1) {
                    CDispatcher_SendError2Router(spm->cdispatcher, s_08143bac);
                    ret = 6;
                }
            } else {
                CDispatcher_SendError2Router(spm->cdispatcher, s_08143be4);
                ret = 6;
            }
        } else if (StarRec_PAL_strcmp(alg, s_08143b9c) == 0) {
            function = spm->callbacks->compare[4];
            compare = 9;
            if (function != 0) {
                if (SPMMatch_SetCompareFunct(spm->matcher, function) != 1) {
                    CDispatcher_SendError2Router(spm->cdispatcher, s_08143bac);
                    ret = 6;
                }
            } else {
                CDispatcher_SendError2Router(spm->cdispatcher, s_08143be4);
                ret = 6;
            }
        } else {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08143c14);
            ret = 6;
        }
    }
    if (ret == 1 && spm != 0) {
        flag = 0;
        if (GCFStruct_GetIdentifier(gcf, s_08143c44, &flag) != 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08143c50);
            ret = 6;
        } else if (StarRec_PAL_strcmp(flag, s_08143ab8) == 0) {
            sort = 1;
        } else if (StarRec_PAL_strcmp(flag, s_08143ac0) == 0) {
            sort = 0;
        }
    }
    if (ret == 1 && spm != 0) {
        if (GCFStruct_GetIdentifier(gcf, s_08143c94, &enc) != 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08143ca4);
            ret = 6;
        } else if (StarRec_PAL_strcmp(enc, s_08143ce8) == 0) {
            encoding = 0;
        } else if (StarRec_PAL_strcmp(enc, s_08143cf0) == 0) {
            encoding = 1;
        } else if (StarRec_PAL_strcmp(enc, s_08143cfc) == 0) {
            encoding = 3;
        } else if (StarRec_PAL_strcmp(enc, s_08143d08) == 0) {
            encoding = 2;
        } else {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08143d14);
            ret = 6;
        }
    }
    if (ret == 1 && spm != 0) {
        if ((msg = SPMMsg_Create(2)) == 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08143d48);
            ret = 6;
        } else if (nAltern == 0 || strlenMax == 0 || priority == 0 || matrixNo == 0) {
            ret = 6;
        } else if (SPMMsgAddIntParam(msg, s_08143a28, *nAltern) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08143d8c);
            ret = 6;
        } else if (SPMMsgAddIntParam(msg, s_08143a1c, *strlenMax) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08143dc4);
            ret = 6;
        } else if (SPMMsgAddIntParam(msg, s_081439d4, *priority) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08143e00);
            ret = 6;
        } else if (SPMMsgAddIntParam(msg, s_08143a6c, partMatch) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08143e38);
            ret = 6;
        } else if (SPMMsgAddIntParam(msg, s_08143c94, encoding) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08143e74);
            ret = 6;
        } else if (SPMMsgAddIntParam(msg, s_08143c44, sort) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08143eb0);
            ret = 6;
        } else if (SPMMsgAddIntParam(msg, s_08143978, *matrixNo) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08143eec);
            ret = 6;
        } else if (SPMMsgAddIntParam(msg, s_08143ac8, compare) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08143f30);
            ret = 6;
        } else if (SPMMsgAddIntParam(msg, s_08143f6c, spm->maxRecogResults) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08143f80);
            ret = 6;
        }
    }
    if (ret != 1 && msg != 0)
        SPMMsg_Free(&msg);
    if (out != 0)
        *out = msg;
    return ret;
}
