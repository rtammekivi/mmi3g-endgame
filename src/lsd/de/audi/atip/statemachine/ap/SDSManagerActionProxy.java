/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.statemachine.ap;

import de.audi.atip.statemachine.ActionProxy;

public interface SDSManagerActionProxy
extends ActionProxy {
    public static final int COLOR_SCHEME_GREEN = 0;
    public static final int COLOR_SCHEME_BLUE = 1;
    public static final int COLOR_SCHEME_ORANGE = 2;
    public static final int SYSTEM_VIDEO_DEFAULT = -1;
    public static final int SYSTEM_VIDEO_ADDB = 0;
    public static final int SYSTEM_VIDEO_MAP = 1;
    public static final int SYSTEM_VIDEO_MEDIA = 2;
    public static final int SYSTEM_VIDEO_MEDIA_ALBUMS = 3;
    public static final int SYSTEM_VIDEO_MEDIA_ARTISTS = 4;
    public static final int SYSTEM_VIDEO_MEDIA_AUDIOBOOKS = 5;
    public static final int SYSTEM_VIDEO_MEDIA_COMPOSERS = 6;
    public static final int SYSTEM_VIDEO_MEDIA_GENRES = 7;
    public static final int SYSTEM_VIDEO_MEDIA_INFO = 8;
    public static final int SYSTEM_VIDEO_MEDIA_JUKEBOX = 9;
    public static final int SYSTEM_VIDEO_MEDIA_MOVIES = 10;
    public static final int SYSTEM_VIDEO_MEDIA_PICTURES = 11;
    public static final int SYSTEM_VIDEO_MEDIA_PLAYLISTS = 12;
    public static final int SYSTEM_VIDEO_MEDIA_SONGS = 13;
    public static final int SYSTEM_VIDEO_MEDIA_VOICE_MEMOS = 14;
    public static final int SYSTEM_VIDEO_NAVI = 15;
    public static final int SYSTEM_VIDEO_NAVI_DEST_FORM = 16;
    public static final int SYSTEM_VIDEO_NAVI_POI_AREA = 17;
    public static final int SYSTEM_VIDEO_NAVI_ROUTE_LIST = 18;
    public static final int SYSTEM_VIDEO_NAVI_TMC = 19;
    public static final int SYSTEM_VIDEO_PHONE = 20;
    public static final int SYSTEM_VIDEO_PHONE_ANSWERED_CALLS = 21;
    public static final int SYSTEM_VIDEO_PHONE_LAST_CALLS = 22;
    public static final int SYSTEM_VIDEO_PHONE_MISSED_CALLS = 23;
    public static final int SYSTEM_VIDEO_PHONE_NUMBER_SPELLER = 24;
    public static final int SYSTEM_VIDEO_PHONE_PIN_SPELLER = 25;
    public static final int SYSTEM_VIDEO_TUNER = 26;
    public static final int SYSTEM_VIDEO_TUNER_AM = 27;
    public static final int SYSTEM_VIDEO_TUNER_DAB = 28;
    public static final int SYSTEM_VIDEO_TUNER_FM = 29;
    public static final int SYSTEM_VIDEO_TUNER_MEMORYLIST = 30;
    public static final int SYSTEM_VIDEO_TUNER_SAT = 31;
    public static final int SYSTEM_VIDEO_TUNER_STATIONLIST = 32;
    public static final int SYSTEM_VIDEO_TV = 33;
    public static final int SYSTEM_VIDEO_ADDB_ADDRESS_LIST = 34;
    public static final int SYSTEM_VIDEO_ADDB_DETAIL = 35;
    public static final int SYSTEM_VIDEO_ADDB_LIST = 36;
    public static final int SYSTEM_VIDEO_MEDIA_LIST = 37;
    public static final int SYSTEM_VIDEO_NAVI_ADD_DEST_FORM = 38;
    public static final int SYSTEM_VIDEO_NAVI_LAST_DESTINATION = 39;
    public static final int SYSTEM_VIDEO_NAVI_TOP_DESTINATION = 40;
    public static final int SYSTEM_VIDEO_NAVI_ALTERNATIVE_ROUTE = 41;
    public static final int SYSTEM_VIDEO_MAP_IMPERIAL_UK = 42;
    public static final int SYSTEM_VIDEO_MAP_IMPERIAL_US = 43;
    public static final int SYSTEM_VIDEO_MAP_METRIC = 44;
    public static final int SYSTEM_VIDEO_NAVI_DEMO_MODE = 45;
    public static final int SYSTEM_VIDEO_NAVI_MAPCODE_SPELLER = 46;
    public static final int SYSTEM_VIDEO_TUNER_DAB_SLIDESHOW = 56;
    public static final int SYSTEM_VIDEO_TUNER_DAB_WEB = 57;
    public static final int SYSTEM_VIDEO_TUNER_RADIO_TEXT = 58;
    public static final int SYSTEM_VIDEO_POSTTRAINING_ACTION = 59;
    public static final int SYSTEM_VIDEO_POSTTRAINING_FAILED = 60;
    public static final int SYSTEM_VIDEO_POSTTRAINING_SUCCESSFUL = 61;
    public static final int SYSTEM_VIDEO_NAVI_ADB_LIST = 48;
    public static final int SYSTEM_VIDEO_PHONE_ADB_LIST = 49;
    public static final int SYSTEM_VIDEO_NAVI_VICS_FIGURE_INFO = 47;
    public static final int SYSTEM_VIDEO_NAVI_VICS_TEXT = 54;
    public static final int SYSTEM_VIDEO_NAVI_VICS_TRAFFIC_JAM = 55;

    public void enterVideoContext(int var1);

    public void exitVideoContext(int var1);

    public void enterActiveContextAddb();

    public void exitActiveContextAddb();

    public void enterActiveContextMedia();

    public void exitActiveContextMedia();

    public void enterActiveContextNavi();

    public void exitActiveContextNavi();

    public void enterActiveContextNaviTMC();

    public void exitActiveContextNaviTMC();

    public void enterActiveContextPhone();

    public void exitActiveContextPhone();

    public void enterActiveContextPhoneAnsweredCalls();

    public void exitActiveContextPhoneAnsweredCalls();

    public void enterActiveContextPhoneLastCalls();

    public void exitActiveContextPhoneLastCalls();

    public void enterActiveContextPhoneMissedCalls();

    public void exitActiveContextPhoneMissedCalls();

    public void enterActiveContextPhoneNumberSpeller();

    public void exitActiveContextPhoneNumberSpeller();

    public void enterActiveContextPhonePINSpeller();

    public void exitActiveContextPhonePINSpeller();

    public void enterActiveContextTuner();

    public void exitActiveContextTuner();

    public void enterActiveContextTunerAM();

    public void exitActiveContextTunerAM();

    public void enterActiveContextTunerDAB();

    public void exitActiveContextTunerDAB();

    public void enterActiveContextTunerFM();

    public void exitActiveContextTunerFM();

    public void enterActiveContextTunerSAT();

    public void exitActiveContextTunerSAT();

    public void enterActiveContextTunerStationlist();

    public void exitActiveContextTunerStationlist();

    public void enterActiveContextTunerStationlistAM();

    public void exitActiveContextTunerStationlistAM();

    public void enterActiveContextTunerStationlistDAB();

    public void exitActiveContextTunerStationlistDAB();

    public void enterActiveContextTunerStationlistFM();

    public void exitActiveContextTunerStationlistFM();

    public void enterActiveContextTunerStationlistSAT();

    public void exitActiveContextTunerStationlistSAT();

    public void enterActiveContextMediaTV();

    public void exitActiveContextMediaTV();

    public void enterActiveContextNaviMap();

    public void exitActiveContextNaviMap();

    public int retrieveVideoContext();

    public void stop();

    public void resetVideoContext();

    public boolean isADBContext(int var1);

    public boolean isMediaContext(int var1);

    public boolean isMapContext(int var1);

    public boolean isNaviContext(int var1);

    public boolean isPhoneContext(int var1);

    public boolean isTunerContext(int var1);

    public boolean isTMCContext(int var1);

    public boolean isTVContext(int var1);

    public void flushStorage();
}

