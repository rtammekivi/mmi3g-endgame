/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mediarecorder;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;
import org.dsi.ifc.mediarecorder.ListEntry;

public interface DSIMediaRecorder
extends DSIGlobal {
    public static final int VERSION_MAJOR = 1;
    public static final int VERSION_MINOR = 4;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_SYNCEDFILESSINCEACTIVATION = 1;
    public static final int ATTR_BROWSEMODE = 2;
    public static final int ATTR_DEVICELIST = 3;
    public static final int ATTR_MEDIALIST = 4;
    public static final int ATTR_CONTENTFILTER = 5;
    public static final int ATTR_ACTIVEMEDIA = 6;
    public static final int ATTR_BROWSEFOLDER = 7;
    public static final int ATTR_LISTSIZE = 8;
    public static final int ATTR_IMPORTPROGRESS = 9;
    public static final int ATTR_DELETIONPROGRESS = 10;
    public static final int ATTR_FORMATPROGRESS = 11;
    public static final int ATTR_DATABASESPACE = 12;
    public static final int ATTR_IMPLICITCALLNAME = 13;
    public static final int ATTR_IMPLICITVMNAME = 14;
    public static final int ATTR_RECORDINGLENGTH = 15;
    public static final int ATTR_IMPORTSTATUS = 16;
    public static final int ATTR_DELETIONSTATUS = 17;
    public static final int ATTR_FORMATSTATUS = 18;
    public static final int ENTRYFLAG_NOENTRIES = 1;
    public static final int ENTRYFLAG_DRM = 2;
    public static final int ENTRYFLAG_CORRUPT = 4;
    public static final int ENTRYFLAG_DEADLINK = 8;
    public static final int ENTRYFLAG_INTERNATIONALIZABLE = 16;
    public static final int ENTRYFLAG_SELECTED = 32;
    public static final int ENTRYFLAG_PARTIAL = 64;
    public static final int BROWSEMODE_RAW = 0;
    public static final int BROWSEMODE_CONTENT = 1;
    public static final int SELECTIONRANGE_INDEX = 0;
    public static final int SELECTIONRANGE_ALL = 1;
    public static final int SELECTIONOPERATION_IMPORT = 0;
    public static final int SELECTIONOPERATION_DELETE = 1;
    public static final int SELECTIONRESULT_OK = 0;
    public static final int SELECTIONRESULT_HDD_FULL = 1;
    public static final int SELECTIONRESULT_LIBRARY_DB_FULL = 2;
    public static final int IMPORTSTATUS_IDLE = 0;
    public static final int IMPORTSTATUS_IMPORTING = 1;
    public static final int IMPORTSTATUS_SUCCESS = 2;
    public static final int IMPORTSTATUS_ERROR = 3;
    public static final int IMPORTSTATUS_OUT_OF_MEMORY = 4;
    public static final int IMPORTSTATUS_DATABASE_ERROR = 5;
    public static final int IMPORTSTATUS_ABORTED = 6;
    public static final int IMPORTSTATUS_ABORTED_SHUTDOWN = 7;
    public static final int DELETIONSTATUS_IDLE = 0;
    public static final int DELETIONSTATUS_DELETING = 1;
    public static final int DELETIONSTATUS_SUCCESS = 2;
    public static final int DELETIONSTATUS_PLAYBACK_ERROR = 3;
    public static final int DELETIONSTATUS_FILE_ERROR = 4;
    public static final int DELETIONSTATUS_DATABASE_ERROR = 5;
    public static final int DELETIONSTATUS_ABORTED = 6;
    public static final int DELETIONSTATUS_ABORTED_SHUTDOWN = 7;
    public static final int FORMATSTATUS_IDLE = 0;
    public static final int FORMATSTATUS_FORMATTING = 1;
    public static final int FORMATSTATUS_ERROR = 2;
    public static final int FORMATSTATUS_SUCCESS = 3;
    public static final int FORMATSTATUS_ABORTED_SHUTDOWN = 4;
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
    public static final int RESOURCES_NONE = 0;
    public static final int RESOURCES_CTHANDLER = 1;
    public static final short RT_SETBROWSEMODE = 1000;
    public static final short RT_SETACTIVEMEDIA = 1001;
    public static final short RT_ENABLECONTENTFILTER = 1002;
    public static final short RT_REQUESTLIST = 1003;
    public static final short RT_CHANGEFOLDER = 1004;
    public static final short RT_ENABLERECURSESUBDIRECTORIES = 1005;
    public static final short RT_ADDSELECTION = 1006;
    public static final short RT_UNDOLASTSELECTION = 1007;
    public static final short RT_RESETSELECTION = 1008;
    public static final short RT_STARTIMPORT = 1009;
    public static final short RT_ABORTIMPORT = 1010;
    public static final short RT_STARTDELETE = 1011;
    public static final short RT_ABORTDELETE = 1012;
    public static final short RT_FORMAT = 1013;
    public static final short RT_SETTARGETMEDIA = 1014;
    public static final short RT_STARTRECORDING = 1015;
    public static final short RT_STOPRECORDING = 1016;
    public static final short RP_RESPONSELIST = 2000;
    public static final short RP_SELECTIONRESULT = 2001;

    public void setBrowseMode(int var1) throws DSINonFatalException, DSIFatalException;

    public void setActiveMedia(long var1, long var3) throws DSINonFatalException, DSIFatalException;

    public void enableContentFilter(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void requestList(long var1, int var3, int var4, long var5) throws DSINonFatalException, DSIFatalException;

    public void changeFolder(ListEntry[] var1) throws DSINonFatalException, DSIFatalException;

    public void enableRecurseSubdirectories(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void addSelection(boolean var1, int var2, int var3, long var4, int var6) throws DSINonFatalException, DSIFatalException;

    public void undoLastSelection() throws DSINonFatalException, DSIFatalException;

    public void resetSelection() throws DSINonFatalException, DSIFatalException;

    public void startImport() throws DSINonFatalException, DSIFatalException;

    public void abortImport() throws DSINonFatalException, DSIFatalException;

    public void startDelete() throws DSINonFatalException, DSIFatalException;

    public void abortDelete() throws DSINonFatalException, DSIFatalException;

    public void format(long var1, long var3, String var5) throws DSINonFatalException, DSIFatalException;

    public void setTargetMedia(long var1, long var3) throws DSINonFatalException, DSIFatalException;

    public void startRecording() throws DSINonFatalException, DSIFatalException;

    public void stopRecording() throws DSINonFatalException, DSIFatalException;
}

