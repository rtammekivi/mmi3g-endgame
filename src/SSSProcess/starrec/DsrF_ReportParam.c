/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

void DsrF_ReportParam(int handle, unsigned int param, const char *text) __asm__("FUN_080a9100");

void DsrF_ReportParam(int handle, unsigned int param, const char *text)
{
    const char *name = "unknown enum DsrParamID";
    char *out;

    switch (param) {
    case 0:
        name = "DSRP_NONE";
        break;
    case 1:
        name = "DSRI_INFO";
        break;
    case 2:
        name = "DSRH_DSLK";
        break;
    case 3:
        name = "DSRP_LICENSE";
        break;
    case 256:
        name = "DSRP_BASE_DIR";
        break;
    case 257:
        name = "DSRP_BASIC_CFG_FN";
        break;
    case 258:
        name = "DSRP_APP_CFG_FN";
        break;
    case 259:
        name = "DSRP_REC_MODE_S";
        break;
    case 260:
        name = "DSRP_REC_MODE_I";
        break;
    case 261:
        name = "DSRP_SUBSET_S";
        break;
    case 262:
        name = "DSRP_SUBSET_I";
        break;
    case 263:
        name = "DSRP_INITIAL_TIMEOUT";
        break;
    case 264:
        name = "DSRP_MAX_UTTERANCE_LEN";
        break;
    case 265:
        name = "DSRP_KEEP_VOICE_ENROLLMENT";
        break;
    case 266:
        name = "DSRP_KEEP_TEXT_ENROLLMENT";
        break;
    case 267:
        name = "DSRP_WORD_PAUSE";
        break;
    case 268:
        name = "DSRP_SENSITIVITY";
        break;
    case 269:
        name = "DSRP_MAX_WORD_LEN";
        break;
    case 270:
        name = "DSRP_RECORD_PROMPT";
        break;
    case 271:
        name = "DSRP_ECHO_CANCEL";
        break;
    case 272:
        name = "DSRP_GARBAGE_FILTER";
        break;
    case 273:
        name = "DSRP_RECORD_PRIMARY_SIGNAL";
        break;
    case 274:
        name = "DSRP_RECORD_REFERENCE_SIGNAL";
        break;
    case 275:
        name = "DSRP_RECORD_CLEARED_SIGNAL";
        break;
    case 276:
        name = "DSRP_NBEST";
        break;
    case 277:
        name = "DSRP_UDP";
        break;
    case 280:
        name = "DSRP_IPA_TRANSCRIPTION";
        break;
    case 281:
        name = "DSRP_NOISE_REDUCTION";
        break;
    case 282:
        name = "DSRP_ENROL_SPELLED_PARTS";
        break;
    case 289:
        name = "DSRP_ENROL_SPELLED_CASED";
        break;
    case 290:
        name = "DSRP_ENROL_SPELLED_DIGITS";
        break;
    case 283:
        name = "DSRP_SLOPPY_ENROLL_REJECT";
        break;
    case 287:
        name = "DSRP_COMPUTE_PITCH";
        break;
    case 288:
        name = "DSRP_START_RECOG_DELAY";
        break;
    case 512:
        name = "DSRP_REC_ID";
        break;
    case 513:
        name = "DSRP_REC_SAMP_FREQ";
        break;
    case 514:
        name = "DSRP_INP_SAMP_FREQ";
        break;
    case 515:
        name = "DSRP_REC_LANGUAGES";
        break;
    case 516:
        name = "DSRP_RULE_NAMES";
        break;
    case 517:
        name = "DSRP_WORD_CNT";
        break;
    case 518:
        name = "DSRP_VE_RULE_NAMES";
        break;
    case 519:
        name = "DSRP_TE_RULE_NAMES";
        break;
    case 520:
        name = "DSRP_PATTERN_CNT";
        break;
    case 521:
        name = "DSRP_ENROLLED_PATTERN_CNT";
        break;
    case 522:
        name = "DSRP_AVAILABLE_PATTERN_NR";
        break;
    case 523:
        name = "DSRP_SPM_ID";
        break;
    case 524:
        name = "DSRP_ENROLLED_PATTERN_IDX";
        break;
    case 525:
        name = "DSRP_LANGUAGE";
        break;
    case 526:
        name = "DSRP_PROMPTVOLUMESCALE";
        break;
    case 527:
        name = "DSRP_PHONETICENCODING";
        break;
    case 528:
        name = "DSRP_RESETACOUSTIC";
        break;
    case 529:
        name = "DSRP_GRAMMARFONT";
        break;
    case 292:
        name = "DSRP_GENERATE_VE_RESULT";
        break;
    case 291:
        name = "DSRP_DISABLE_SPEAKERADAPTION";
        break;
    case 294:
        name = "DSRP_PHRASE_PROLONG";
        break;
    case 295:
        name = "DSRP_EXTEND_SEGMENTATION";
        break;
    case 530:
        name = "DSRP_ORTHO4G2PIGNORESTRINGS";
        break;
    case 296:
        name = "DSRP_FORCE_SEGMENTATION_FLAG";
        break;
    case 297:
        name = "DSRP_READCFGATONCE";
        break;
    case 310:
        name = "DSRP_G2PSPECIALLANG";
        break;
    case 1024:
        name = "1024";
        break;
    case 1025:
        name = "1025";
        break;
    case 278:
        name = "278";
        break;
    case 279:
        name = "279";
        break;
    case 284:
        name = "284";
        break;
    case 285:
        name = "285";
        break;
    case 286:
        name = "286";
        break;
    case 293:
        name = "293";
        break;
    case 304:
        name = "304";
        break;
    case 30000:
        name = "30000";
        break;
    case 30001:
        name = "30001";
        break;
    case 30002:
        name = "30002";
        break;
    case 30005:
        name = "30005";
        break;
    case 30006:
        name = "30006";
        break;
    case 30007:
        name = "30007";
        break;
    case 30008:
        name = "30008";
        break;
    case 30020:
        name = "30020";
        break;
    case 30021:
        name = "30021";
        break;
    case 30022:
        name = "30022";
        break;
    case 30023:
        name = "30023";
        break;
    case 30024:
        name = "30024";
        break;
    }
    out = StarRec_PAL_strcat(StarRec_PAL_strcat(StarRec_PAL_strcpy(DSR_handles[handle]->message, "error: enum DsrParamID <"), name), ">");
    if (text != 0 && StarRec_PAL_strlen(text) != 0) {
        char sep[] = " ";

        if (StarRec_PAL_strlen(out) + StarRec_PAL_strlen(text) + 2 < sizeof(DSR_handles[handle]->message) - 2) {
            StarRec_PAL_strcat(StarRec_PAL_strcat(out, sep), text);
        }
    }
}

__asm__(".global s_0815f150\n\t.set s_0815f150, .LC83");
