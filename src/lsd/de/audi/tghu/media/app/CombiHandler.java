/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

import de.audi.tghu.media.app.audiostream.AudioStreamContent;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ModelGroup;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.sysapp.SystemModelBank;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaChanger;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.MediaSource;
import de.audi.atip.metrics.Distance;

public class CombiHandler
implements ButtonListener {
    private static final int TITLE_UNKNOWN = 0;
    private static final int TITLE_CD_DRIVE = 1;
    private static final int TITLE_CD_CHANGER = 2;
    private static final int TITLE_DVD_DRIVE = 3;
    private static final int TITLE_DVD_CHANGER = 4;
    private static final int TITLE_TV = 5;
    private static final int TITLE_AV = 6;
    private static final int TITLE_USB = 7;
    private static final int TITLE_USB_X = 8;
    private static final int TITLE_AUX = 9;
    private static final int TITLE_SD_X = 10;
    private static final int TITLE_HDD = 11;
    private static final int TITLE_BT = 12;
    private static final int TITLE_TRACKNAME = 13;
    private static final int TITLE_CHAPTER = 14;
    private static final int TITLE_SD = 15;
    private static final int TITLE_RCP = 16;
    private static final int TITLE_FILENAME = 17;
    private static final int TITLE_TRACK_NOT_PLAYABLE = 18;
    private static final int TITLE_AMI = 19;
    private static final int SUBTITLE_UNKNOWN = 0;
    private static final int SUBTITLE_STATE_EMPTY = 1;
    private static final int SUBTITLE_STATE_LOADING = 2;
    private static final int SUBTITLE_STATE_UNREADABLE = 3;
    private static final int SUBTITLE_STATE_REGION_CODE_ERROR = 4;
    private static final int SUBTITLE_STATE_CHILDLOCK = 5;
    private static final int SUBTITLE_STATE_NO_DEVICE = 7;
    private static final int SUBTITLE_STATE_NO_PLAYABLE_DATA = 8;
    private static final int SUBTITLE_MEDIA_NAME = 9;
    private static final int SUBTITLE_MIX_MEDIA_NAME = 10;
    private static final int SUBTITLE_REPEAT_MEDIA_NAME = 11;
    private static final int SUBTITLE_MIX_REPEAT_MEDIA_NAME = 12;
    private static final int SUBTITLE_FOLDER_NAME = 13;
    private static final int SUBTITLE_TV_STATION = 14;
    private static final int SUBTITLE_MIX_FOLDER_NAME = 15;
    private static final int SUBTITLE_REPEAT_FOLDER_NAME = 16;
    private static final int SUBTITLE_MIX_REPEAT_FOLDER_NAME = 17;
    private static final long HINT_TIME = 3000L;
    private MediaPlayer mediaPlayer;
    private Logger logger;
    private SystemModelBank sysModelBank;
    private ModelGroup titleLineGroup = new ModelGroup();
    private TimerEventListener timerListener = new TimerEventListener();
    private Timer hintTimer = new Timer("mediaCombiHintTimer", 5, null, this.timerListener, 3000L, true);
    private boolean autoExitBlocked = false;

    public CombiHandler(MediaPlayer mediaPlayer) {
        this.mediaPlayer = mediaPlayer;
        this.logger = mediaPlayer.logger;
        this.sysModelBank = ATIPServices.getSystemApp().getModelBank();
        this.initModels();
    }

    public void keyTyped(int n) {
        this.logger.hmi.log(10000000, 131407);
        if (this.autoExitBlocked) {
            this.logger.main.log(1000000, "[CombiHandler] auto-exit blocked");
        } else {
            this.mediaPlayer.modelBank.combiMediaListAutoexitButton.fireEvent(1);
        }
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    void combiMediaListEntered(int n) {
        this.unblockAutoExit();
        switch (n) {
            case 0: {
                this.mediaPlayer.modelBank.combiMediaListAutoexitButton.setStatus(0);
                break;
            }
            case 1: {
                this.mediaPlayer.modelBank.combiMediaListAutoexitButton.setStatus(1);
                break;
            }
            default:
        }
    }

    public void blockAutoExit() {
        this.logger.main.log(1000000, "[CombiHandler] block auto-exit");
        this.autoExitBlocked = true;
    }

    public void unblockAutoExit() {
        this.logger.main.log(1000000, "[CombiHandler] unblock auto-exit");
        this.autoExitBlocked = false;
    }

    private void initModels() {
        this.sysModelBank.combiMediaTitleChoice.setValue(0);
        this.sysModelBank.combiMediaSubtitleChoice.setValue(0);
        this.mediaPlayer.modelBank.combiMediaListAutoexitButton.setButtonListener(this);
        this.titleLineGroup.add(this.sysModelBank.combiMediaTitleChoice);
        this.titleLineGroup.add(this.sysModelBank.combiMediaSubtitleChoice);
    }

    public void updateTitleLines() {
        ChoiceModelApp choiceModelApp = this.mediaPlayer.modelBank.activeMediaChoice;
        int activeSourceTitle = 0;
        if (choiceModelApp.getValue() >= 0 && choiceModelApp.getStatus() == 1) {
            switch (this.mediaPlayer.contentMgr.getActiveContentType()) {
                case 4:
                    String text2 = this.mediaPlayer.modelBank.videoChapterNumberLabel.getText();
                    if (text2 != null && text2.length() > 0) {
                        activeSourceTitle = 14;
                    } else {
                        activeSourceTitle = getActiveSourceTitle();
                    }
                    break;
                case 1:
                    String text;
                    int activeSourceType = this.mediaPlayer.sourceCtrl.getActiveSourceType();
                    if (this.mediaPlayer.modelBank.mp3TrackDisplaySettingChoice.getValue() == 1 || activeSourceType == 6 || activeSourceType == 9) {
                        text = this.mediaPlayer.modelBank.trackNameLabel.getText();
                        activeSourceTitle = 13;
                    } else {
                        text = this.mediaPlayer.modelBank.dataFilenameLabel.getText();
                        activeSourceTitle = 17;
                    }
                    if (text == null || text.length() == 0 || text.equals(Distance.TEXT_NO_DISTANCE_AVAILABLE)) {
                        activeSourceTitle = getActiveSourceTitle();
                    }
                    break;
                default:
                    text = this.mediaPlayer.modelBank.trackNameLabel.getText();
                    if (text != null && text.length() > 0 && !text.equals(Distance.TEXT_NO_DISTANCE_AVAILABLE)) {
                        activeSourceTitle = 13;
                    } else {
                        activeSourceTitle = getActiveSourceTitle();
                    }
                    break;
            }
        } else {
            activeSourceTitle = getActiveSourceTitle();
        }
        int i = 0;
        switch (choiceModelApp.getStatus()) {
            case 0:
                i = 2;
                break;
            case 1:
                if (this.mediaPlayer.sourceCtrl.getActiveSourceType() == 7) {
                    i = 14;
                    break;
                } else if (choiceModelApp.getValue() < 0) {
                    if (this.mediaPlayer.sourceCtrl.getActiveSourceType() == 9 || this.mediaPlayer.sourceCtrl.getActiveSourceType() == 10 || this.mediaPlayer.sourceCtrl.getActiveSourceType() == 11 || this.mediaPlayer.sourceCtrl.getActiveSourceType() == 12) {
                        i = 7;
                    } else {
                        i = 1;
                    }
                    break;
                } else {
                    switch (this.mediaPlayer.contentMgr.getActiveContentType()) {
                        case 6:
                            i = 0;
                            break;
                        case 7:
                            MediaContent mediaContent = this.mediaPlayer.contentMgr.getActiveContent();
                            i = mediaContent instanceof AudioStreamContent && ((AudioStreamContent)mediaContent).hasArtist() ? 13 : 0;
                            break;
                        default:
                            boolean z = this.mediaPlayer.contentMgr.getActiveContentType() != 1 || this.mediaPlayer.modelBank.folderDepthChoice.getValue() == 0;
                            boolean z2 = this.mediaPlayer.modelBank.mixChoice.getValue() == 1;
                            boolean z3 = this.mediaPlayer.modelBank.repeatSettingChoice.getValue() != 0;
                            boolean z4 = this.mediaPlayer.modelBank.dataPlayingPlaylistChoice.getValue() == 1;
                            if (z2) {
                                if (z3 && !z4) {
                                    i = z ? 12 : 17;
                                } else {
                                    i = z ? 10 : 15;
                                }
                            } else if (z3 && !z4) {
                                i = z ? 11 : 16;
                            } else {
                                i = z ? 9 : 13;
                            }
                            break;
                    }
                }
                break;
            case 12:
                i = 3;
                break;
            case 11:
                i = 8;
                break;
            case 10:
                i = 7;
                break;
            case 16:
                i = 5;
                break;
            case 14:
            case 15:
                i = 4;
                break;
            default:
        }
        this.sysModelBank.combiMediaTitleChoice.setValue(activeSourceTitle);
        this.sysModelBank.combiMediaSubtitleChoice.setValue(i);
        this.titleLineGroup.flush();
    }

    public void showHintNotPlayable() {
        this.sysModelBank.combiMediaTitleChoice.setValue(18);
        this.titleLineGroup.flush();
        this.hintTimer.restart();
    }

    public void showHintEmpty() {
        this.sysModelBank.combiMediaTitleChoice.setValue(18);
        this.titleLineGroup.flush();
        this.hintTimer.restart();
    }

    private int getActiveSourceTitle() {
        int n = 0;
        switch (this.mediaPlayer.sourceCtrl.getActiveSourceType()) {
            case 0:
                n = 1;
                break;
            case 1:
                MediaChanger mediaChanger = (MediaChanger)((Object)this.mediaPlayer.sourceCtrl.getSource(1));
                n = 2;
                if (!(mediaChanger == null || !mediaChanger.isEmpty())) {
                    n = 1;
                }
                break;
            case 2:
                n = 3;
                break;
            case 3:
                MediaChanger mediaChanger2 = (MediaChanger)((Object)this.mediaPlayer.sourceCtrl.getSource(3));
                n = 4;
                if (!(mediaChanger2 == null || !mediaChanger2.isEmpty())) {
                    n = 3;
                }
                break;
            case 6:
                n = 11;
                break;
            case 5:
                MediaChanger mediaChanger3 = (MediaChanger)((Object)this.mediaPlayer.sourceCtrl.getSource(5));
                n = 15;
                if (!(mediaChanger3 == null || !mediaChanger3.isLoaded())) {
                    n = 10;
                }
                break;
            case 10:
                MediaChanger mediaChanger4 = (MediaChanger)((Object)this.mediaPlayer.sourceCtrl.getSource(10));
                n = 7;
                if (!(mediaChanger4 == null || mediaChanger4.slots() <= 1 || !mediaChanger4.isLoaded())) {
                    n = 8;
                }
                break;
            case 11:
                n = 12;
                break;
            case 9:
                n = 9;
                MediaSource mediaSource = this.mediaPlayer.sourceCtrl.getSource(9);
                if (mediaSource != null) {
                    if (mediaSource.isEmpty()) {
                        if (this.mediaPlayer.config.isAMIEnabled()) {
                            n = 19;
                        }
                        break;
                    }
                    if (mediaSource.getActiveContentType() == 1) {
                        n = 16;
                    }
                }
                break;
            case 7:
                n = 5;
                break;
            case 8:
                n = 6;
                break;
            default:
        }
        return n;
    }

    private class TimerEventListener
    implements TimerListener {
        private TimerEventListener() {
        }

        public void cancelTimer(Timer timer) {
        }

        public void fireTimer(Timer timer) {
            if (timer == CombiHandler.this.hintTimer) {
                ((CombiHandler)CombiHandler.this).logger.main.log(1000000, 131408);
                CombiHandler.this.updateTitleLines();
            } else {
                ((CombiHandler)CombiHandler.this).logger.main.log(1000, 131409, (Object)timer.getName());
            }
        }
    }
}

