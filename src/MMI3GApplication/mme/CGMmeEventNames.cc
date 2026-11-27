/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

extern const char rs_def[] __asm__("s_09933ffc");
extern const char rs_0[] __asm__("s_0993400c");
extern const char rs_1[] __asm__("s_09934028");
extern const char rs_2[] __asm__("s_09934040");
extern const char rs_3[] __asm__("s_09934058");
extern const char rs_4[] __asm__("s_0993406c");
extern const char rs_5[] __asm__("s_09934080");
extern const char rs_6[] __asm__("s_09934090");
extern const char rs_7[] __asm__("s_099340a4");
extern const char rs_8[] __asm__("s_099340c4");

extern const char ev_31[] __asm__("s_09946f48");
extern const char ev_15[] __asm__("s_09946f60");
extern const char ev_7[] __asm__("s_09946f70");
extern const char ev_3[] __asm__("s_09946f84");
extern const char ev_1[] __asm__("s_09946f94");
extern const char ev_2[] __asm__("s_09946fa0");
extern const char ev_0[] __asm__("s_09946fb4");
extern const char ev_5[] __asm__("s_09946fc0");
extern const char ev_6[] __asm__("s_09946fd0");
extern const char ev_11[] __asm__("s_09946fe4");
extern const char ev_9[] __asm__("s_09946ff8");
extern const char ev_10[] __asm__("s_0994700c");
extern const char ev_13[] __asm__("s_09947020");
extern const char ev_14[] __asm__("s_09947038");
extern const char ev_23[] __asm__("s_09947050");
extern const char ev_19[] __asm__("s_09947064");
extern const char ev_17[] __asm__("s_0994707c");
extern const char ev_18[] __asm__("s_0994708c");
extern const char ev_21[] __asm__("s_099470a4");
extern const char ev_22[] __asm__("s_099470b8");
extern const char ev_27[] __asm__("s_099470cc");
extern const char ev_25[] __asm__("s_099470e0");
extern const char ev_26[] __asm__("s_099470f4");
extern const char ev_29[] __asm__("s_09947108");
extern const char ev_30[] __asm__("s_09947120");
extern const char ev_49[] __asm__("s_09947138");
extern const char ev_41[] __asm__("s_09947154");
extern const char ev_35[] __asm__("s_09947170");
extern const char ev_33[] __asm__("s_09947180");
extern const char ev_34[] __asm__("s_09947198");
extern const char ev_37[] __asm__("s_099471b0");
extern const char ev_36[] __asm__("s_099471cc");
extern const char ev_40[] __asm__("s_099471e0");
extern const char ev_45[] __asm__("s_099471f8");
extern const char ev_43[] __asm__("s_09947214");
extern const char ev_44[] __asm__("s_09947234");
extern const char ev_47[] __asm__("s_09947254");
extern const char ev_48[] __asm__("s_09947274");
extern const char ev_1004[] __asm__("s_0994729c");
extern const char ev_1000[] __asm__("s_099472b4");
extern const char ev_51[] __asm__("s_099472c8");
extern const char ev_50[] __asm__("s_099472e4");
extern const char ev_52[] __asm__("s_099472f8");
extern const char ev_1002[] __asm__("s_09947314");
extern const char ev_1003[] __asm__("s_09947324");
extern const char ev_1008[] __asm__("s_09947338");
extern const char ev_1006[] __asm__("s_0994734c");
extern const char ev_1007[] __asm__("s_09947360");
extern const char ev_1010[] __asm__("s_09947378");
extern const char ev_1009[] __asm__("s_0994738c");
extern const char ev_1011[] __asm__("s_099473a4");
extern const char ev_1012[] __asm__("s_099473bc");
extern const char ev_4[] __asm__("s_099473dc");
extern const char ev_42[] __asm__("s_099473ec");
extern const char ev_24[] __asm__("s_0994740c");
extern const char ev_20[] __asm__("s_09947420");
extern const char ev_12[] __asm__("s_09947438");
extern const char ev_16[] __asm__("s_0994744c");
extern const char ev_32[] __asm__("s_09947464");
extern const char ev_46[] __asm__("s_0994747c");
extern const char ev_28[] __asm__("s_0994749c");
extern const char ev_8[] __asm__("s_099474b0");
extern const char ev_1001[] __asm__("s_099474c8");
extern const char ev_1005[] __asm__("s_099474d8");
extern const char ev_def[] __asm__("s_099474f0");

extern const char dvdev_def[] __asm__("s_09932710");
extern const char dvdev_0[] __asm__("s_09932720");
extern const char dvdev_1[] __asm__("s_09932738");
extern const char dvdev_2[] __asm__("s_09932750");
extern const char dvdev_3[] __asm__("s_0993276c");
extern const char dvdev_4[] __asm__("s_0993278c");
extern const char dvdev_5[] __asm__("s_099327a4");
extern const char brev_0[] __asm__("s_09933dc8");
extern const char brev_1[] __asm__("s_09933de4");
extern const char brev_def[] __asm__("s_09933e04");

const char *dvdEventName(int event) __asm__("FUN_08f740bc");
const char *browseEventName(int event) __asm__("FUN_08f7579c");
const char *readyStateName(int state) __asm__("FUN_08f75968");
const char *eventTypeName(int type) __asm__("FUN_08f9c55c");

const char *readyStateName(int state)
{
    switch (state) {
    case 0: return rs_0;
    case 1: return rs_1;
    case 2: return rs_2;
    case 3: return rs_3;
    case 4: return rs_4;
    case 5: return rs_5;
    case 6: return rs_6;
    case 7: return rs_7;
    case 8: return rs_8;
    default: return rs_def;
    }
}

