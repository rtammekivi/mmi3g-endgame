/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.media;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;
import org.dsi.ifc.media.ListEntry;

public interface DSIMedia
extends DSIGlobal {
    public static final int VERSION_MAJOR = 4;
    public static final int VERSION_MINOR = 6;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_SYNCEDFILESSINCEACTIVATION = 1;
    public static final int ATTR_PARENTALML = 2;
    public static final int ATTR_VIDEOFORMAT = 3;
    public static final int ATTR_VIDEONORM = 4;
    public static final int ATTR_CMDBLOCKINGMASK = 5;
    public static final int ATTR_PREFERREDLANGUAGE = 6;
    public static final int ATTR_NUMVIDEOANGLES = 7;
    public static final int ATTR_PLAYBACKMODELIST = 8;
    public static final int ATTR_PLAYBACKMODE = 9;
    public static final int ATTR_BROWSEMODE = 10;
    public static final int ATTR_CONTENTFILTER = 11;
    public static final int ATTR_LOADERSTATE = 12;
    public static final int ATTR_PLAYBACKSTATE = 13;
    public static final int ATTR_ACTIVEMEDIA = 14;
    public static final int ATTR_ACTIVEPLAYINGFOLDER = 15;
    public static final int ATTR_ACTIVEBROWSINGFOLDER = 16;
    public static final int ATTR_MEDIALIST = 17;
    public static final int ATTR_CAPABILITIES = 18;
    public static final int ATTR_DEVICELIST = 19;
    public static final int ATTR_PLAYPOSITION = 20;
    public static final int ATTR_LISTSIZE = 21;
    public static final int ATTR_ACTIVEVIDEOANGLE = 22;
    public static final int ATTR_AUDIOSTREAMLIST = 23;
    public static final int ATTR_ACTIVEAUDIOSTREAM = 24;
    public static final int ATTR_SUBTITLELIST = 25;
    public static final int ATTR_ACTIVESUBTITLE = 26;
    public static final int DVDEVENT_UNKNOWN = 0;
    public static final int DVDEVENT_MENU_SELECTION = 1;
    public static final int PLAYMODETAG_ALBUM = 1;
    public static final int PLAYMODETAG_ARTIST = 2;
    public static final int PLAYMODETAG_GENRE = 3;
    public static final int PLAYMODETAG_RATING = 4;
    public static final int PLAYMODEFLAG_REPEAT = 1;
    public static final int PLAYMODEFLAG_SHUFFLE = 2;
    public static final int PLAYBACKSCOPE_FILE = 1;
    public static final int PLAYBACKSCOPE_DEVICE = 2;
    public static final int PLAYBACKSCOPE_MEDIUM = 3;
    public static final int PLAYBACKSCOPE_LIST = 4;
    public static final int PLAYBACKSCOPE_SUBDIRECTORY = 5;
    public static final int ENTRYFLAG_NOENTRIES = 1;
    public static final int ENTRYFLAG_DRM = 2;
    public static final int ENTRYFLAG_CORRUPT = 4;
    public static final int ENTRYFLAG_DEADLINK = 8;
    public static final int ENTRYFLAG_INTERNATIONALIZABLE = 16;
    public static final int ENTRYFLAG_SELECTED = 32;
    public static final int ENTRYFLAG_PARTIAL = 64;
    public static final int CMD_BLOCK_NONE = 0;
    public static final int CMD_BLOCK_TIME_PLAY_SEARCH = 1;
    public static final int CMD_BLOCK_PTT_PLAY_SEARCH = 2;
    public static final int CMD_BLOCK_TITLE_SEARCH = 4;
    public static final int CMD_BLOCK_STOP = 8;
    public static final int CMD_BLOCK_GO_UP = 16;
    public static final int CMD_BLOCK_TIME_PTT_SEARCH = 32;
    public static final int CMD_BLOCK_PREV_TOP_PG_SEARCH = 64;
    public static final int CMD_BLOCK_NEXT_PG_SEARCH = 128;
    public static final int CMD_BLOCK_FORWARD_SCAN = 256;
    public static final int CMD_BLOCK_BACKWARD_SCAN = 512;
    public static final int CMD_BLOCK_MENU_CALL_TITLE = 1024;
    public static final int CMD_BLOCK_MENU_CALL_ROOT = 2048;
    public static final int CMD_BLOCK_MENU_CALL_SUB_PICTURE = 4096;
    public static final int CMD_BLOCK_MENU_CALL_AUDIO = 8192;
    public static final int CMD_BLOCK_MENU_CALL_ANGLE = 16384;
    public static final int CMD_BLOCK_MENU_CALL_PTT = 32768;
    public static final int CMD_BLOCK_RESUME = 65536;
    public static final int CMD_BLOCK_BUTTON = 131072;
    public static final int CMD_BLOCK_STILL_OFF = 262144;
    public static final int CMD_BLOCK_PAUSE_ON = 524288;
    public static final int CMD_BLOCK_AUDIO_CHANGE = 0x100000;
    public static final int CMD_BLOCK_SUB_PICTURE_CHANGE = 0x200000;
    public static final int CMD_BLOCK_ANGLE_CHANGE = 0x400000;
    public static final int CMD_BLOCK_KARAOKE_CHANGE = 0x800000;
    public static final int CMD_BLOCK_VIDEO_CHANGE = 0x1000000;
    public static final int LOADERSTATE_INVALID = -1;
    public static final int LOADERSTATE_LOAD = 1;
    public static final int LOADERSTATE_IDLE = 2;
    public static final int PLAYBACKSTATE_INVALID = 0;
    public static final int PLAYBACKSTATE_READY_TO_PLAY = 1;
    public static final int PLAYBACKSTATE_NOT_READY_TO_PLAY = 2;
    public static final int PLAYBACKSTATE_PLAYING = 3;
    public static final int PLAYBACKSTATE_STOPPED = 4;
    public static final int PLAYBACKSTATE_PAUSED = 5;
    public static final int PLAYBACKSTATE_SEEK_SLOWFW = 6;
    public static final int PLAYBACKSTATE_SEEK_SLOWBW = 7;
    public static final int PLAYBACKSTATE_SEEK_FASTFW = 8;
    public static final int PLAYBACKSTATE_SEEK_FASTBW = 9;
    public static final int PLAYBACKSTATE_PLAYING_MENU = 10;
    public static final int PLAYBACKSTATE_STOPPED_WITH_ERROR = 11;
    public static final int PLAYBACKSTATE_MENU_SELECT = 12;
    public static final int DIRECTION_FW = 0;
    public static final int DIRECTION_BW = 1;
    public static final int SKIP_NEXT_ENTRY = 0;
    public static final int SKIP_PREV_TRACK = 1;
    public static final int SKIP_BEGIN_ENTRY = 2;
    public static final int SKIP_NEXT_FOLDER = 3;
    public static final int SKIP_PREV_FOLDER = 4;
    public static final int MENUCMD_MENU_TITLE = 0;
    public static final int MENUCMD_MENU_ROOT = 1;
    public static final int MENUCMD_MENU_ENTER = 2;
    public static final int MENUCMD_MENU_UP = 3;
    public static final int MENUCMD_MENU_DOWN = 4;
    public static final int MENUCMD_MENU_RIGHT = 5;
    public static final int MENUCMD_MENU_LEFT = 6;
    public static final int MENUCMD_MENU_BACK = 7;
    public static final int MENUCMD_MENU_NEXTCHAPTER = 8;
    public static final int MENUCMD_MENU_PREVIOUSCHAPTER = 9;
    public static final int VIDEONORM_UNKNOWN = 0;
    public static final int VIDEONORM_PAL = 1;
    public static final int VIDEONORM_NTSC = 2;
    public static final int VIDEONORM_AUTO = 3;
    public static final int VIDEOFORMAT_UNKNOWN = 0;
    public static final int VIDEOFORMAT_4_BY_3_STANDARD = 1;
    public static final int VIDEOFORMAT_16_BY_9_WIDESCREEN = 2;
    public static final int VIDEOFORMAT_14_BY_9_ZOOM = 3;
    public static final int VIDEOFORMAT_47_BY_20_CINEMASCOPE = 4;
    public static final int VIDEOFORMAT_AUTOMATIC = 5;
    public static final int PLAYBACKRATE_INVALID = -1;
    public static final int PLAYBACKRATE_2X = 1;
    public static final int PLAYBACKRATE_4X = 2;
    public static final int PLAYBACKRATE_6X = 3;
    public static final int PLAYBACKRATE_8X = 4;
    public static final int PLAYBACKRATE_12X = 5;
    public static final int PLAYBACKRATE_16X = 6;
    public static final int PLAYBACKRATE_32X = 7;
    public static final int PLAYBACKRATE_1BY2X = 8;
    public static final int PLAYBACKRATE_1BY4X = 9;
    public static final int PLAYBACKRATE_1BY6X = 10;
    public static final int PLAYBACKRATE_1BY8X = 11;
    public static final int PLAYBACKRATE_1BY12X = 12;
    public static final int PLAYBACKRATE_1BY16X = 13;
    public static final int PLAYBACKRATE_1BY32X = 14;
    public static final int BROWSEMODE_RAW = 0;
    public static final int BROWSEMODE_CONTENT = 1;
    public static final int DEVICETYPE_HDD = 0;
    public static final int DEVICETYPE_SD = 1;
    public static final int DEVICETYPE_USB = 2;
    public static final int DEVICETYPE_DVDINT = 3;
    public static final int DEVICETYPE_CDINT = 4;
    public static final int DEVICETYPE_CDC = 5;
    public static final int DEVICETYPE_DVDC = 6;
    public static final int DEVICETYPE_MDC = 7;
    public static final int DEVICETYPE_AUX = 8;
    public static final int DEVICETYPE_WLAN = 9;
    public static final int DEVICETYPE_BT = 10;
    public static final int DEVICETYPE_AUX_AV = 11;
    public static final int DEVICEFLAGS_COOPERATIVE = 1;
    public static final int DEVICEFLAGS_EXCLUSIVE = 2;
    public static final int DEVICEFLAGS_ERROR = 4;
    public static final int DEVICEFLAGS_UNAVAILABLE = 8;
    public static final int DEVICEFLAGS_OVERTEMP = 16;
    public static final int DEVICEFLAGS_UNDERTEMP = 32;
    public static final int RESOURCES_NONE = 0;
    public static final int RESOURCES_CTHANDLER = 1;
    public static final int MEDIAFLAG_NOPLAYABLEFILES = 1;
    public static final int MEDIAFLAG_BUSY = 2;
    public static final int MEDIAFLAG_PASS_1_COMPLETED = 4;
    public static final int MEDIAFLAG_PASS_ALL_COMPLETED = 8;
    public static final int MEDIAFLAG_IMPORT_RUNNING = 16;
    public static final int MEDIAFLAG_INVALID_REGIONCODE = 32;
    public static final int MEDIAFLAG_PML_BLOCKED = 64;
    public static final int MEDIAFLAG_PML_RESTRICTED = 128;
    public static final int MEDIAFLAG_ERROR = 256;
    public static final int MEDIAFLAG_PLAYBACK = 512;
    public static final int MEDIAFLAG_NO_CONTENT = 1024;
    public static final int MEDIAFLAG_UNREADABLE = 2048;
    public static final int MEDIAFLAG_COPY_PROTECTED = 4096;
    public static final int MEDIAFLAG_READ_ONLY = 8192;
    public static final int MEDIAFLAG_PASS_1_RUNNING = 16384;
    public static final int MEDIAFLAG_PASS_2_RUNNING = 32768;
    public static final int MEDIATYPE_UNKNOWN = 0;
    public static final int MEDIATYPE_CDAUDIO = 1;
    public static final int MEDIATYPE_DVDAUDIO = 2;
    public static final int MEDIATYPE_DVDVIDEO = 3;
    public static final int MEDIATYPE_VCD = 4;
    public static final int MEDIATYPE_CDROM = 5;
    public static final int MEDIATYPE_DVDROM = 6;
    public static final int MEDIATYPE_FILESYSTEM = 7;
    public static final int MEDIATYPE_RAW = 8;
    public static final int MEDIATYPE_RCP = 9;
    public static final int MEDIATYPE_EMPTY = 10;
    public static final int MEDIATYPE_UNREADABLE = 11;
    public static final int MEDIATYPE_LOADING = 12;
    public static final int MEDIATYPE_SVCD = 13;
    public static final int MEDIATYPE_UNSUPPORTED = 14;
    public static final int MEDIATYPE_OVERCURRENT = 15;
    public static final int CONTENTTYPE_UNKNOWN = 0;
    public static final int CONTENTTYPE_AUDIO = 1;
    public static final int CONTENTTYPE_VIDEO = 2;
    public static final int CONTENTTYPE_IMAGE = 3;
    public static final int CONTENTTYPE_FOLDER = 4;
    public static final int CONTENTTYPE_PLAYLIST = 5;
    public static final int CONTENTTYPE_PLAYLIST_FOLDER = 6;
    public static final int CONTENTTYPE_AUDIO_FOLDER = 7;
    public static final int CONTENTTYPE_VIDEO_FOLDER = 8;
    public static final int CONTENTTYPE_IMAGE_FOLDER = 9;
    public static final int CONTENTTYPE_VOICEMEMO = 10;
    public static final int CONTENTTYPE_VOICEMEMO_FOLDER = 11;
    public static final int CONTENTTYPE_SELECTCONTROL = 12;
    public static final int AUDIOCODINGFORMAT_UNKNOWN = -1;
    public static final int AUDIOCODINGFORMAT_DOLBYAC3 = 0;
    public static final int AUDIOCODINGFORMAT_RESERVED = 1;
    public static final int AUDIOCODINGFORMAT_MPEG = 2;
    public static final int AUDIOCODINGFORMAT_MPEGEXT = 3;
    public static final int AUDIOCODINGFORMAT_LPCM = 4;
    public static final int AUDIOCODINGFORMAT_RESERVED1 = 5;
    public static final int AUDIOCODINGFORMAT_DTS = 6;
    public static final int AUDIOCODINGFORMAT_SDDS = 7;
    public static final int AUDIOCODINGFORMAT_MLP = 8;
    public static final int AUDIOSTREAMEXTENSION_NOTSPECIFIED = 0;
    public static final int AUDIOSTREAMEXTENSION_NORMALCAPTION = 1;
    public static final int AUDIOSTREAMEXTENSION_VISUALLYIMPAIRED = 2;
    public static final int AUDIOSTREAMEXTENSION_DIRECTORSCOMMENT1 = 3;
    public static final int AUDIOSTREAMEXTENSION_DIRECTORSCOMMENT2 = 4;
    public static final int RESETMODE_FACTORYSETTINGS = 0;
    public static final int RESETMODE_DATABASE = 1;
    public static final int RESETMODE_SETTINGSANDDATABASE = 2;
    public static final int RESETMODE_COMPLETE = 3;
    public static final short RT_SETPLAYBACKMODE = 1000;
    public static final short RT_SETPREFERREDLANGUAGE = 1001;
    public static final short RT_SETVIDEONORM = 1002;
    public static final short RT_SETRATING = 1003;
    public static final short RT_SETPARENTALML = 1004;
    public static final short RT_REQUESTFULLYQUALIFIEDNAME = 1005;
    public static final short RT_GRANTTEMPPMLREQUEST = 1006;
    public static final short RT_DENYTEMPPMLREQUEST = 1007;
    public static final short RT_ENABLECONTENTFILTER = 1008;
    public static final short RT_SETBROWSEMODE = 1009;
    public static final short RT_SETENTRY = 1010;
    public static final short RT_PLAY = 1011;
    public static final short RT_RESUME = 1012;
    public static final short RT_PAUSE = 1013;
    public static final short RT_STOP = 1014;
    public static final short RT_SEEK = 1015;
    public static final short RT_SKIP = 1016;
    public static final short RT_SETACTIVEMEDIA = 1017;
    public static final short RT_CHANGEFOLDER = 1018;
    public static final short RT_LOADDISC = 1019;
    public static final short RT_EJECTDISC = 1020;
    public static final short RT_REQUESTLIST = 1021;
    public static final short RT_EXECUTEMENUCMD = 1022;
    public static final short RT_SETVIDEOANGLE = 1023;
    public static final short RT_SETAUDIOSTREAM = 1024;
    public static final short RT_SETVIDEOFORMAT = 1025;
    public static final short RT_SETSUBTITLELANGUAGE = 1026;
    public static final short RT_REQUESTDETAILINFO = 1027;
    public static final short RT_REQUESTRESETFACTORYSETTINGS = 1028;
    public static final short RT_REQUESTSTILLSKIP = 1029;
    public static final short RP_RESPONSECMDBLOCKED = 2000;
    public static final short RP_RESPONSERATING = 2001;
    public static final short RP_RESPONSEFULLYQUALIFIEDNAME = 2002;
    public static final short RP_RESPONSETEMPPMLREQUEST = 2003;
    public static final short RP_RESPONSELIST = 2004;
    public static final short RP_RESPONSEDETAILINFO = 2005;
    public static final short RP_RESPONSERESETFACTORYSETTINGS = 2006;
    public static final short RP_RESPONSEDVDEVENT = 2007;

    public void setPlaybackMode(int var1) throws DSINonFatalException, DSIFatalException;

    public void setPreferredLanguage(String var1) throws DSINonFatalException, DSIFatalException;

    public void setVideoNorm(int var1) throws DSINonFatalException, DSIFatalException;

    public void setRating(long var1, long var3) throws DSINonFatalException, DSIFatalException;

    public void setParentalML(long var1) throws DSINonFatalException, DSIFatalException;

    public void requestFullyQualifiedName(long var1) throws DSINonFatalException, DSIFatalException;

    public void grantTempPMLRequest() throws DSINonFatalException, DSIFatalException;

    public void denyTempPMLRequest() throws DSINonFatalException, DSIFatalException;

    public void enableContentFilter(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setBrowseMode(int var1) throws DSINonFatalException, DSIFatalException;

    public void setEntry(long var1, int var3) throws DSINonFatalException, DSIFatalException;

    public void play() throws DSINonFatalException, DSIFatalException;

    public void resume() throws DSINonFatalException, DSIFatalException;

    public void pause() throws DSINonFatalException, DSIFatalException;

    public void stop() throws DSINonFatalException, DSIFatalException;

    public void seek(int var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void skip(int var1) throws DSINonFatalException, DSIFatalException;

    public void setActiveMedia(long var1, long var3) throws DSINonFatalException, DSIFatalException;

    public void changeFolder(ListEntry[] var1) throws DSINonFatalException, DSIFatalException;

    public void loadDisc(long var1, long var3) throws DSINonFatalException, DSIFatalException;

    public void ejectDisc(long var1, long var3) throws DSINonFatalException, DSIFatalException;

    public void requestList(long var1, int var3, int var4, long var5) throws DSINonFatalException, DSIFatalException;

    public void executeMenuCmd(int var1) throws DSINonFatalException, DSIFatalException;

    public void setVideoAngle(long var1) throws DSINonFatalException, DSIFatalException;

    public void setAudioStream(long var1) throws DSINonFatalException, DSIFatalException;

    public void setVideoFormat(int var1) throws DSINonFatalException, DSIFatalException;

    public void setSubtitleLanguage(long var1) throws DSINonFatalException, DSIFatalException;

    public void requestDetailInfo(long var1) throws DSINonFatalException, DSIFatalException;

    public void requestResetFactorySettings(int var1) throws DSINonFatalException, DSIFatalException;

    public void requestStillSkip(int var1) throws DSINonFatalException, DSIFatalException;
}

