/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.video;

import de.audi.atip.hmi.modelaccess.ListModelGUI;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.source.AbstractMultiMediaSource;
import de.audi.tghu.media.app.video.VideoContent;
import de.audi.tghu.media.app.video.setup.LanguageMapping;
import org.dsi.ifc.media.AudioStream;
import org.dsi.ifc.media.DSIMediaListener;
import org.dsi.ifc.media.DeviceInfo;
import org.dsi.ifc.media.ListEntry;
import org.dsi.ifc.media.MediaInfo;

public class DVDDiagnosis {
    public static final String CMD_ACTIVATE = "dvd.activate";
    public static final String CMD_SUBTITLE_LIST = "dvd.subtitle.list";
    public static final String CMD_AUDIOSTREAM_LIST = "dvd.audiostream.list";
    public static final String CMD_ACTIVE_AUDIOSTREAM = "dvd.active.audiostream_index";
    public static final String CMD_ACTIVE_SUBTITLE = "dvd.active.subtitle_index";
    public static final String CMD_ACTIVE_VIDEOFORMAT = "dvd.active.videoformat_int";
    public static final String CMD_TITLELIST = "dvd.titlelist_size";
    public static final String CMD_CHAPTERLIST = "dvd.chapterlist_size";
    public static final String CMD_PLAYBACKSTATE = "dvd.playbackstate_int";
    public static final String CMD_SET_AUDIO_LANGUAGE = "dvd.set.audio.language";
    public static final String CMD_SET_SUBTITLE_LANGUAGE = "dvd.set.subtitle.language";
    public static final String CMD_SHOW_BLOCKED_ICON = "dvd.show.blocked.icon";
    public static final String CMD_BLOCKED_CMD = "dvd.blocked.cmd";
    public static final String CMD_INSERT_MEDIUM = "dvd.insert.medium";
    public static final String CMD_TMP_PM_REQUEST = "dvd.tmp.pm.request";
    private final MediaPlayer mp;
    private final Logger logger;

    public DVDDiagnosis(MediaPlayer mediaPlayer) {
        this.mp = mediaPlayer;
        this.logger = this.mp.getLogger();
    }

    public int processCommand(String string, Object object) {
        System.err.println((String)("DVDDiagnosis.processCommand(" + string + ", " + object + ")"));
        try {
            if (CMD_BLOCKED_CMD.equals((Object)string)) {
                return this.cmdCommandBlockingMask((Object)object);
            }
            if (CMD_SHOW_BLOCKED_ICON.equals((Object)string)) {
                return this.cmdCommandBlocked();
            }
            if (CMD_SET_AUDIO_LANGUAGE.equals((Object)string)) {
                return this.cmdSetAudioLanguage((Object)object);
            }
            if (CMD_SET_SUBTITLE_LANGUAGE.equals((Object)string)) {
                return this.cmdSetSubtitleLanguage((Object)object);
            }
            if (CMD_PLAYBACKSTATE.equals((Object)string)) {
                return this.cmdPlaystate((Object)object);
            }
            if (CMD_CHAPTERLIST.equals((Object)string)) {
                return this.cmdChapterList((Object)object);
            }
            if (CMD_TITLELIST.equals((Object)string)) {
                return this.cmdTitleList((Object)object);
            }
            if (CMD_ACTIVATE.equals((Object)string)) {
                return this.cmdActivateDVD();
            }
            if (CMD_ACTIVE_VIDEOFORMAT.equals((Object)string)) {
                return this.cmdActiveVideoFormat((Object)object);
            }
            if (CMD_ACTIVE_AUDIOSTREAM.equals((Object)string)) {
                return this.cmdActiveAudiostream((Object)object);
            }
            if (CMD_ACTIVE_SUBTITLE.equals((Object)string)) {
                return this.cmdActiveSubtitle((Object)object);
            }
            if (CMD_AUDIOSTREAM_LIST.equals((Object)string)) {
                return this.cmdAudiostreamList();
            }
            if (CMD_SUBTITLE_LIST.equals((Object)string)) {
                return this.cmdSubtitleList();
            }
            if (CMD_INSERT_MEDIUM.equals((Object)string)) {
                return this.cmdInsertMedium((Object)object);
            }
            if (CMD_TMP_PM_REQUEST.equals((Object)string)) {
                return this.cmdTmpPMRequest((Object)object);
            }
            return -10;
        }
        catch (IllegalArgumentException illegalArgumentException) {
            illegalArgumentException.printStackTrace();
            return -3;
        }
        catch (Exception exception) {
            exception.printStackTrace();
            return -1;
        }
    }

