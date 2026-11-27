/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.display;

import de.audi.atip.power.PowerEventListener;
import de.audi.tghu.media.app.ContentManager;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.display.DSIDisplayHandler;
import de.audi.tghu.media.app.display.DSIDisplayListener;
import de.audi.tghu.media.app.display.DisplayRanges;
import de.audi.tghu.media.app.display.DisplayStorage;
import org.dsi.ifc.displaymanagement.DSIDisplayManagement;

public class DisplayManager
implements PowerEventListener {
    public static final byte VIDEO_CONTEXT_NONE = -1;
    public static final byte VIDEO_CONTEXT_DVD = 0;
    public static final byte VIDEO_CONTEXT_TV = 1;
    public static final byte VIDEO_CONTEXT_AV1 = 2;
    public static final byte VIDEO_CONTEXT_AV2 = 3;
    public static final byte VIDEO_CONTEXT_VIDEO_FILE = 4;
    public static final byte VIDEO_CONTEXT_TV_DEFAULT = 5;
    private final ContentManager contentManager;
    final Logger logger;
    final MediaModelBank mmb;
    final DSIDisplayHandler dsi;
    final DSIDisplayListener dsiListener;
    final DisplayRanges ranges;
    final DisplayStorage storage;
    private byte activeVideoContext = (byte)-1;
    private int activeDisplayable = -1;
    private int activeTVDisplayContext = 3;
    private int activeVideoDisplayContext = 5;
    private boolean ntscActiveDVD = false;
    private boolean ntscActiveTV = false;
    private boolean ntscActiveAV1 = false;
    private boolean ntscActiveAV2 = false;

    public DisplayManager(MediaPlayer mediaPlayer, ContentManager contentManager) {
        this.logger = mediaPlayer.getLogger();
        this.mmb = mediaPlayer.getModelBank();
        this.contentManager = contentManager;
        this.storage = new DisplayStorage(this.logger, mediaPlayer.getStorage());
        this.dsi = new DSIDisplayHandler(this);
        this.dsiListener = new DSIDisplayListener(this);
        this.ranges = new DisplayRanges(this);
        this.logger.display.log(10000000, 131806);
        mediaPlayer.getDSIServiceManager().registerDSIListener((org.dsi.ifc.displaymanagement.DSIDisplayManagementListener.class).getName(), 0, this.dsiListener);
        mediaPlayer.powerEventListener.registerListener(this);
    }

    public void registerDSI(DSIDisplayManagement dSIDisplayManagement) {
        this.logger.display.log(10000000, 131807, (Object)dSIDisplayManagement);
        this.dsi.register(dSIDisplayManagement);
    }

    public void videoSettingLeft(int n) {
        this.logger.display.log(10000000, 131808, (long)n);
        this.ranges.resetDSIUpdateState();
        switch (n) {
            case 2: {
                this.storage.saveColor(this.activeVideoContext, this.ranges.getColor());
                break;
            }
            case 0: {
                this.storage.saveContrast(this.activeVideoContext, this.ranges.getContrast());
                break;
            }
            case 1: {
                this.storage.saveBrightness(this.activeVideoContext, this.ranges.getBrightness());
                break;
            }
            case 3: {
                this.storage.saveTint(this.activeVideoContext, this.ranges.getTint());
                break;
            }
            default: {
                this.logger.display.log(10000, 131809, (long)n);
            }
        }
        this.storage.flush();
    }

    public void processPowerEvent(int n) {
        if (n == 3) {
            if (this.ranges.haveSettingsChanged()) {
                this.logger.display.log(10000000, 131810);
                this.ranges.resetDSIUpdateState();
                this.storage.saveColor(this.activeVideoContext, this.ranges.getColor());
                this.storage.saveContrast(this.activeVideoContext, this.ranges.getContrast());
                this.storage.saveBrightness(this.activeVideoContext, this.ranges.getBrightness());
                this.storage.saveTint(this.activeVideoContext, this.ranges.getTint());
            } else {
                this.logger.display.log(10000000, 131811);
            }
        }
    }

    public void setActiveVideoContext(int n) {
        if (n == this.activeVideoContext) {
            this.logger.display.log(10000000, 131812, (long)n);
            return;
        }
        switch (n) {
            case 1: {
                this.logger.display.log(10000000, 131813);
                this.activeVideoContext = 1;
                this.activeDisplayable = 26;
                this.ranges.setTintMode(this.ntscActiveTV);
                break;
            }
            case 2: {
                this.logger.display.log(10000000, 131814);
                this.activeVideoContext = (byte)2;
                this.activeDisplayable = 26;
                this.ranges.setTintMode(this.ntscActiveAV1);
                break;
            }
            case 3: {
                this.logger.display.log(10000000, 131815);
                this.activeVideoContext = (byte)3;
                this.activeDisplayable = 26;
                this.ranges.setTintMode(this.ntscActiveAV2);
                break;
            }
            case 0: {
                this.logger.display.log(10000000, 131816);
                this.activeVideoContext = 0;
                this.activeDisplayable = 25;
                this.ranges.setTintMode(this.ntscActiveDVD);
                break;
            }
            case 4: {
                this.logger.display.log(10000000, 131817);
                this.activeVideoContext = (byte)4;
                this.activeDisplayable = 25;
                break;
            }
            case 5: {
                this.logger.display.log(10000000, 131818);
                this.activeVideoContext = (byte)5;
                this.activeDisplayable = 26;
                break;
            }
            default: {
                this.activeVideoContext = (byte)-1;
                this.activeDisplayable = -1;
            }
        }
        if (this.activeVideoContext == 5) {
            this.dsi.setBrightness(0);
            this.dsi.setColor(0);
            this.dsi.setContrast(0);
            this.dsi.setTint(0);
        } else if (this.activeVideoContext != -1) {
            int n2 = this.storage.loadBrightness(this.activeVideoContext);
            this.dsi.setBrightness(n2);
            int n3 = this.storage.loadColor(this.activeVideoContext);
            this.dsi.setColor(n3);
            int n4 = this.storage.loadContrast(this.activeVideoContext);
            this.dsi.setContrast(n4);
            int n5 = this.storage.loadTint(this.activeVideoContext);
            this.dsi.setTint(n5);
        }
    }

    public void setNTSCMode(byte by, boolean bl) {
        this.logger.display.log(10000000, 131819, bl, (long)by);
        switch (by) {
            case 2: {
                this.ntscActiveAV1 = bl;
                break;
            }
            case 3: {
                this.ntscActiveAV2 = bl;
                break;
            }
            case 1: {
                this.ntscActiveTV = bl;
                break;
            }
            case 0: {
                this.ntscActiveDVD = bl;
                break;
            }
            default:
        }
        if (by == this.activeVideoContext) {
            this.ranges.setTintMode(bl);
        }
    }

    public void resetSettings() {
        this.logger.display.log(10000000, 131820);
        try {
            byte[] byArray = new byte[]{1, 2, 3};
            for (int i = 0; i < byArray.length; ++i) {
                byte by = byArray[i];
                this.storage.removeBrightness(by);
                this.storage.removeColor(by);
                this.storage.removeContrast(by);
                this.storage.removeTint(by);
            }
            this.dsi.setBrightness(0);
            this.dsi.setColor(0);
            this.dsi.setContrast(0);
            this.dsi.setTint(0);
        }
        catch (Exception exception) {
            this.logger.display.log(10000, 131821, (Throwable)exception);
        }
    }

    public void setActiveDisplayContexts(int n, int n2) {
        this.activeTVDisplayContext = n;
        this.activeVideoDisplayContext = n2;
        this.updateDisplayContextModel();
    }

    void updateDisplayContextModel() {
        switch (this.contentManager.getActiveContentType()) {
            case 5: 
            case 6: {
                this.mmb.displayContextVideoSettingsChoice.setValue(this.activeTVDisplayContext);
                break;
            }
            default: {
                this.mmb.displayContextVideoSettingsChoice.setValue(this.activeVideoDisplayContext);
            }
        }
    }

    byte getActiveVideoContext() {
        return this.activeVideoContext;
    }

    int getActiveDisplayable() {
        return this.activeDisplayable;
    }

}

