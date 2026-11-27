/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app;

import de.audi.atip.hmi.model.ModelGroup;
import de.audi.atip.hmi.modelaccess.RangeModelApp;
import de.audi.atip.sysapp.SysConst;
import de.audi.atip.util.IntegerList;
import de.audi.tghu.tone.app.ATIPServices;
import de.audi.tghu.tone.app.Const;
import de.audi.tghu.tone.app.ToneAppFull;
import de.audi.atip.hmi.modelaccess.HMIModelApp;

public class VolumeAccessController {
    public static final int STATUS_SLIDER_HIDDEN = 2;
    public static final int STATUS_SLIDER_ENABLED = 1;
    public static final int STATUS_SLIDER_DISABLED = 0;
    private static final int TA_ACCESS = 1;
    private static final int SDS_ACCESS = 2;
    private static final int PHONE_ACCESS = 4;
    private static final int NAVI_ACCESS = 8;
    private static final int LE_ACCESS = 16;
    private final ToneAppFull tone;
    private int taBlockCount = 0;
    private int sdsBlockCount = 0;
    private int rtBlockCount = 0;
    private int naviBlockCount = 0;
    private int leBlockCount = 0;
    private final IntegerList activeConnections = new IntegerList();
    private final IntegerList blockEntryConnections = new IntegerList();
    private final ModelGroup volumeModelGroup = new ModelGroup();
    private boolean sdsRegistered = false;
    private boolean naviRegistered = false;
    private boolean ringtoneplayerRegistered = false;

    VolumeAccessController(ToneAppFull toneAppFull) {
        this.tone = toneAppFull;
        this.updateLoweredVolumeAvailability(false);
        int n = SysConst.getSysConst(23);
        int n2 = SysConst.getSysConst(33);
        int n3 = SysConst.getSysConst(24);
        int n4 = SysConst.getSysConst(43);
        this.tone.logger.app.log(1000000, "VolumeAccessController: EOLFLAG_NAVI=%1 EOLFLAG_SDS=%2", (long)n, (long)n2);
        this.tone.logger.app.log(1000000, "VolumeAccessController: EOLFLAG_PHONE=%1 EOLFLAG_BLUETOOTH=%2", (long)n3, (long)n4);
        int n5 = n2 == 1 ? 0 : 2;
        this.tone.modelBank.volumeSDSRange.setStatus(n5);
        int n6 = n == 1 ? 1 : 2;
        this.tone.modelBank.volumeNavRange.setStatus(n6);
        int n7 = n3 == 1 || n4 == 1 ? 0 : 2;
        this.tone.modelBank.volumeTelRange.setStatus(n7);
        this.tone.modelBank.volumeTPRange.setStatus(1);
        if (Const.REGION_ASIA) {
            this.tone.logger.app.log(1000000, "[Asia] VolumeAccessController: Japan variant --> enable navi volume slider");
            this.enableNaviSlider(true);
        }
    }

    void updateLoweredVolumeAvailability(final boolean b) {
        final int sysConst = SysConst.getSysConst(23);
        this.tone.logger.app.log(1000000, 655499, b, sysConst);
        final int status = (sysConst == 1 || b) ? 1 : 2;
        if (this.tone.modelBank.volumeDecRange.getStatus() != 0) {
            this.tone.modelBank.volumeDecRange.setStatus(status);
        }
    }

    boolean isTAEnabled() {
        return this.isSliderEnabled(this.tone.modelBank.volumeTPRange);
    }

    boolean isNaviEnabled() {
        return this.isSliderEnabled(this.tone.modelBank.volumeNavRange);
    }

    boolean isSDSEnabled() {
        return this.isSliderEnabled(this.tone.modelBank.volumeSDSRange);
    }

    boolean isRingtoneEnabled() {
        return this.isSliderEnabled(this.tone.modelBank.volumeTelRange);
    }

    boolean isPhoneCallEnabled() {
        return this.isSliderEnabled(this.tone.modelBank.volumeTelCallRange);
    }

    boolean isLoweredVolEnabled() {
        return this.isSliderEnabled(this.tone.modelBank.volumeDecRange);
    }

    void enableSDSSlider(boolean bl) {
        this.tone.logger.app.log(10000000, "VolumeAccessController.enableSDSSlider( %1 )", bl);
        this.sdsRegistered = bl;
        int n = bl ? 1 : 0;
        this.updateSliderAccess(this.tone.modelBank.volumeSDSRange, this.sdsBlockCount, n);
    }

    void enableRingtoneSlider(boolean bl) {
        this.tone.logger.app.log(10000000, "VolumeAccessController.enableRingtoneSlider( %1 )", bl);
        this.ringtoneplayerRegistered = bl;
        int n = bl ? 1 : 0;
        this.updateSliderAccess(this.tone.modelBank.volumeTelRange, this.rtBlockCount, n);
    }