    private int cmdTmpPMRequest(Object object) {
        int n = this.toInteger((Object)object);
        this.getDSIMediaListener().responseTempPMLRequest((long)((long)n));
        return 0;
    }

    private int cmdInsertMedium(Object object) {
        int n;
        try {
            n = this.toInteger((Object)object);
        }
        catch (IllegalArgumentException illegalArgumentException) {
            n = 0;
        }
        this.callUpdateDeviceList();
        this.callUpdateMediaList((int)n);
        return 0;
    }

    private int cmdActivateDVD() {
        this.logger.main.log((int)10000, (int)131191);
        this.callUpdateDeviceList();
        this.callUpdateMediaList((int)0);
        ((ListModelGUI)((Object)this.mp.getModelBank().dvdDriveDiscList)).itemSelected((int)0, (int)0);
        return this.cmdPlaystate((Object)"3");
    }

    private int cmdTitleList(Object object) {
        int n;
        try {
            n = Integer.parseInt((String)((String)object).trim());
            this.logger.main.log((int)10000, (int)131192, (long)((long)n));
        }
        catch (Exception exception) {
            n = 20;
            this.logger.main.log((int)10000, (int)131193, (Object)object, (long)((long)n));
        }
        try {
            ListEntry[] listEntryArray = new ListEntry[n + 1];
            for (int i = 0; i < n; ++i) {
                listEntryArray[i] = new ListEntry((long)((long)i), (String)"", (String)"", (int)4, (int)0, (int)0);
            }
            listEntryArray[listEntryArray.length - 1] = new ListEntry((long)((long)(listEntryArray.length - 1)), (String)"", (String)"TV_SPIELFILM_24", (int)0, (int)0, (int)0);
            VideoContent videoContent = (VideoContent)this.mp.getContentManager().getContent((int)4);
            videoContent.getDSIMediaListener().responseList(listEntryArray, (int)0);
            return 0;
        }
        catch (Exception exception) {
            this.logger.main.log((int)10000, (int)131194, (Object)object, (Throwable)exception);
            return -1;
        }
    }

    private int cmdChapterList(Object object) {
        int n;
        try {
            n = Integer.parseInt((String)((String)object).trim());
            this.logger.main.log((int)10000, (int)131195, (long)((long)n));
        }
        catch (Exception exception) {
            n = 20;
            this.logger.main.log((int)10000, (int)131196, (Object)object, (long)((long)n));
        }
        try {
            ListEntry[] listEntryArray = new ListEntry[n];
            for (int i = 0; i < n; ++i) {
                listEntryArray[i] = new ListEntry((long)((long)i), (String)"", (String)"", (int)2, (int)0, (int)0);
            }
            VideoContent videoContent = (VideoContent)this.mp.getContentManager().getContent((int)4);
            videoContent.getDSIMediaListener().responseList(listEntryArray, (int)0);
            return 0;
        }
        catch (Exception exception) {
            this.logger.main.log((int)10000, (int)131197, (Object)object, (Throwable)exception);
            return -1;
        }
    }

    private int cmdPlaystate(Object object) {
        int n;
        try {
            n = Integer.parseInt((String)((String)object).trim());
            this.logger.main.log((int)10000, (int)131198, (long)((long)n));
        }
        catch (Exception exception) {
            System.err.println((String)("MediaDiagnosis.processCommandDVDUpdatePlaystate(" + object + "): Wrong parameter!"));
            System.err.println((String)"MediaDiagnosis.processCommandDVDUpdatePlaystate(): PLAYING = 3");
            System.err.println((String)"MediaDiagnosis.processCommandDVDUpdatePlaystate(): PAUSED = 5");
            System.err.println((String)"MediaDiagnosis.processCommandDVDUpdatePlaystate(): STOPPED = 4");
            System.err.println((String)"MediaDiagnosis.processCommandDVDUpdatePlaystate(): READY_TO_PLAY = 1");
            return -3;
        }
        try {
            VideoContent videoContent = (VideoContent)this.mp.getContentManager().getContent((int)4);
            videoContent.getDSIMediaListener().updatePlaybackState((int)n, (int)1);
            return 0;
        }
        catch (Exception exception) {
            this.logger.main.log((int)10000, (int)131199, (Object)object, (Throwable)exception);
            return -1;
        }
    }

    private int cmdSetAudioLanguage(Object object) {
        int n;
        try {
            n = Integer.parseInt((String)((String)object).trim());
            this.logger.main.log((int)10000, (int)131200, (Object)object);
        }
        catch (Exception exception) {
            this.logger.main.log((int)10000, (int)131201, (Object)object, (Throwable)exception);
            return -3;
        }
        try {
            VideoContent videoContent = (VideoContent)this.mp.getContentManager().getContent((int)4);
            videoContent.dsi.setAudioStream((int)n);
            return 0;
        }
        catch (Exception exception) {
            this.logger.main.log((int)10000, (int)131202, (Object)object, (Throwable)exception);
            return -1;
        }
    }