const char *eventTypeName(int type)
{
    switch (type) {
    case 31: return ev_31; // EVENT_MS_SYNCSTARTED
    case 15: return ev_15; // EVENT_MS_UPDATE
    case 7: return ev_7; // EVENT_USERMESSAGE
    case 3: return ev_3; // EVENT_PLAYLIST
    case 1: return ev_1; // EVENT_TIME
    case 2: return ev_2; // EVENT_FILECHANGE
    case 0: return ev_0; // EVENT_NONE
    case 5: return ev_5; // EVENT_FINISHED
    case 6: return ev_6; // EVENT_COPY_FINISHED
    case 11: return ev_11; // EVENT_SCANCHANGE
    case 9: return ev_9; // EVENT_REPEATCHANGE
    case 10: return ev_10; // EVENT_RANDOMCHANGE
    case 13: return ev_13; // EVENT_MS_1PASSCOMPLETE
    case 14: return ev_14; // EVENT_MS_SYNCCOMPLETE
    case 23: return ev_23; // EVENT_SYNC_ERROR
    case 19: return ev_19; // EVENT_MS_SYNCFIRSTID
    case 17: return ev_17; // EVENT_SHUTDOWN
    case 18: return ev_18; // EVENT_SHUTDOWN_COMPLETE
    case 21: return ev_21; // EVENT_AUTOPAUSED
    case 22: return ev_22; // EVENT_PLAY_ERROR
    case 27: return ev_27; // EVENT_COPY_COMPLETE
    case 25: return ev_25; // EVENT_COPY_STARTED
    case 26: return ev_26; // EVENT_COPY_SKIPPED
    case 29: return ev_29; // EVENT_MS_SYNCABORTED
    case 30: return ev_30; // EVENT_MS_SYNCSKIPPED
    case 49: return ev_49; // EVENT_MS_METADATA_LICENSING
    case 41: return ev_41; // EVENT_METADATA_AVAILABLE
    case 35: return ev_35; // EVENT_DVDSTATUS
    case 33: return ev_33; // EVENT_MS_3PASSCOMPLETE
    case 34: return ev_34; // EVENT_MS_SYNCPENDING
    case 37: return ev_37; // EVENT_TRACKSESSIONCHANGE
    case 36: return ev_36; // EVENT_VIDEOSTATUS
    case 40: return ev_40; // EVENT_MS_STATECHANGE
    case 45: return ev_45; // EVENT_FINISHED_WITH_ERROR
    case 43: return ev_43; // EVENT_TRACKSESSIONVIEW_COMPLETE
    case 44: return ev_44; // EVENT_TRACKSESSIONVIEW_INVALID
    case 47: return ev_47; // EVENT_MS_SYNC_FOLDER_COMPLETE
    case 48: return ev_48; // EVENT_MS_SYNC_FOLDER_CONTENTS_COMPLETE
    case 1004: return ev_1004; // MSG_INFO_AUDIOFORMAT
    case 1000: return ev_1000; // MSG_CONNECTSTATE
    case 51: return ev_51; // EVENT_MS_DETECTION_ENABLED
    case 50: return ev_50; // EVENT_PLAY_WARNING
    case 52: return ev_52; // EVENT_MS_DETECTION_DISABLED
    case 1002: return ev_1002; // MSG_DVDPOSITION
    case 1003: return ev_1003; // MSG_SUPPORTUPDATE
    case 1008: return ev_1008; // MSG_INFO_SUBTITLES
    case 1006: return ev_1006; // MSG_INFO_DVDSTATUS
    case 1007: return ev_1007; // MSG_INFO_AUDIOSTREAMS
    case 1010: return ev_1010; // MSG_INFO_REGIONCODE
    case 1009: return ev_1009; // MSG_INFO_VIDEOANGLES
    case 1011: return ev_1011; // MSG_INFO_DVDMENUENTERED
    case 1012: return ev_1012; // MSG_INFO_REQUIREDPARENTALLEVEL
    case 4: return ev_4; // EVENT_PLAYSTATE
    case 42: return ev_42; // EVENT_TRACKSESSIONVIEW_UPDATE
    case 24: return ev_24; // EVENT_COPY_ERROR
    case 20: return ev_20; // EVENT_AUTOPAUSECHANGE
    case 12: return ev_12; // EVENT_BROWSE_UPDATE
    case 16: return ev_16; // EVENT_BROWSE_COMPLETE
    case 32: return ev_32; // EVENT_MS_2PASSCOMPLETE
    case 46: return ev_46; // EVENT_MS_SYNC_FOLDER_STARTED
    case 28: return ev_28; // EVENT_COPY_DISABLED
    case 8: return ev_8; // EVENT_OUTPUTATTRCHANGE
    case 1001: return ev_1001; // MSG_MME_DEAD
    case 1005: return ev_1005; // MSG_INFO_VIDEOFORMAT
    default: return ev_def; // EVENT_???
    }
}

const char *dvdEventName(int event)
{
    switch (event) {
    case 0: return dvdev_0;
    case 1: return dvdev_1;
    case 2: return dvdev_2;
    case 3: return dvdev_3;
    case 4: return dvdev_4;
    case 5: return dvdev_5;
    default: return dvdev_def;
    }
}

const char *browseEventName(int event)
{
    switch (event) {
    case 0: return brev_0;
    case 1: return brev_1;
    default: return brev_def;
    }
}
