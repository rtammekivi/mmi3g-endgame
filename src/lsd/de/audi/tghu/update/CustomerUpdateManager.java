/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.update;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.swdl.CustomerUpdate;
import de.audi.atip.swdl.CustomerUpdateModelAccess;

public class CustomerUpdateManager {
    public static final int PROGRESS_NONE = 0;
    public static final int PROGRESS_SELECTION = 1;
    public static final int PROGRESS_SELECTION_DONE = 2;
    public static final int PROGRESS_DOWNLOADING = 3;
    public static final int PROGRESS_SUMMARY = 4;
    public static final int NO_PENDING_CUSTOMER_UPDATE = 0;
    public static final int PENDING_CUSTOMER_UPDATE_REBOOT = 1;
    public static final int PENDING_CUSTOMER_UPDATE_NO_REBOOT = 2;
    private static CustomerUpdateManager instance = null;
    private LogChannel logCustSwdl = null;
    private boolean swdlActive = false;
    private int pendingCU = 0;
    private CustomerUpdateModelAccess modelAccess = null;
    private CustomerUpdate swdl = null;

    private CustomerUpdateManager() {
        this.logCustSwdl = Framework.getLogChannel("App.Swdl.Customer");
    }

    static CustomerUpdateManager getInstance() {
        if (instance == null) {
            instance = new CustomerUpdateManager();
        }
        return instance;
    }

    public void setCustomerUpdate(CustomerUpdate customerUpdate) {
        this.swdl = customerUpdate;
        this.triggerPendingCustomerUpdate();
    }

    public void setModelAccess(CustomerUpdateModelAccess customerUpdateModelAccess) {
        this.modelAccess = customerUpdateModelAccess;
        this.triggerPendingCustomerUpdate();
    }

    public void prepareJumpToCustomerUpdate() {
        if (this.isSwdlAvailable() && this.isModelAccessAvailable()) {
            this.modelAccess.getDirectJumpChoice().setValue(1);
        } else {
            this.logCustSwdl.log(100000, "CustomerUpdateManager.prepareJumpToCustomerUpdate: Services not yet available!");
        }
    }

    public void resetJumpToCustomerUpdate() {
        if (this.isModelAccessAvailable()) {
            this.modelAccess.getDirectJumpChoice().setValue(0);
        } else {
            this.logCustSwdl.log(100000, "CustomerUpdateManager.resetJumpToCustomerUpdate: Services not yet available!");
        }
    }

    public void abortProgress() {
        this.logCustSwdl.log(1000000, "CustomerUpdateManager.abortProgress()");
        if (this.isSwdlAvailable()) {
            this.swdl.abortProgress();
        } else {
            this.logCustSwdl.log(100000, "CustomerUpdateManager.abortProgress: Services are not yet available!");
        }
    }

    public void abortProgressError() {
        this.logCustSwdl.log(1000000, "CustomerUpdateManager.abortProgressError()");
        if (this.isSwdlAvailable()) {
            this.swdl.abortProgressError();
        } else {
            this.logCustSwdl.log(100000, "CustomerUpdateManager.abortProgressError: Services are not yet available!");
        }
    }

    public void abortProgressInterrupt() {
        this.logCustSwdl.log(1000000, "CustomerUpdateManager.abortProgressInterrupt()");
        if (this.isSwdlAvailable()) {
            this.swdl.abortProgressInterrupt();
        } else {
            this.logCustSwdl.log(100000, "CustomerUpdateManager.abortProgressInterrupt: Services are not yet available!");
        }
    }

    public void abortSelection() {
        this.logCustSwdl.log(1000000, "CustomerUpdateManager.abortSelection()");
        if (this.isSwdlAvailable()) {
            this.swdl.abortSelection();
        } else {
            this.logCustSwdl.log(100000, "CustomerUpdateManager.abortSelection: Services are not yet available!");
        }
    }

    public void leaveCustomerUpdate() {
        this.logCustSwdl.log(1000000, "CustomerUpdateManager.leaveCustomerUpdate()");
        if (this.isSwdlAvailable()) {
            this.swdl.leaveCustomerUpdate();
        } else {
            this.logCustSwdl.log(100000, "CustomerUpdateManager.leaveCustomerUpdate: Services are not yet available!");
        }
    }