    private int cmdSetSubtitleLanguage(Object object) {
        int n;
        try {
            n = Integer.parseInt((String)((String)object).trim());
            this.logger.main.log((int)10000, (int)131203, (Object)object);
        }
        catch (Exception exception) {
            this.logger.main.log((int)10000, (int)131204, (Object)object, (Throwable)exception);
            return -3;
        }
        try {
            VideoContent videoContent = (VideoContent)this.mp.getContentManager().getContent((int)4);
            videoContent.dsi.setSubtitle((int)n);
            return 0;
        }
        catch (Exception exception) {
            this.logger.main.log((int)10000, (int)131205, (Object)object, (Throwable)exception);
            return -1;
        }
    }

    private int cmdSubtitleList() {
        this.logger.main.log((int)10000, (int)131206);
        try {
            long[] lArray = new long[]{-1L, LanguageMapping.createLanguageCode((char)'d', (char)'e'), LanguageMapping.createLanguageCode((char)'e', (char)'n'), LanguageMapping.createLanguageCode((char)'h', (char)'u'), LanguageMapping.createLanguageCode((char)'k', (char)'n'), LanguageMapping.createLanguageCode((char)'k', (char)'o'), LanguageMapping.createLanguageCode((char)'n', (char)'l'), LanguageMapping.createLanguageCode((char)'c', (char)'s'), LanguageMapping.createLanguageCode((char)'r', (char)'u'), LanguageMapping.createLanguageCode((char)'i', (char)'t'), LanguageMapping.createLanguageCode((char)'j', (char)'a')};
            VideoContent videoContent = (VideoContent)this.mp.getContentManager().getContent((int)4);
            videoContent.getDSIMediaListener().updateSubtitleList(lArray, (int)1);
            return 0;
        }
        catch (Exception exception) {
            this.logger.main.log((int)10000, (int)131207, (Throwable)exception);
            return -1;
        }
    }

    private int cmdAudiostreamList() {
        this.logger.main.log((int)10000, (int)131208);
        try {
            long[] lArray = this.createSampleLanguageCodes();
            AudioStream[] audioStreamArray = new AudioStream[lArray.length];
            for (int i = 0; i < lArray.length; ++i) {
                audioStreamArray[i] = new AudioStream();
                audioStreamArray[i].languageCode = (int)lArray[i];
                audioStreamArray[i].audioCoding = i % 7;
            }
            VideoContent videoContent = (VideoContent)this.mp.getContentManager().getContent((int)4);
            videoContent.getDSIMediaListener().updateAudioStreamList(audioStreamArray, (int)1);
            return 0;
        }
        catch (Exception exception) {
            this.logger.main.log((int)10000, (int)131209, (Throwable)exception);
            return -1;
        }
    }

    private int cmdActiveAudiostream(Object object) {
        int n;
        try {
            n = Integer.parseInt((String)((String)object).trim());
            this.logger.main.log((int)10000, (int)131210, (long)((long)n));
        }
        catch (Exception exception) {
            this.logger.main.log((int)10000, (int)131211, (Object)object);
            return -3;
        }
        try {
            VideoContent videoContent = (VideoContent)this.mp.getContentManager().getContent((int)4);
            videoContent.getDSIMediaListener().updateActiveAudioStream((long)((long)n), (int)1);
            return 0;
        }
        catch (Exception exception) {
            this.logger.main.log((int)10000, (int)131212, (Object)object, (Throwable)exception);
            return -1;
        }
    }

    private int cmdActiveSubtitle(Object object) {
        int n;
        try {
            n = Integer.parseInt((String)((String)object).trim());
            this.logger.main.log((int)10000, (int)131213, (long)((long)n));
        }
        catch (Exception exception) {
            this.logger.main.log((int)10000, (int)131214, (Object)object);
            return -3;
        }
        try {
            VideoContent videoContent = (VideoContent)this.mp.getContentManager().getContent((int)4);
            videoContent.getDSIMediaListener().updateActiveSubtitle((long)((long)n), (int)1);
            return 0;
        }
        catch (Exception exception) {
            this.logger.main.log((int)10000, (int)131215, (Object)object, (Throwable)exception);
            return -1;
        }
    }

