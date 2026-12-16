/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

import de.audi.atip.sysapp.SysConst;

public class MediaConfiguration {
    private boolean[] installedList = new boolean[13];
    private boolean rippingEnabled = false;
    private boolean fileImportEnabled = false;
    private int systemVariant;

    public void init() {
        this.installedList[0] = SysConst.getSysConst(37) == 1;
        this.installedList[1] = SysConst.getSysConst(39) == 1;
        this.installedList[2] = SysConst.getSysConst(38) == 1;
        this.installedList[3] = SysConst.getSysConst(40) == 1;
        this.installedList[4] = false;
        this.installedList[5] = SysConst.getSysConst(36) == 1;
        this.installedList[10] = SysConst.getSysConst(60) == 1;
        this.installedList[6] = SysConst.getSysConst(35) == 1;
        this.installedList[7] = SysConst.getSysConst(45) != 0;
        this.installedList[9] = SysConst.getSysConst(42) == 1;
        this.installedList[8] = SysConst.getSysConst(46) == 1;
        this.installedList[11] = SysConst.getSysConst(59) == 1;
        this.installedList[12] = SysConst.getSysConst(63) == 1;
        String string = System.getProperty("media.config.aux", "");
        if (string.length() > 0) {
            if (string.equalsIgnoreCase("installed")) {
                this.installedList[9] = true;
            } else if (string.equalsIgnoreCase("notinstalled")) {
                this.installedList[9] = false;
            }
        }
        if ((string = System.getProperty("media.config.usb", "")).length() > 0) {
            if (string.equalsIgnoreCase("installed")) {
                this.installedList[10] = true;
            } else if (string.equalsIgnoreCase("notinstalled")) {
                this.installedList[10] = false;
            }
        }
        this.rippingEnabled = SysConst.getSysConst(58) == 1;
        this.fileImportEnabled = SysConst.getSysConst(57) == 1;
        this.systemVariant = SysConst.getSysConst(52);
    }

    public boolean isSourceInstalled(int n) {
        try {
            return this.installedList[n];
        }
        catch (IndexOutOfBoundsException indexOutOfBoundsException) {
            return false;
        }
    }

    public boolean isAMIEnabled() {
        return this.installedList[10];
    }

    public boolean isImportEnabled() {
        return this.rippingEnabled || this.fileImportEnabled;
    }

    public boolean isRippingEnabled() {
        return this.rippingEnabled;
    }

    public boolean isFileImportEnabled() {
        return this.fileImportEnabled;
    }

    public boolean isBasicCD() {
        return this.systemVariant == 1;
    }

    public boolean isBasicBT() {
        return this.systemVariant == 12 || this.systemVariant == 2 || this.systemVariant == 3;
    }

    public boolean isBasicNav() {
        return this.systemVariant == 10 || this.systemVariant == 4 || this.systemVariant == 11;
    }

    public boolean isBasicVariant() {
        return this.isBasicCD() || this.isBasicBT() || this.isBasicNav();
    }
}