    void enableNaviSlider(boolean bl) {
        this.tone.logger.app.log(10000000, "VolumeAccessController.enableNaviSlider( %1 )", bl);
        this.naviRegistered = bl;
        int n = bl ? 1 : 0;
        this.updateSliderAccess(this.tone.modelBank.volumeNavRange, this.naviBlockCount, n);
    }

    void startConnection(int n) {
        this.tone.logger.app.log(10000000, 655500, (long)n);
        boolean bl = this.updateAccess(n, 0);
        if (bl) {
            this.tone.menuVolumeHandler.deactivateVolumeMenu();
        }
    }

    void stopConnection(int n) {
        this.tone.logger.app.log(10000000, 655501, (long)n);
        boolean bl = this.updateAccess(n, 1);
        if (bl) {
            this.tone.menuVolumeHandler.reactivateVolumeMenu();
        }
    }

    private boolean updateAccess(int n, int n2) {
        int n3;
        boolean bl = false;
        switch (n) {
            case 31: 
            case 32: 
            case 33: 
            case 34: 
            case 97: 
            case 98: 
            case 99: 
            case 100: 
            case 101: 
            case 102: 
            case 103: 
            case 104: 
            case 105: 
            case 106: 
            case 107: 
            case 110: 
            case 111: {
                this.updateBlockEntryConnections(n, n2);
                bl = this.updateTrackedConnections(n, n2);
                n3 = 31;
                break;
            }
            case 4: {
                this.updateBlockEntryConnections(n, n2);
                bl = this.updateTrackedConnections(n, n2);
                n3 = 15;
                break;
            }
            case 112: 
            case 113: 
            case 116: 
            case 117: {
                bl = this.updateTrackedConnections(n, n2);
                n3 = 31;
                break;
            }
            default: {
                n3 = 0;
            }
        }
        boolean bl2 = false;
        this.tone.logger.app.log(10000000, "VolumeAccessController.updateAccess(%2, %3) listOfTrackedConnsUnchanged:%1", (Object)String.valueOf(bl), (long)n, (long)n2);
        if (bl) {
            return bl2;
        }
        if (n3 != 0) {
            if (this.tone.logger.app.getCurrentLogThreshold() >= 10000000) {
                this.tone.logger.app.log(10000000, 655503, (Object)Integer.toBinaryString(n3), (long)n, (long)n2);
            }
            if ((n3 & 1) == 1) {
                this.volumeModelGroup.add(this.tone.modelBank.volumeTPRange);
                this.taBlockCount = this.updateBlockCount(this.taBlockCount, n2);
                bl2 |= this.updateSliderAccess(this.tone.modelBank.volumeTPRange, this.taBlockCount, n2);
            }
            if ((n3 & 2) == 2) {
                this.volumeModelGroup.add(this.tone.modelBank.volumeSDSRange);
                this.sdsBlockCount = this.updateBlockCount(this.sdsBlockCount, n2);
                bl2 |= this.updateSliderAccess(this.tone.modelBank.volumeSDSRange, this.sdsBlockCount, n2);
            }
            if ((n3 & 4) == 4) {
                this.volumeModelGroup.add(this.tone.modelBank.volumeTelRange);
                this.rtBlockCount = this.updateBlockCount(this.rtBlockCount, n2);
                bl2 |= this.updateSliderAccess(this.tone.modelBank.volumeTelRange, this.rtBlockCount, n2);
                this.volumeModelGroup.add(this.tone.modelBank.volumeTelCallRange);
                this.updateSliderAccess(this.tone.modelBank.volumeTelCallRange, this.rtBlockCount, n2);
            }
            if ((n3 & 8) == 8) {
                this.volumeModelGroup.add(this.tone.modelBank.volumeNavRange);
                this.naviBlockCount = this.updateBlockCount(this.naviBlockCount, n2);
                bl2 |= this.updateSliderAccess(this.tone.modelBank.volumeNavRange, this.naviBlockCount, n2);
            }
            if ((n3 & 0x10) == 16) {
                this.volumeModelGroup.add(this.tone.modelBank.volumeDecRange);
                this.leBlockCount = this.updateBlockCount(this.leBlockCount, n2);
                bl2 |= this.updateSliderAccess(this.tone.modelBank.volumeDecRange, this.leBlockCount, n2);
            }
        }
        this.volumeModelGroup.flush();
        this.volumeModelGroup.remove(this.tone.modelBank.volumeTPRange);
        this.volumeModelGroup.remove(this.tone.modelBank.volumeSDSRange);
        this.volumeModelGroup.remove(this.tone.modelBank.volumeTelRange);
        this.volumeModelGroup.remove(this.tone.modelBank.volumeTelCallRange);
        this.volumeModelGroup.remove(this.tone.modelBank.volumeNavRange);
        this.volumeModelGroup.remove(this.tone.modelBank.volumeDecRange);
        this.updateChangeMediator();
        return bl2;
    }