    private int cmdActiveVideoFormat(Object object) {
        long l;
        this.logger.main.log((int)10000, (int)131216, (Object)object);
        try {
            l = Long.parseLong((String)((String)object).trim());
        }
        catch (Exception exception) {
            this.logger.main.log((int)10000, (int)131217, (Object)object);
            return -3;
        }
        try {
            VideoContent videoContent = (VideoContent)this.mp.getContentManager().getContent((int)4);
            videoContent.getDSIMediaListener().updateVideoFormat((long)l, (int)1);
            return 0;
        }
        catch (Exception exception) {
            this.logger.main.log((int)10000, (int)131218, (Object)object, (Throwable)exception);
            return -1;
        }
    }

    private int cmdCommandBlocked() {
        this.logger.main.log((int)1000, (int)131219);
        try {
            VideoContent videoContent = (VideoContent)this.mp.getContentManager().getContent((int)4);
            videoContent.getDSIMediaListener().responseCmdBlocked((int)0);
            return 0;
        }
        catch (Exception exception) {
            this.logger.main.log((int)1000, (int)131220, (Throwable)exception);
            return -1;
        }
    }

    private int cmdCommandBlockingMask(final Object o) {
        int n;
        try {
            final String trim = ((String)o).toLowerCase().trim();
            if ("menu".equals(trim)) {
                n = 2048;
            }
            else if ("next".equals(trim)) {
                n = 128;
            }
            else if ("prev".equals(trim)) {
                n = 64;
            }
            else if ("ffw".equals(trim)) {
                n = 256;
            }
            else if ("fbw".equals(trim)) {
                n = 512;
            }
            else if ("pause".equals(trim)) {
                n = 524288;
            }
            else {
                n = 0;
            }
            this.logger.main.log(1000, 131221, trim, Integer.toBinaryString(n), n);
        }
        catch (final Exception ex) {
            this.logger.main.log(1000, 131222, o, "menu, next, prev, ffw, fbw, pause");
            return -3;
        }
        try {
            VideoContent videoContent;
            (videoContent = (VideoContent)this.mp.getContentManager().getContent(4)).getDSIMediaListener().updateCmdBlockingMask(n, 1);
            return 0;
        }
        catch (final Exception ex2) {
            this.logger.main.log(1000, 131223, o, ex2);
            return -1;
        }
    }

    private long[] createSampleLanguageCodes() {
        return new long[]{LanguageMapping.createLanguageCode((char)'d', (char)'e'), LanguageMapping.createLanguageCode((char)'e', (char)'n'), LanguageMapping.createLanguageCode((char)'h', (char)'u'), LanguageMapping.createLanguageCode((char)'k', (char)'n'), LanguageMapping.createLanguageCode((char)'k', (char)'o'), LanguageMapping.createLanguageCode((char)'n', (char)'l'), LanguageMapping.createLanguageCode((char)'c', (char)'s'), LanguageMapping.createLanguageCode((char)'r', (char)'u'), LanguageMapping.createLanguageCode((char)'i', (char)'t'), LanguageMapping.createLanguageCode((char)'j', (char)'a')};
    }

    private void callUpdateDeviceList() {
        DeviceInfo deviceInfo = new DeviceInfo();
        deviceInfo.deviceID = 5L;
        deviceInfo.deviceType = 3;
        deviceInfo.resources = 135358396;
        deviceInfo.numSlots = 1;
        deviceInfo.flags = 0;
        AbstractMultiMediaSource.getDSIEventDispatcher().updateDeviceList(new DeviceInfo[]{deviceInfo}, (int)1);
    }

    private void callUpdateMediaList(int n) {
        MediaInfo mediaInfo = new MediaInfo();
        mediaInfo.deviceID = 5L;
        mediaInfo.mediaID = 2L;
        mediaInfo.mediaType = 3;
        mediaInfo.name = "TV_SPIELFILM_24";
        mediaInfo.uniqueMediaID = "TV_SPIELFILM_24";
        mediaInfo.flags = n;
        AbstractMultiMediaSource.getDSIEventDispatcher().updateMediaList(new MediaInfo[]{mediaInfo}, (int)1);
    }

    private VideoContent getContent() {
        return (VideoContent)this.mp.getContentManager().getContent((int)4);
    }

    private DSIMediaListener getDSIMediaListener() {
        return this.getContent().getDSIMediaListener();
    }

    private int toInteger(Object object) throws IllegalArgumentException {
        try {
            return Integer.valueOf((String)((String)object).trim()).intValue();
        }
        catch (Exception exception) {
            this.logger.main.log((int)1000, (String)"DVDDiagnosis.toInteger( %1 ) failed!", (Object)object, (Throwable)exception);
            throw new IllegalArgumentException((String)exception.toString());
        }
    }
}

