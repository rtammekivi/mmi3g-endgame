/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaContent;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.audiostream.AudioStreamContent;
import de.audi.tghu.media.app.av.AVContent;
import de.audi.tghu.media.app.cdda.CDDAContent;
import de.audi.tghu.media.app.content.AbstractMultiMediaContent;
import de.audi.tghu.media.app.data.DataContent;
import de.audi.tghu.media.app.dvda.DVDAContent;
import de.audi.tghu.media.app.tvbroadcast.TVContent;
import de.audi.tghu.media.app.video.VideoContent;

public class ContentManager {
    private MediaPlayer mediaPlayer;
    private Logger logger;
    private MediaContent[] contentList = new MediaContent[10];
    private ChoiceModelApp activeContent;
    private boolean hmiVisible = false;
    private boolean combiHMIVisible = false;
    private boolean settingsReset = false;
    private boolean contentFullyActive = false;

    ContentManager() {
    }

    public ContentManager(MediaPlayer mediaPlayer) {
        this.mediaPlayer = mediaPlayer;
        this.logger = mediaPlayer.logger;
        this.initModels();
        this.initContent(0);
    }

    private void initModels() {
        this.activeContent = this.mediaPlayer.modelBank.contentTypeChoice;
        this.activeContent.setValue(-1);
        ATIPServices.getSystemModelBank().scopeChoice.setValue(0);
        this.mediaPlayer.modelBank.controlsEnabledChoice.setValue(0);
    }

    public void initActiveContent(int n) throws IllegalArgumentException {
        if (!this.isCTValid(n)) {
            throw new IllegalArgumentException("unsupported media content type");
        }
        if (this.getActiveContentType() != -1) {
            this.logger.main.log(1000, 131410);
            return;
        }
        this.activeContent.setValue(n);
        this.initContent(n);
    }

    public void setActiveContent(int n, boolean bl) throws IllegalArgumentException {
        if (!this.isCTValid(n)) {
            throw new IllegalArgumentException("unsupported media content type");
        }
        int n2 = this.getActiveContentType();
        if (n != n2) {
            if (n2 != -1 && this.contentFullyActive) {
                this.contentList[n2].deactivate();
                this.contentList[n2].setHMIVisible(0, false);
                this.contentList[n2].setHMIVisible(1, false);
            }
            this.initContent(n);
            n2 = n;
            this.activeContent.setValue(n2);
        }
        this.updateToneMediaSoftkeys();
        if (bl) {
            this.contentList[n2].activateAudio(this.mediaPlayer.sourceCtrl.getActiveSource());
        } else {
            this.contentList[n2].activate(this.mediaPlayer.sourceCtrl.getActiveSource());
        }
        this.contentFullyActive = true;
        if (this.hmiVisible) {
            this.contentList[n2].setHMIVisible(0, true);
        }
        if (this.combiHMIVisible) {
            this.contentList[n2].setHMIVisible(1, true);
        }
        this.logger.audio.log(1000000, 131411, (Object)this.contentList[n2].getContentName());
        this.contentList[n2].updateVolumelock();
    }

    public int getActiveContentType() {
        return this.activeContent.getValue();
    }

    public MediaContent getActiveContent() {
        int n = this.activeContent.getValue();
        if (n == -1) {
            return this.contentList[0];
        }
        return this.contentList[n];
    }

    public MediaContent getContent(int n) throws IllegalArgumentException {
        if (!this.isCTValid(n)) {
            throw new IllegalArgumentException("unsupported media content type");
        }
        this.initContent(n);
        return this.contentList[n];
    }

    public void initContentSettings() {
        MediaContent mediaContent;
        for (int i = 0; i < 10; ++i) {
            mediaContent = this.contentList[i];
            if (mediaContent != null) {
                if (this.settingsReset) {
                    mediaContent.resetSettings();
                    continue;
                }
                mediaContent.initSettings();
            }
        }
    }

    public void resetContentSettings() {
        this.settingsReset = true;
        if (!this.mediaPlayer.storage.isInitialised()) {
            return;
        }
        MediaContent mediaContent;
        for (int i = 0; i < 10; ++i) {
            mediaContent = this.contentList[i];
            if (mediaContent != null) {
                mediaContent.resetSettings();
            }
        }
    }