    void updateChangeMediator() {
        if (this.blockEntryConnections.size() > 0 || !this.tone.audioListener.isAMAvailable()) {
            int n;
            if (!this.isEntryBlockedByAPS() || this.tone.menuVolumeHandler.getActiveVolumeMenu() != 4) {
                this.unblockChangeMediator();
            }
            int n2 = (n = ATIPServices.getSystemModelBank().toneResetVolumeMenusChoice.getValue()) == 0 ? 1 : 0;
            ATIPServices.getSystemModelBank().toneResetVolumeMenusChoice.setValue(n2);
        }
    }

    void blockChangeMediator() {
        this.tone.logger.hmi.log(10000000, "VolumeAccessController.blockChangeMediator()");
        ATIPServices.getSystemModelBank().toneResetVolumeMenusChoice.setStatus(0);
    }

    void unblockChangeMediator() {
        this.tone.logger.hmi.log(10000000, "VolumeAccessController.unblockChangeMediator()");
        ATIPServices.getSystemModelBank().toneResetVolumeMenusChoice.setStatus(1);
    }

    boolean updateSliderAccess(RangeModelApp rangeModelApp, int n, int n2) {
        if (!this.tone.audioListener.isAMAvailable()) {
            this.tone.logger.app.log(1000000, "VolumeAccessController.updateSliderAccess(%1): AM unavailable --> STATUS_SLIDER_DISABLED", (long)rangeModelApp.getID());
            return this.updateRangeModelStatus(rangeModelApp, 0);
        }
        if (rangeModelApp.getID() == 100024 && !this.sdsRegistered) {
            this.tone.logger.app.log(1000000, "VolumeAccessController.updateSliderAccess(%1): SDSService not registered --> STATUS_SLIDER_DISABLED", (long)rangeModelApp.getID());
            return this.updateRangeModelStatus(rangeModelApp, 0);
        }
        if (rangeModelApp.getID() == 100023 && !this.naviRegistered) {
            this.tone.logger.app.log(1000000, "VolumeAccessController.updateSliderAccess(%1): DSINavigation not registered --> STATUS_SLIDER_DISABLED", (long)rangeModelApp.getID());
            return this.updateRangeModelStatus(rangeModelApp, 0);
        }
        if (rangeModelApp.getID() == 100026 && !this.ringtoneplayerRegistered) {
            this.tone.logger.app.log(1000000, "VolumeAccessController.updateSliderAccess(%1): RingTonePlayer not registered --> STATUS_SLIDER_DISABLED", (long)rangeModelApp.getID());
            return this.updateRangeModelStatus(rangeModelApp, 0);
        }
        if (n2 == 1 && n > 0) {
            return false;
        }
        return this.updateRangeModelStatus(rangeModelApp, n2);
    }

    private boolean updateRangeModelStatus(RangeModelApp rangeModelApp, int n) {
        int n2 = rangeModelApp.getStatus();
        if (n2 == 2) {
            this.tone.logger.app.log(10000000, "VolumeAccessController.updateRangeModelStatus(%1, %2) --> volume menu hidden!", (long)rangeModelApp.getID(), (long)n);
            return false;
        }
        this.tone.logger.app.log(10000000, "VolumeAccessController.updateRangeModelStatus(%1, %2)", (long)rangeModelApp.getID(), (long)n);
        if (n2 != n) {
            rangeModelApp.setStatus(n);
            return true;
        }
        return false;
    }

    private int updateBlockCount(int n, int n2) {
        int n3 = n + (n2 == 0 ? 1 : -1);
        if (n3 < 0) {
            n3 = 0;
        }
        return n3;
    }

    private boolean updateTrackedConnections(int n, int n2) {
        return this.updateConnections(this.activeConnections, n, n2);
    }

    private void updateBlockEntryConnections(int n, int n2) {
        this.updateConnections(this.blockEntryConnections, n, n2);
    }

    public boolean isEntryBlockedByAPS() {
        return this.blockEntryConnections.size() == 1 && this.blockEntryConnections.contains(4);
    }

    private boolean updateConnections(IntegerList integerList, int n, int n2) {
        boolean bl = true;
        if (n2 == 0) {
            if (!integerList.contains(n)) {
                integerList.add(n);
                bl = false;
            } else {
                this.tone.logger.app.log(10000000, "VolumeAccessController.updateConnections() --> started conn %1 already tracked", (long)n);
            }
        } else {
            int n3 = integerList.indexOf(n);
            if (n3 != -1) {
                integerList.remove(n3);
                bl = false;
            } else {
                this.tone.logger.app.log(10000000, "VolumeAccessController.updateConnections() --> stopped conn %1 not tracked anyway", (long)n);
            }
        }
        return bl;
    }

    private boolean isSliderEnabled(RangeModelApp rangeModelApp) {
        return rangeModelApp.getStatus() == 1;
    }
}

