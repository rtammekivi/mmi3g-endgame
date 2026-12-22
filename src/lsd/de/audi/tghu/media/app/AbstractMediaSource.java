/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.AudioManager;
import de.audi.tghu.media.app.ContentManager;
import de.audi.tghu.media.app.DSIServiceManager;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaChanger;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.MediaSource;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;

public abstract class AbstractMediaSource
implements MediaSource {
    private static final int MS_ICON_UNDEFINED = 0;
    private static final int MS_ICON_CD_DRIVE = 1;
    private static final int MS_ICON_CD_CHANGER_1 = 2;
    private static final int MS_ICON_CD_CHANGER_2 = 3;
    private static final int MS_ICON_CD_CHANGER_3 = 4;
    private static final int MS_ICON_CD_CHANGER_4 = 5;
    private static final int MS_ICON_CD_CHANGER_5 = 6;
    private static final int MS_ICON_CD_CHANGER_6 = 7;
    private static final int MS_ICON_CD_CHANGER_7 = 8;
    private static final int MS_ICON_CD_CHANGER_8 = 9;
    private static final int MS_ICON_CD_CHANGER_9 = 10;
    private static final int MS_ICON_CD_CHANGER_10 = 11;
    private static final int MS_ICON_CD_CHANGER_11 = 12;
    private static final int MS_ICON_CD_CHANGER_12 = 13;
    private static final int MS_ICON_CD_CHANGER_13 = 14;
    private static final int MS_ICON_CD_CHANGER_14 = 15;
    private static final int MS_ICON_CD_CHANGER_15 = 16;
    private static final int MS_ICON_CD_CHANGER_16 = 17;
    private static final int MS_ICON_CD_CHANGER_17 = 18;
    private static final int MS_ICON_CD_CHANGER_18 = 19;
    private static final int MS_ICON_DVD_DRIVE = 20;
    private static final int MS_ICON_DVD_CHANGER_1 = 21;
    private static final int MS_ICON_DVD_CHANGER_2 = 22;
    private static final int MS_ICON_DVD_CHANGER_3 = 23;
    private static final int MS_ICON_DVD_CHANGER_4 = 24;
    private static final int MS_ICON_DVD_CHANGER_5 = 25;
    private static final int MS_ICON_DVD_CHANGER_6 = 26;
    private static final int MS_ICON_DVD_CHANGER_7 = 27;
    private static final int MS_ICON_DVD_CHANGER_8 = 28;
    private static final int MS_ICON_DVD_CHANGER_9 = 29;
    private static final int MS_ICON_DVD_CHANGER_10 = 30;
    private static final int MS_ICON_DVD_CHANGER_11 = 31;
    private static final int MS_ICON_DVD_CHANGER_12 = 32;
    private static final int MS_ICON_DVD_CHANGER_13 = 33;
    private static final int MS_ICON_DVD_CHANGER_14 = 34;
    private static final int MS_ICON_DVD_CHANGER_15 = 35;
    private static final int MS_ICON_DVD_CHANGER_16 = 36;
    private static final int MS_ICON_DVD_CHANGER_17 = 37;
    private static final int MS_ICON_DVD_CHANGER_18 = 38;
    private static final int MS_ICON_SD_CARD_1 = 39;
    private static final int MS_ICON_SD_CARD_2 = 40;
    private static final int MS_ICON_HDD = 41;
    private static final int MS_ICON_TV_TUNER = 42;
    private static final int MS_ICON_AV_IN = 43;
    public static final int MS_ICON_EXT = 44;
    public static final int MS_ICON_AUX_IN = 45;
    public static final int MS_ICON_USB = 46;
    public static final int MS_ICON_BT = 47;
    public static final int MS_ICON_RCP = 48;
    public static final int MS_ICON_CD_CHANGER_EMPTY = 49;
    public static final int MS_ICON_DVD_CHANGER_EMPTY = 50;
    public static final int MS_ICON_SD_CARD_EMPTY = 51;
    private static int regionCodeChangesLeft = -1;
    protected final int source;
    protected final String srcName;
    private boolean startUpFinished = false;
    protected Object activateMutex = new Object();
    protected boolean active = false;
    private int error = 0;
    protected boolean loadingMedia = false;
    protected int loadedMedia = 0;
    protected int unreadableMedia = 0;
    protected boolean scanFinished = true;
    protected boolean dataLoading = true;
    protected boolean dataAvailable = false;
    protected MediaPlayer mediaPlayer;
    protected Logger logger;
    protected MediaModelBank modelBank;
    protected AudioManager audioMgr;
    protected ContentManager contentMgr;

    public AbstractMediaSource(MediaPlayer mediaPlayer, int n, String string) {
        this.mediaPlayer = mediaPlayer;
        this.logger = mediaPlayer.logger;
        this.modelBank = mediaPlayer.modelBank;
        this.audioMgr = mediaPlayer.audioMgr;
        this.contentMgr = mediaPlayer.contentMgr;
        this.source = n;
        this.srcName = string;
    }

    public int getSource() {
        return this.source;
    }

    public String getSourceName() {
        return this.srcName;
    }

    public boolean isStartUpFinished() {
        return this.startUpFinished;
    }

    protected final void setStartUpFinished() {
        if (!this.startUpFinished) {
            this.startUpFinished = true;
            this.mediaPlayer.sourceCtrl.sourceStartUpFinished(this.source);
        }
    }

    public final void setInitialised() {
        this.mediaPlayer.sourceCtrl.sourceInitialised(this.source, this.isInitialised());
    }

    public boolean isLoaded() {
        return true;
    }

    public boolean isEmpty() {
        return false;
    }

    public boolean isActive() {
        return this.active;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public boolean activateAudio() {
        this.logger.main.log(1000000, 131073, (Object)this.srcName);
        if (!this.isInitialised()) {
            this.logger.main.log(100000, 131074, (Object)this.srcName);
            return false;
        }
        this.active = true;
        synchronized (this.activateMutex) {
            if (this.activateDevice()) {
                this.mediaPlayer.contentMgr.setActiveContent(this.getActiveContentType(), true);
                this.establishAudio();
                this.flushActiveMediaGroup();
            }
        }
        return this.active;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public boolean activate() {
        this.logger.main.log(1000000, 131075, (Object)this.srcName);
        if (this.active) {
            this.establishAudio();
            this.logger.main.log(1000000, 131076, (Object)this.srcName);
            this.updateSourceIcon();
            this.flushActiveMediaGroup();
        } else if (!this.isInitialised()) {
            this.logger.main.log(100000, 131074, (Object)this.srcName);
        } else {
            synchronized (this.activateMutex) {
                if (this.activateDevice()) {
                    this.active = true;
                    this.updateActiveMediaModel();
                    this.flushActiveMediaGroup();
                    this.contentTypeChanged();
                }
            }
            if (this.isReadyToControl()) {
                this.enableContentControls();
            }
        }
        return this.active;
    }

    protected boolean activateDevice() {
        return true;
    }

    public void deactivate() {
        this.active = false;
        this.logger.main.log(1000000, 131077, (Object)this.srcName);
    }

    public abstract void establishAudio();

    public boolean isReadyForAudio() {
        return this.isLoaded() && this.error == 0;
    }

    public boolean isReadyToFadeIn() {
        return true;
    }

    public int slots() {
        return 1;
    }

    public int getActiveMedia() {
        return 0;
    }

    protected final void contentTypeChanged() {
        if (!this.active) {
            return;
        }
        this.mediaPlayer.contentMgr.setActiveContent(this.getActiveContentType(), false);
        this.establishAudio();
    }

    protected boolean isReadyToControl() {
        this.logger.main.log(100000000, 131078);
        return true;
    }

    protected void enableContentControls() {
        if (this.active) {
            this.mediaPlayer.contentMgr.getActiveContent().enableControls();
        }
    }

    protected void resetContentData() {
        if (this.active) {
            this.mediaPlayer.contentMgr.getActiveContent().resetData();
        }
    }

    protected void disableContentControls() {
        if (this.active) {
            this.mediaPlayer.contentMgr.getActiveContent().disableControls();
        }
    }

    public void playbackModeChanged() {
        if (this.active) {
            this.mediaPlayer.combiHandler.updateTitleLines();
        }
    }

    public void setError(int n) {
        this.logger.main.log(1000000, 131079, (Object)this.srcName, (long)n);
        this.error = n;
        this.updateActiveMediaModel();
    }

    public int getError() {
        return this.error;
    }

    public boolean setScanState(boolean bl) {
        this.logger.main.log(1000000, 131080, (Object)this.srcName, (Object)(this.scanFinished ? "finished" : "unfinished"));
        boolean bl2 = this.scanFinished != bl;
        this.scanFinished = bl;
        this.updateActiveMediaModel();
        if (this.isActive()) {
            this.modelBank.activeMediaScanningChoice.setValue(this.scanFinished ? 0 : 1);
        }
        return bl2;
    }

    public void setDataState(boolean bl, boolean bl2) {
        this.logger.main.log(1000000, 131081, (Object)this.srcName, (Object)(bl ? "loading" : "loaded"), (Object)(bl2 ? "data available" : "no data"));
        this.loadingMedia &= bl;
        this.dataLoading = bl;
        this.dataAvailable = bl2;
        this.updateActiveMediaModel();
    }

    protected boolean awaitsDevice() {
        return false;
    }

    protected void updateActiveMediaModel() {
        if (this.active) {
            if (this.error != 0) {
                switch (this.error) {
                    case 1: {
                        if (AbstractMediaSource.regionCodeChangesLeft == -1) {
                            AbstractMediaSource.regionCodeChangesLeft = this.mediaPlayer.storage.getRegionCodeChangesLeft();
                            this.mediaPlayer.modelBank.dvdRegionCodeChangesChoice.setValue(AbstractMediaSource.regionCodeChangesLeft);
                        }
                        this.logger.hmi.log(10000000, 131082, this.srcName, AbstractMediaSource.regionCodeChangesLeft);
                        this.mediaPlayer.modelBank.activeMediaChoice.setStatus(14);
                        break;
                    }
                    case 2: {
                        this.logger.hmi.log(10000000, 131083, this.srcName);
                        this.mediaPlayer.modelBank.activeMediaChoice.setStatus(16);
                        break;
                    }
                    case 3: {
                        this.logger.hmi.log(10000000, 131084, this.srcName);
                        this.mediaPlayer.modelBank.activeMediaChoice.setStatus(17);
                        break;
                    }
                    case 4: {
                        this.logger.hmi.log(10000000, 131085, this.srcName);
                        this.mediaPlayer.modelBank.activeMediaChoice.setStatus(13);
                        break;
                    }
                    case 6: {
                        this.logger.hmi.log(10000000, 131086, this.srcName);
                        this.mediaPlayer.modelBank.activeMediaChoice.setStatus(18);
                        break;
                    }
                    case 7: {
                        this.logger.hmi.log(10000000, 131087, this.srcName);
                        this.mediaPlayer.modelBank.activeMediaChoice.setStatus(17);
                        break;
                    }
                    case 9: {
                        this.logger.hmi.log(10000000, "[MS %1] set active media status 'overcurrent device'", this.srcName);
                        this.mediaPlayer.modelBank.activeMediaChoice.setStatus(20);
                        break;
                    }
                    case 8: {
                        this.logger.hmi.log(10000000, 131093, this.srcName);
                        this.mediaPlayer.modelBank.activeMediaChoice.setStatus(12);
                        this.updateActiveMediaNumber();
                        break;
                    }
                    case 5: {
                        this.logger.hmi.log(10000000, "[MS %1] set active media status 'no playable files (1)'", this.srcName);
                        this.mediaPlayer.modelBank.activeMediaChoice.setStatus(11);
                        this.updateActiveMediaNumber();
                        break;
                    }
                    default: {
                        this.logger.main.log(10000, 131089, this.srcName, this.error);
                        throw new IllegalArgumentException("unexpected media state error (e" + this.error + ")");
                    }
                }
            }
            else if (this.loadingMedia && !this.isEmpty() && this.unreadableMedia < this.slots()) {
                this.logger.hmi.log(10000000, "[MS %1] set active media status 'Waiting (1)'", this.srcName);
                this.mediaPlayer.modelBank.activeMediaChoice.setStatus(0);
                this.updateActiveMediaNumber();
            }
            else if (this.loadedMedia + this.unreadableMedia == 0) {
                if (this.isEmpty() && !this.loadingMedia && !this.awaitsDevice()) {
                    this.logger.hmi.log(10000000, 131091, this.srcName);
                    this.mediaPlayer.modelBank.activeMediaChoice.setValue(-1);
                    this.logger.hmi.log(10000000, "[MS %1] set active media status 'OK (1)'", this.srcName);
                    this.mediaPlayer.modelBank.activeMediaChoice.setStatus(1);
                }
                else {
                    this.logger.hmi.log(10000000, "[MS %1] set active media status 'Waiting (2)'", this.srcName);
                    this.mediaPlayer.modelBank.activeMediaChoice.setStatus(0);
                    this.updateActiveMediaNumber();
                }
            }
            else if (this.loadedMedia == 0) {
                this.logger.hmi.log(10000000, 131093, this.srcName);
                this.mediaPlayer.modelBank.activeMediaChoice.setStatus(12);
                this.updateActiveMediaNumber();
            }
            else if (this.dataLoading) {
                this.logger.hmi.log(10000000, "[MS %1] set active media status 'Waiting (3)'", this.srcName);
                this.mediaPlayer.modelBank.activeMediaChoice.setStatus(0);
                this.updateActiveMediaNumber();
            }
            else if (!this.dataAvailable) {
                if (this.scanFinished) {
                    this.logger.hmi.log(10000000, "[MS %1] set active media status 'no playable files (2)'", this.srcName);
                    this.mediaPlayer.modelBank.activeMediaChoice.setStatus(11);
                    this.updateActiveMediaNumber();
                }
                else {
                    this.logger.hmi.log(10000000, "[MS %1] set active media status 'Waiting (4)'", this.srcName);
                    this.mediaPlayer.modelBank.activeMediaChoice.setStatus(0);
                    this.updateActiveMediaNumber();
                }
            }
            else {
                this.updateActiveMediaNumber();
                this.logger.hmi.log(10000000, "[MS %1] set active media status 'OK (2)'", this.srcName);
                this.mediaPlayer.modelBank.activeMediaChoice.setStatus(1);
            }
            this.updateSourceIcon();
        }
    }

    private void updateActiveMediaNumber() {
        int n = this.getActiveMedia();
        int n2 = this.slots() > 1 ? n + 1 : 0;
        this.logger.hmi.log(10000000, 131094, (Object)this.srcName, (long)n2);
        this.mediaPlayer.modelBank.activeMediaChoice.setValue(n2);
        if (this.slots() > 1 && n >= 0) {
            this.mediaPlayer.modelBank.activeDiscLabel.setText(String.valueOf(n + 1));
            this.mediaPlayer.modelBank.activeMediaLabel.setText(String.valueOf(n + 1));
        } else {
            this.mediaPlayer.modelBank.activeDiscLabel.setText("");
            this.mediaPlayer.modelBank.activeMediaLabel.setText("");
        }
    }

    private void updateSourceIcon() {
        int n = this.isEmpty() ? -1 : this.getActiveMedia();
        int n2 = 0;
        if (this instanceof MediaChanger) {
            n2 = ((MediaChanger)((Object)this)).getMediaType(n);
        }
        int n3 = AbstractMediaSource.getSourceIcon(this.source, n, n2);
        ATIPServices.getSystemModelBank().sourceIconChoice.setValue(n3);
    }

    protected void flushActiveMediaGroup() {
        if (this.isActive()) {
            this.mediaPlayer.sourceCtrl.flushActiveMediaGroup();
        }
    }

    public static final int getSourceIcon(int n, int n2, int n3) {
        int n4;
        block0 : switch (n) {
            case 7: {
                n4 = 42;
                break;
            }
            case 8: {
                n4 = 43;
                break;
            }
            case 6: {
                n4 = 41;
                break;
            }
            case 5: {
                switch (n2) {
                    case -1: {
                        n4 = 51;
                        break block0;
                    }
                    case 1: {
                        n4 = 40;
                        break block0;
                    }
                }
                n4 = 39;
                break;
            }
            case 2: {
                n4 = 20;
                break;
            }
            case 0: {
                n4 = 1;
                break;
            }
            case 3: {
                switch (n2) {
                    case -1: {
                        n4 = 50;
                        break block0;
                    }
                    case 1: {
                        n4 = 22;
                        break block0;
                    }
                    case 2: {
                        n4 = 23;
                        break block0;
                    }
                    case 3: {
                        n4 = 24;
                        break block0;
                    }
                    case 4: {
                        n4 = 25;
                        break block0;
                    }
                    case 5: {
                        n4 = 26;
                        break block0;
                    }
                    case 6: {
                        n4 = 27;
                        break block0;
                    }
                    case 7: {
                        n4 = 28;
                        break block0;
                    }
                    case 8: {
                        n4 = 29;
                        break block0;
                    }
                    case 9: {
                        n4 = 30;
                        break block0;
                    }
                    case 10: {
                        n4 = 31;
                        break block0;
                    }
                    case 11: {
                        n4 = 32;
                        break block0;
                    }
                    case 12: {
                        n4 = 33;
                        break block0;
                    }
                    case 13: {
                        n4 = 34;
                        break block0;
                    }
                    case 14: {
                        n4 = 35;
                        break block0;
                    }
                    case 15: {
                        n4 = 36;
                        break block0;
                    }
                    case 16: {
                        n4 = 37;
                        break block0;
                    }
                    case 17: {
                        n4 = 38;
                        break block0;
                    }
                }
                n4 = 21;
                break;
            }
            case 1: {
                switch (n2) {
                    case -1: {
                        n4 = 49;
                        break block0;
                    }
                    case 1: {
                        n4 = 3;
                        break block0;
                    }
                    case 2: {
                        n4 = 4;
                        break block0;
                    }
                    case 3: {
                        n4 = 5;
                        break block0;
                    }
                    case 4: {
                        n4 = 6;
                        break block0;
                    }
                    case 5: {
                        n4 = 7;
                        break block0;
                    }
                    case 6: {
                        n4 = 8;
                        break block0;
                    }
                    case 7: {
                        n4 = 9;
                        break block0;
                    }
                    case 8: {
                        n4 = 10;
                        break block0;
                    }
                    case 9: {
                        n4 = 11;
                        break block0;
                    }
                    case 10: {
                        n4 = 12;
                        break block0;
                    }
                    case 11: {
                        n4 = 13;
                        break block0;
                    }
                    case 12: {
                        n4 = 14;
                        break block0;
                    }
                    case 13: {
                        n4 = 15;
                        break block0;
                    }
                    case 14: {
                        n4 = 16;
                        break block0;
                    }
                    case 15: {
                        n4 = 17;
                        break block0;
                    }
                    case 16: {
                        n4 = 18;
                        break block0;
                    }
                    case 17: {
                        n4 = 19;
                        break block0;
                    }
                }
                n4 = 2;
                break;
            }
            case 9: {
                switch (n3) {
                    case 14: {
                        n4 = 45;
                        break block0;
                    }
                    case 13: {
                        n4 = 48;
                        break block0;
                    }
                }
                n4 = 44;
                break;
            }
            case 10: {
                n4 = 46;
                break;
            }
            case 11: {
                n4 = 47;
                break;
            }
            case 12: {
                n4 = 52;
                break;
            }
            default: {
                n4 = 0;
            }
        }
        return n4;
    }

    protected boolean isUpdateValid(int n, int n2) {
        switch (n2) {
            case 1: {
                return true;
            }
            case 2: {
                this.logger.dsi.log(10000000, 131095, (Object)this.srcName, (long)n);
                return false;
            }
        }
        this.logger.dsi.log(10000, 131096, (Object)this.srcName, (long)n2, (long)n);
        this.logger.dsi.log(10000000, 131095, (Object)this.srcName, (long)n);
        return false;
    }

    public abstract void initDSIListeners(DSIServiceManager var1);

    protected void initDSINotifications(DSIBase dSIBase, DSIListener dSIListener, short[] sArray) {
        try {
            this.logger.dsi.log(10000000, 131097, (Object)this.srcName);
            dSIBase.setNotification(sArray, dSIListener);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000000, 131098, (Object)this.srcName, (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000000, 131099, (Object)this.srcName, (Throwable)dSIFatalException);
        }
    }

    protected void deinitDSINotifications(DSIBase dSIBase, DSIListener dSIListener) {
        try {
            this.logger.dsi.log(10000000, 131100, (Object)this.srcName);
            dSIBase.clearNotification(dSIListener);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000000, 131101, (Object)this.srcName, (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000000, 131102, (Object)this.srcName, (Throwable)dSIFatalException);
        }
    }

    public abstract int getActiveContentType();
    public abstract boolean isInitialised();
}
