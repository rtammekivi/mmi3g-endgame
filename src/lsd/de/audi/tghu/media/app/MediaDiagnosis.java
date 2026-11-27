/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

import de.audi.atip.diag.DiagnosisApplication;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.modelaccess.ListModelGUI;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.content.AbstractMultiMediaContent;
import de.audi.tghu.media.app.data.DataContent;
import de.audi.tghu.media.app.source.TVTunerSource;
import de.audi.tghu.media.app.tvbroadcast.TVDiagnosis;
import de.audi.tghu.media.app.video.DVDDiagnosis;
import de.audi.tghu.media.app.video.VideoContent;
import java.util.NoSuchElementException;
import java.util.StringTokenizer;
import org.dsi.ifc.media.DSIMedia;

public class MediaDiagnosis
implements SwDiagnosisGateway,
DiagnosisApplication {
    public static final String KEY_MODEL_BANK = "ModelBank";
    public static final String KEY_AUDIO_CTRL_INITIALISED = "AudioCtrlInitialised";
    public static final String KEY_AUDIO_ESTABLISHED = "AudioEstablished";
    public static final String KEY_AUDIO_SUSPENDED = "AudioSuspended";
    public static final String KEY_AUDIO_AUDIBLE = "AudioAudible";
    public static final String KEY_AUDIO_4SRC_ESTABLISHED = "Audio4SrcEstablished";
    public static final String KEY_AUDIO_4SRC_SUSPENDED = "Audio4SrcSuspended";
    public static final String KEY_AUDIO_4SRC_AUDIBLE = "Audio4SrcAudible";
    public static final String KEY_ACTIVE_SOURCE = "Source";
    public static final String KEY_ACTIVE_CONTENT_TYPE = "ContentType";
    public static final String KEY_CDD_INITIALISED = "cddInitialised";
    public static final String KEY_CDC_INITIALISED = "cdcInitialised";
    public static final String KEY_HDD_INITIALISED = "hddInitialised";
    public static final String KEY_SD_INITIALISED = "sdInitialised";
    public static final String KEY_USB_INITIALISED = "usbInitialised";
    public static final String KEY_AUX_INITIALISED = "auxInitialised";
    public static final String KEY_TV_INITIALISED = "tvInitialised";
    public static final String KEY_AV_INITIALISED = "avInitialised";
    public static final String KEY_BROWSING_PLAYBACK_FOLDER = "isBrowsingPlaybackFolder";
    public static final String KEY_BROWSING_FOLDER = "getBrowsingFolder";
    public static final String KEY_PLAYBACK_FOLDER = "getPlaybackFolder";
    public static final String[] mediaKeys = new String[]{"ModelBank", "AudioCtrlInitialised", "AudioEstablished", "AudioSuspended", "AudioAudible", "Audio4SrcEstablished", "Audio4SrcSuspended", "Audio4SrcAudible", "Source", "ContentType", "cddInitialised", "cdcInitialised", "hddInitialised", "sdInitialised", "usbInitialised", "auxInitialised", "tvInitialised", "avInitialised", "isBrowsingPlaybackFolder", "getBrowsingFolder", "getPlaybackFolder"};
    public static final String CMD_PLAY = "play";
    public static final String CMD_PAUSE = "pause";
    public static final String CMD_STOP = "stop";
    public static final String CMD_ACTIVE_MEDIA_CHOICE_STATUS = "setActiveMediaChoice.status";
    public static final String CMD_INFO_LIST_STATUS = "setInfoList.status";
    public static final String CMD_SET_DUMMY_TRACK_INFO = "setDummyTrackInfo";
    public static final String CMD_CHANGE_SPEED = "driving_too_fast";
    public static final String CMD_SET_DISPLAY_CONTEXT = "setDisplayContext";
    public static final String CMD_ESTABLISH_AUDIO = "establishAudio";
    public static final String CMD_RELEASE_AUDIO = "releaseAudio";
    public static final String CMD_FADE_AUDIO = "fadeAudio";
    public static final String CMD_SWITCH_NTSC = "Switch NTSC: DVD|TV|AV1|AV2 true|false";
    public static final String CMD_HDD_SPACE_CHOICE = "HDD space choice";
    public static final String CMD_DATA_SET_PIC_FORMAT = "setVideoFilePicFormat";
    public static final String[] mediaCmds = new String[]{"tv.update.service.list", "tv.epg.list", "tv.epg.details", "tv.epg.progress", "tv.norm.active", "tv.norm.list", "tv.tuner.state", "tv.audiochannels", "tv.mute", "tv.show.infobar", "tv.tuned.service", "tv.cas", "tv.autostore.running", "dvd.subtitle.list", "dvd.audiostream.list", "dvd.active.audiostream_index", "dvd.active.subtitle_index", "dvd.active.videoformat_int", "dvd.activate", "dvd.titlelist_size", "dvd.chapterlist_size", "dvd.playbackstate_int", "dvd.set.audio.language", "dvd.set.subtitle.language", "dvd.show.blocked.icon", "dvd.blocked.cmd", "dvd.insert.medium", "dvd.tmp.pm.request", "play", "pause", "stop", "setActiveMediaChoice.status", "setInfoList.status", "setDummyTrackInfo", "driving_too_fast", "setDisplayContext", "establishAudio", "releaseAudio", "fadeAudio", "Switch NTSC: DVD|TV|AV1|AV2 true|false", "setVideoFilePicFormat", "HDD space choice"};
    private final MediaPlayer mediaPlayer;
    private final TVDiagnosis tvDiag;
    private final DVDDiagnosis dvdDiag;
    public String[] keys;

    public MediaDiagnosis(MediaPlayer mediaPlayer) {
        this.mediaPlayer = mediaPlayer;
        this.tvDiag = new TVDiagnosis((MediaPlayer)mediaPlayer);
        this.dvdDiag = new DVDDiagnosis((MediaPlayer)mediaPlayer);
        int n = mediaKeys.length;
        this.keys = new String[n];
        int n2 = 0;
        int n3 = 0;
        while (n3 < mediaKeys.length) {
            this.keys[n2] = mediaKeys[n3];
            ++n3;
            ++n2;
        }
        ATIPServices.getDiagnosisApp().addDiagnosisApplication((int)2, (DiagnosisApplication)this);
    }

    public void performAction(int n, int n2) {
        boolean bl;
        switch (n) {
            case 5: {
                switch (n2) {
                    case 6: {
                        this.switchToInternalDrive();
                        break;
                    }
                    case 5: {
                        bl = this.switchToTV();
                        if (!bl) {
                            this.switchToInternalDrive();
                        }
                        break;
                    }
                    default:
                }
                break;
            }
            default:
        }
    }

    private void switchToInternalDrive() {
        this.mediaPlayer.logger.main.log((int)1000000, (int)131144);
        boolean bl = this.mediaPlayer.config.isSourceInstalled((int)2);
        ListModelApp listModelApp = bl ? this.mediaPlayer.modelBank.dvdDriveDiscList : this.mediaPlayer.modelBank.cdDriveDiscList;
        ((ListModelGUI)((Object)listModelApp)).itemSelected((int)0, (int)0);
    }

    private boolean switchToTV() {
        try {
            TVTunerSource tVTunerSource = (TVTunerSource)this.mediaPlayer.sourceCtrl.getSource((int)7);
            if (!tVTunerSource.isInitialised()) {
                return false;
            }
            this.mediaPlayer.logger.main.log((int)1000000, (int)131145);
            ((ListModelGUI)((Object)this.mediaPlayer.modelBank.tvList)).itemSelected((int)0, (int)0);
            return true;
        }
        catch (Exception exception) {
            return false;
        }
    }

    public void performAction(int n, Object object) {
        this.mediaPlayer.logger.main.log((int)1000000, (String)"MediaDiagnosis.performAction(%2, %1)", (Object)object, (long)((long)n));
        try {
            boolean bl = ((Boolean)object).booleanValue();
            if (bl) {
                VideoContent videoContent = (VideoContent)this.mediaPlayer.contentMgr.getContent((int)4);
                switch (n) {
                    case 9: {
                        videoContent.settings.childlock.resetPMPassword();
                        break;
                    }
                    case 10: {
                        videoContent.settings.childlock.resetPMLevel((DSIMedia)this.mediaPlayer.getDSIMedia());
                        break;
                    }
                    default:
                }
            }
        }
        catch (Exception exception) {
            this.mediaPlayer.logger.main.log((int)10000, (String)"MediaDiagnosis.performAction(%2, %1) failed!", (Object)object, (long)((long)n), (Throwable)exception);
        }
    }

    public int getId() {
        return this.mediaPlayer.getId();
    }

    public String getName() {
        return "AppMedia";
    }

    public String[] getKeys() {
        return this.keys;
    }

    public Object getValue(String string) {
        if (string.equalsIgnoreCase((String)KEY_MODEL_BANK)) {
            return this.mediaPlayer.modelBank;
        }
        if (string.equalsIgnoreCase((String)KEY_AUDIO_CTRL_INITIALISED)) {
            return new Boolean((boolean)this.mediaPlayer.audioMgr.initialised());
        }
        if (string.equalsIgnoreCase((String)KEY_AUDIO_ESTABLISHED)) {
            return new Boolean((boolean)this.mediaPlayer.audioMgr.isAudioEstablished((int)-1));
        }
        if (string.equalsIgnoreCase((String)KEY_AUDIO_SUSPENDED)) {
            return new Boolean((boolean)this.mediaPlayer.audioMgr.isAudioSuspended((int)-1));
        }
        if (string.equalsIgnoreCase((String)KEY_AUDIO_AUDIBLE)) {
            return new Boolean((boolean)this.mediaPlayer.audioMgr.isAudioAudible((int)-1));
        }
        if (string.equalsIgnoreCase((String)KEY_AUDIO_4SRC_ESTABLISHED)) {
            return new Boolean((boolean)this.mediaPlayer.audioMgr.isAudioEstablished((int)this.mediaPlayer.sourceCtrl.getActiveSourceType()));
        }
        if (string.equalsIgnoreCase((String)KEY_AUDIO_4SRC_SUSPENDED)) {
            return new Boolean((boolean)this.mediaPlayer.audioMgr.isAudioSuspended((int)this.mediaPlayer.sourceCtrl.getActiveSourceType()));
        }
        if (string.equalsIgnoreCase((String)KEY_AUDIO_4SRC_AUDIBLE)) {
            return new Boolean((boolean)this.mediaPlayer.audioMgr.isAudioAudible((int)this.mediaPlayer.sourceCtrl.getActiveSourceType()));
        }
        if (string.equalsIgnoreCase((String)KEY_ACTIVE_SOURCE)) {
            return this.mediaPlayer.sourceCtrl.getActiveSource().getSourceName();
        }
        if (string.equalsIgnoreCase((String)KEY_ACTIVE_CONTENT_TYPE)) {
            return this.mediaPlayer.contentMgr.getActiveContent().getContentName();
        }
        if (string.equalsIgnoreCase((String)KEY_CDD_INITIALISED)) {
            return new Boolean((boolean)this.mediaPlayer.sourceCtrl.isSourceInitialised((int)0));
        }
        if (string.equalsIgnoreCase((String)KEY_CDC_INITIALISED)) {
            return new Boolean((boolean)this.mediaPlayer.sourceCtrl.isSourceInitialised((int)1));
        }
        if (string.equalsIgnoreCase((String)KEY_HDD_INITIALISED)) {
            return new Boolean((boolean)this.mediaPlayer.sourceCtrl.isSourceInitialised((int)6));
        }
        if (string.equalsIgnoreCase((String)KEY_SD_INITIALISED)) {
            return new Boolean((boolean)this.mediaPlayer.sourceCtrl.isSourceInitialised((int)5));
        }
        if (string.equalsIgnoreCase((String)KEY_USB_INITIALISED)) {
            return new Boolean((boolean)this.mediaPlayer.sourceCtrl.isSourceInitialised((int)10));
        }
        if (string.equalsIgnoreCase((String)KEY_AUX_INITIALISED)) {
            return new Boolean((boolean)this.mediaPlayer.sourceCtrl.isSourceInitialised((int)9));
        }
        if (string.equalsIgnoreCase((String)KEY_TV_INITIALISED)) {
            return new Boolean((boolean)this.mediaPlayer.sourceCtrl.isSourceInitialised((int)7));
        }
        if (string.equalsIgnoreCase((String)KEY_AV_INITIALISED)) {
            return new Boolean((boolean)this.mediaPlayer.sourceCtrl.isSourceInitialised((int)8));
        }
        if (string.equalsIgnoreCase((String)KEY_BROWSING_PLAYBACK_FOLDER)) {
            switch (this.mediaPlayer.contentMgr.getActiveContentType()) {
                case 1: {
                    return new Boolean((boolean)((DataContent)this.mediaPlayer.contentMgr.getActiveContent()).isBrowsingPlaybackFolder());
                }
            }
            return "not supported for active content";
        }
        if (string.equalsIgnoreCase((String)KEY_BROWSING_FOLDER)) {
            switch (this.mediaPlayer.contentMgr.getActiveContentType()) {
                case 1: {
                    return ((DataContent)this.mediaPlayer.contentMgr.getActiveContent()).getBrowsingFolderString();
                }
            }
            return "not supported for active content";
        }
        if (string.equalsIgnoreCase((String)KEY_PLAYBACK_FOLDER)) {
            switch (this.mediaPlayer.contentMgr.getActiveContentType()) {
                case 1: {
                    return ((DataContent)this.mediaPlayer.contentMgr.getActiveContent()).getPlaybackFolderString();
                }
            }
            return "not supported for active content";
        }
        return null;
    }

    public String[] getCommands() {
        return mediaCmds;
    }

    public int processCommand(String string, Object object) {
        if (string.startsWith((String)"tv.")) {
            return this.tvDiag.processCommand((String)string, (Object)object);
        }
        if (string.startsWith((String)"dvd.")) {
            return this.dvdDiag.processCommand((String)string, (Object)object);
        }
        if (string.equalsIgnoreCase((String)CMD_HDD_SPACE_CHOICE)) {
            String string2;
            int n;
            try {
                string2 = (String)object;
            }
            catch (ClassCastException classCastException) {
                return -3;
            }
            if (string2.equalsIgnoreCase((String)"enabled")) {
                n = 1;
                this.mediaPlayer.logger.hmi.log((int)10000000, (int)131146);
            } else if (string2.equalsIgnoreCase((String)"disabled")) {
                n = 0;
                this.mediaPlayer.logger.hmi.log((int)10000000, (int)131147);
            } else {
                try {
                    n = Integer.parseInt((String)string2);
                }
                catch (NumberFormatException numberFormatException) {
                    return -3;
                }
                if (n < 0 || n > 1) {
                    return -3;
                }
                this.mediaPlayer.logger.hmi.log((int)10000000, (int)131148, (long)((long)n));
            }
            this.mediaPlayer.modelBank.transferHddSpaceChoice.setValue((int)n);
            return 0;
        }
        if (string.equalsIgnoreCase((String)CMD_PLAY)) {
            try {
                AbstractMultiMediaContent abstractMultiMediaContent = (AbstractMultiMediaContent)this.mediaPlayer.contentMgr.getActiveContent();
                abstractMultiMediaContent.play();
                return 0;
            }
            catch (ClassCastException classCastException) {
                return -2;
            }
        }
        if (string.equalsIgnoreCase((String)CMD_PAUSE)) {
            try {
                AbstractMultiMediaContent abstractMultiMediaContent = (AbstractMultiMediaContent)this.mediaPlayer.contentMgr.getActiveContent();
                abstractMultiMediaContent.pause();
                return 0;
            }
            catch (ClassCastException classCastException) {
                return -2;
            }
        }
        if (string.equalsIgnoreCase((String)CMD_STOP)) {
            try {
                AbstractMultiMediaContent abstractMultiMediaContent = (AbstractMultiMediaContent)this.mediaPlayer.contentMgr.getActiveContent();
                abstractMultiMediaContent.stop();
                return 0;
            }
            catch (ClassCastException classCastException) {
                return -2;
            }
        }
        if (string.equalsIgnoreCase((String)CMD_ACTIVE_MEDIA_CHOICE_STATUS)) {
            String string3;
            int n;
            try {
                string3 = (String)object;
            }
            catch (ClassCastException classCastException) {
                return -3;
            }
            if (string3.equalsIgnoreCase((String)"ok")) {
                n = 1;
                this.mediaPlayer.logger.hmi.log((int)10000000, (int)131149);
            } else if (string3.equalsIgnoreCase((String)"waiting")) {
                n = 0;
                this.mediaPlayer.logger.hmi.log((int)10000000, (int)131150);
            } else {
                try {
                    n = Integer.parseInt((String)string3);
                }
                catch (NumberFormatException numberFormatException) {
                    return -3;
                }
                if (n < 0) {
                    return -3;
                }
                this.mediaPlayer.logger.hmi.log((int)10000000, (int)131151, (long)((long)n));
            }
            this.mediaPlayer.modelBank.activeMediaChoice.setStatus((int)n);
            return 0;
        }
        if (string.equalsIgnoreCase((String)CMD_INFO_LIST_STATUS)) {
            String string4;
            int n;
            try {
                string4 = (String)object;
            }
            catch (ClassCastException classCastException) {
                return -3;
            }
            if (string4.equalsIgnoreCase((String)"ok")) {
                n = 1;
                this.mediaPlayer.logger.hmi.log((int)10000000, (int)131152);
            } else if (string4.equalsIgnoreCase((String)"waiting")) {
                n = 0;
                this.mediaPlayer.logger.hmi.log((int)10000000, (int)131153);
            } else {
                try {
                    n = Integer.parseInt((String)string4);
                }
                catch (NumberFormatException numberFormatException) {
                    return -3;
                }
                if (n < 0) {
                    return -3;
                }
                this.mediaPlayer.logger.hmi.log((int)10000000, (int)131154, (long)((long)n));
            }
            this.mediaPlayer.modelBank.id3TagList.setStatus((int)n);
            return 0;
        }
        if (string.equalsIgnoreCase((String)CMD_SET_DUMMY_TRACK_INFO)) {
            String string5 = "dummy.mp3";
            String string6 = "dummy song";
            String string7 = "dummy artist";
            String string8 = "dummy album";
            String string9 = "2:17";
            this.mediaPlayer.logger.hmi.log((int)10000000, (int)131155, (Object)string5);
            this.mediaPlayer.modelBank.dataFilenameLabel.setText((String)string5);
            this.mediaPlayer.logger.hmi.log((int)10000000, (int)131156, (Object)string6);
            this.mediaPlayer.modelBank.dataTitleLabel.setText((String)string6);
            this.mediaPlayer.logger.hmi.log((int)10000000, (int)131157, (Object)string9);
            this.mediaPlayer.modelBank.mp3TimeLabel.setText((String)string9);
            this.mediaPlayer.logger.hmi.log((int)10000000, (int)131158);
            ListModelApp listModelApp = this.mediaPlayer.modelBank.id3TagList;
            listModelApp.clear();
            ListCell[] listCellArray = new ListCell[listModelApp.getMaxColumns()];
            if (this.mediaPlayer.modelBank.mp3TrackDisplaySettingChoice.getValue() == 0) {
                listCellArray[0] = new IntegerListCell((int)0);
                listCellArray[1] = new TextListCell((String)string6);
                listModelApp.addRow(listCellArray);
            }
            listCellArray[0] = new IntegerListCell((int)1);
            listCellArray[1] = new TextListCell((String)string7);
            listModelApp.addRow(listCellArray);
            listCellArray[0] = new IntegerListCell((int)2);
            listCellArray[1] = new TextListCell((String)string8);
            listModelApp.addRow(listCellArray);
            return 0;
        }
        if (string.equalsIgnoreCase((String)CMD_CHANGE_SPEED)) {
            return this.processCommandSwitchSpeedThreshold((Object)object);
        }
        if (string.equalsIgnoreCase((String)CMD_SET_DISPLAY_CONTEXT)) {
            String string10;
            try {
                string10 = (String)object;
            }
            catch (ClassCastException classCastException) {
                return -3;
            }
            if (string10.equalsIgnoreCase((String)"hmi")) {
                this.mediaPlayer.logger.hmi.log((int)10000000, (int)131159, (Object)string10);
                this.mediaPlayer.modelBank.mediaDisplayContextChoice.setValue((int)0);
            } else if (string10.equalsIgnoreCase((String)"hmi_video")) {
                this.mediaPlayer.logger.hmi.log((int)10000000, (int)131159, (Object)string10);
                this.mediaPlayer.modelBank.mediaDisplayContextChoice.setValue((int)5);
            } else if (string10.equalsIgnoreCase((String)"video")) {
                this.mediaPlayer.logger.hmi.log((int)10000000, (int)131159, (Object)string10);
                this.mediaPlayer.modelBank.mediaDisplayContextChoice.setValue((int)6);
            } else if (string10.equalsIgnoreCase((String)"hmi_tv")) {
                this.mediaPlayer.logger.hmi.log((int)10000000, (int)131159, (Object)string10);
                this.mediaPlayer.modelBank.mediaDisplayContextChoice.setValue((int)3);
            } else if (string10.equalsIgnoreCase((String)"tv")) {
                this.mediaPlayer.logger.hmi.log((int)10000000, (int)131159, (Object)string10);
                this.mediaPlayer.modelBank.mediaDisplayContextChoice.setValue((int)4);
            } else {
                return -3;
            }
            return 0;
        }
        if (string.equalsIgnoreCase((String)CMD_ESTABLISH_AUDIO)) {
            StringTokenizer stringTokenizer;
            try {
                stringTokenizer = new StringTokenizer((String)((String)object));
            }
            catch (ClassCastException classCastException) {
                return -3;
            }
            String string12;
            String string11;
            try {
                string12 = stringTokenizer.nextToken();
                string11 = stringTokenizer.nextToken();
            }
            catch (NoSuchElementException noSuchElementException) {
                return -3;
            }
            int n2;
            int n;
            try {
                n2 = Integer.parseInt((String)string12);
                n = Integer.parseInt((String)string11);
            }
            catch (NumberFormatException numberFormatException) {
                return -3;
            }
            this.mediaPlayer.audioMgr.establishAudio((int)n2, (int)n);
            return 0;
        }
        if (string.equalsIgnoreCase((String)CMD_RELEASE_AUDIO)) {
            StringTokenizer stringTokenizer;
            try {
                stringTokenizer = new StringTokenizer((String)((String)object));
            }
            catch (ClassCastException classCastException) {
                return -3;
            }
            String string14;
            String string13;
            try {
                string14 = stringTokenizer.nextToken();
                string13 = stringTokenizer.nextToken();
            }
            catch (NoSuchElementException noSuchElementException) {
                return -3;
            }
            int n3;
            int n;
            try {
                n3 = Integer.parseInt((String)string14);
                n = Integer.parseInt((String)string13);
            }
            catch (NumberFormatException numberFormatException) {
                return -3;
            }
            this.mediaPlayer.audioMgr.releaseAudio((int)n3, (int)n);
            return 0;
        }
        if (string.equalsIgnoreCase((String)CMD_FADE_AUDIO)) {
            StringTokenizer stringTokenizer;
            try {
                stringTokenizer = new StringTokenizer((String)((String)object));
            }
            catch (ClassCastException classCastException) {
                return -3;
            }
            String string16;
            String string15;
            try {
                string16 = stringTokenizer.nextToken();
                string15 = stringTokenizer.nextToken();
            }
            catch (NoSuchElementException noSuchElementException) {
                return -3;
            }
            int n4;
            int n;
            try {
                n4 = Integer.parseInt((String)string16);
                n = Integer.parseInt((String)string15);
            }
            catch (NumberFormatException numberFormatException) {
                return -3;
            }
            this.mediaPlayer.audioMgr.fadeIn((int)n4, (int)n);
            return 0;
        }
        if (string.equalsIgnoreCase((String)CMD_SWITCH_NTSC)) {
            try {
                StringTokenizer stringTokenizer;
                stringTokenizer = new StringTokenizer((String)((String)object), (String)" ");
                String string17 = stringTokenizer.nextToken().trim().toUpperCase();
                String string18 = stringTokenizer.nextToken().trim().toUpperCase();
                boolean bl;
                if (string18.equals((Object)"TRUE")) {
                    bl = true;
                } else if (string18.equals((Object)"FALSE")) {
                    bl = false;
                } else {
                    return -3;
                }
                if (string17.equals((Object)"DVD")) {
                    this.mediaPlayer.getDisplayManager().setNTSCMode((byte)0, (boolean)bl);
                } else if (string17.equals((Object)"TV")) {
                    this.mediaPlayer.getDisplayManager().setNTSCMode((byte)1, (boolean)bl);
                } else if (string17.equals((Object)"AV1")) {
                    this.mediaPlayer.getDisplayManager().setNTSCMode((byte)2, (boolean)bl);
                } else if (string17.equals((Object)"AV2")) {
                    this.mediaPlayer.getDisplayManager().setNTSCMode((byte)3, (boolean)bl);
                } else {
                    return -3;
                }
                return 0;
            }
            catch (Exception exception) {
                return -3;
            }
        }
        if (string.equalsIgnoreCase((String)CMD_DATA_SET_PIC_FORMAT)) {
            int n;
            try {
                n = Integer.parseInt((String)((String)object));
            }
            catch (ClassCastException classCastException) {
                return -3;
            }
            catch (NumberFormatException numberFormatException) {
                return -3;
            }
            DataContent dataContent;
            try {
                dataContent = (DataContent)this.mediaPlayer.contentMgr.getActiveContent();
            }
            catch (ClassCastException classCastException) {
                return -2;
            }
            dataContent.setPictureFormat((int)n);
            return 0;
        }
        return -10;
    }

    private int processCommandSwitchSpeedThreshold(Object object) {
        boolean bl;
        try {
            bl = Boolean.valueOf((String)((String)object).trim()).booleanValue();
            this.mediaPlayer.logger.main.log((int)1000, (int)131160, (boolean)bl);
        }
        catch (Exception exception) {
            this.mediaPlayer.logger.main.log((int)1000, (int)131161, (Object)object);
            return -3;
        }
        try {
            if (bl) {
                this.mediaPlayer.speedListener.exceedsUpperThreshold();
            } else {
                this.mediaPlayer.speedListener.belowLowerThreshold();
            }
        }
        catch (Exception exception) {
            this.mediaPlayer.logger.main.log((int)1000, (int)131162, (boolean)bl, (Throwable)exception);
            return -1;
        }
        return 0;
    }
}