    public void readyForCustomerUpdate() {
        this.logCustSwdl.log(1000000, "CustomerUpdateManager.readyForCustomerUpdate()");
        if (this.isSwdlAvailable()) {
            this.swdl.readyForCustomerUpdate();
        } else {
            this.logCustSwdl.log(100000, "CustomerUpdateManager.readyForCustomerUpdate: Services are not yet available!");
        }
    }

    public boolean isSwdlActive() {
        return this.swdlActive;
    }

    public void startCustomerUpdate(boolean bl) {
        this.logCustSwdl.log(1000000, "CustomerUpdateManager.startCustomerUpdate(reboot=%1)", bl);
        this.pendingCU = 0;
        if (this.isSwdlAvailable() && this.isModelAccessAvailable()) {
            if (this.isSwdlActive()) {
                this.logCustSwdl.log(100000, "CustomerUpdateManager.startCustomerUpdate: A customer update is already active!");
            } else {
                this.setSwdlActive();
                this.swdl.initCustomerUpdate(this.modelAccess, 0, -1, bl);
            }
        } else {
            this.logCustSwdl.log(100000, "CustomerUpdateManager.startCustomerUpdate: Services are not yet available!");
            if (bl) {
                this.pendingCU = 1;
            } else {
                this.pendingCU = 2;
            }
            this.setSwdlInactive();
        }
    }

    public boolean startNavDBCopy() {
        this.logCustSwdl.log(1000000, "CustomerUpdateManager.startNavDBCopy()");
        if (this.isSwdlAvailable() && this.isModelAccessAvailable()) {
            if (this.isSwdlActive()) {
                this.logCustSwdl.log(100000, "CustomerUpdateManager.startNavDBCopy: A customer update is already active!");
                return false;
            }
            this.setSwdlActive();
            this.swdl.initCustomerUpdate(this.modelAccess, 2, 0, false);
            return true;
        }
        this.logCustSwdl.log(100000, "CustomerUpdateManager.startNavDBCopy: Services are not yet available!");
        this.setSwdlInactive();
        return false;
    }

    public boolean activateNavDB(String string) {
        this.logCustSwdl.log(1000000, "CustomerUpdateManager.activateNavDB(path=%1)", (Object)string);
        if (this.isSwdlAvailable() && this.isModelAccessAvailable()) {
            if (this.isSwdlActive()) {
                this.logCustSwdl.log(100000, "CustomerUpdateManager.activateNavDB: A customer update is already active!");
                return false;
            }
            int n = this.mountPathToMediaID(string);
            if (n < 0) {
                this.logCustSwdl.log(100000, "CustomerUpdateManager.activateNavDB: Illegal path %1!", (Object)string);
                return false;
            }
            this.setSwdlActive();
            this.swdl.initCustomerUpdate(this.modelAccess, n, n, false);
            return true;
        }
        this.logCustSwdl.log(100000, "CustomerUpdateManager.activateNavDB: Services are not yet available!");
        this.setSwdlInactive();
        return false;
    }

    public void downloadCompleted() {
        this.logCustSwdl.log(1000000, "CustomerUpdateManager.downloadCompleted()");
        this.setSwdlInactive();
    }

    private void triggerPendingCustomerUpdate() {
        switch (this.pendingCU) {
            case 1: {
                this.startCustomerUpdate(true);
                break;
            }
            case 2: {
                this.startCustomerUpdate(false);
                break;
            }
            default:
        }
    }

    private void setSwdlActive() {
        this.swdlActive = true;
        this.getSwdlInProgressChoice().setValue(1);
    }

    private void setSwdlInactive() {
        this.getSwdlInProgressChoice().setValue(0);
        this.swdlActive = false;
    }

    private boolean isSwdlAvailable() {
        return this.swdl != null;
    }

    private boolean isModelAccessAvailable() {
        return this.modelAccess != null;
    }

    private ChoiceModelApp getSwdlInProgressChoice() {
        return Framework.getSysApp().getModelBank().swdlInProgressChoice;
    }

    private int mountPathToMediaID(String string) {
        if (string == null) {
            return -1;
        }
        if (string.startsWith("/fs/sd0")) {
            return 4;
        }
        if (string.startsWith("/mnt/sdcard1")) {
            return 4;
        }
        if (string.startsWith("/fs/sd1")) {
            return 5;
        }
        if (string.startsWith("/mnt/sdcard2")) {
            return 5;
        }
        if (string.startsWith("/fs/cd")) {
            return 2;
        }
        return -1;
    }
}