    public void setMixState(boolean bl) {
        AbstractMultiMediaContent abstractMultiMediaContent = (AbstractMultiMediaContent)this.contentList[0];
        if (abstractMultiMediaContent != null) {
            abstractMultiMediaContent.setMixState(bl);
        }
        if ((abstractMultiMediaContent = (AbstractMultiMediaContent)this.contentList[1]) != null) {
            abstractMultiMediaContent.setMixState(bl);
        }
        if ((abstractMultiMediaContent = (AbstractMultiMediaContent)this.contentList[3]) != null) {
            abstractMultiMediaContent.setMixState(bl);
        }
        this.mediaPlayer.modelBank.mixChoice.setValue(bl ? 1 : 0);
    }

    public void setRepeatMode(int n) {
        AbstractMultiMediaContent abstractMultiMediaContent = (AbstractMultiMediaContent)this.getContent(0);
        if (abstractMultiMediaContent != null && !abstractMultiMediaContent.isActive()) {
            abstractMultiMediaContent.setRepeatMode(n);
        }
        if ((abstractMultiMediaContent = (AbstractMultiMediaContent)this.getContent(1)) != null && !abstractMultiMediaContent.isActive()) {
            abstractMultiMediaContent.setRepeatMode(n);
        }
        if ((abstractMultiMediaContent = (AbstractMultiMediaContent)this.getContent(3)) != null && !abstractMultiMediaContent.isActive()) {
            abstractMultiMediaContent.setRepeatMode(n);
        }
    }

    public void setHMIVisible(int n, boolean bl) {
        switch (n) {
            case 0: {
                this.hmiVisible = bl;
                break;
            }
            case 1: {
                this.combiHMIVisible = bl;
                break;
            }
            default:
        }
        this.updateToneMediaSoftkeys();
        this.getActiveContent().setHMIVisible(n, bl);
    }

    public boolean isHMIVisible() {
        return this.hmiVisible;
    }

    private synchronized void initContent(int n) {
        if (this.contentList[n] != null) {
            return;
        }
        switch (n) {
            case 0: {
                this.contentList[0] = new CDDAContent(this.mediaPlayer);
                break;
            }
            case 1: {
                this.contentList[1] = new DataContent(this.mediaPlayer);
                break;
            }
            case 3: {
                this.contentList[3] = new DVDAContent(this.mediaPlayer);
                break;
            }
            case 2: {
                break;
            }
            case 4: {
                this.contentList[4] = new VideoContent(this.mediaPlayer);
                break;
            }
            case 5: {
                this.contentList[5] = new TVContent(this.mediaPlayer);
                break;
            }
            case 7: {
                this.contentList[7] = new AudioStreamContent(this.mediaPlayer);
                break;
            }
            case 6: {
                this.contentList[6] = new AVContent(this.mediaPlayer);
                break;
            }
            case 8: {
                break;
            }
            default: {
                this.logger.main.log(10000, 131412, (long)n);
                return;
            }
        }
        if (this.mediaPlayer.storage.isInitialised()) {
            if (this.settingsReset) {
                this.contentList[n].resetSettings();
            } else {
                this.contentList[n].initSettings();
            }
        }
    }

    private boolean isCTValid(int n) {
        if (n > -1 && n < 10) {
            return true;
        }
        this.logger.hmi.log(10000, 131412, (long)n);
        return false;
    }

    private void updateToneMediaSoftkeys() {
        if (this.hmiVisible) {
            int n2 = this.getActiveContentType();
            int n;
            switch (n2) {
                case 5: {
                    n = 3;
                    break;
                }
                case 6: 
                case 7: 
                case 9: {
                    n = 4;
                    break;
                }
                default: {
                    n = 2;
                }
            }
            this.logger.hmi.log(10000000, 131413, (long)n2, (long)n);
            ATIPServices.getSystemModelBank().amplifierSoftkeyChoice.setValue(n);
        }
    }
}

