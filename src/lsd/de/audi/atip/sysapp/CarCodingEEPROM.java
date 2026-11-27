/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.sysapp;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.sysapp.SysConst;

public class CarCodingEEPROM {
    private final int HW_VARIANT_BASIC_EU = 85;
    private final int HW_VARIANT_BASIC_BT = 86;
    private final int HW_VARIANT_BASIC_BT_NAV = 87;
    private final int HW_VARIANT_BASIC_BT_NAV_PHONE = 88;
    private final int HW_VARIANT_HIGH_NAV_PHONE = 92;
    private final int APP_DEAKTIVATION_SDS_MASK = 1;
    private final int APP_DEAKTIVATION_NAV_MASK = 2;
    private static final int[] HWVersionAddress = new int[]{3, 0, 0, 0, 0, 0, 0, 18};
    private static final int[] SteeringWheelDerivatAddress = new int[]{3, 0, 0, 0, 0, 0, 16, 2};
    private static final int[] ConfigurationLineAddress = new int[]{3, 0, 0, 0, 0, 0, 16, 4};
    private static final int[] VehicleModelLineAddress = new int[]{3, 0, 0, 0, 0, 0, 16, 6};
    private static final int[] VehicleDerivatAddress = new int[]{3, 0, 0, 0, 0, 0, 16, 8};
    private static final int[] MFL_PRESENT_PATH = new int[]{3, 0, 0, 0, 0, 0, 16, 48};
    private static final int[] hfpActivationAddress = new int[]{3, 0, 0, 0, 0, 0, 20, 35};
    private static final int[] APP_DEACTIVATION_PATH = new int[]{3, 0, 0, 0, 0, 0, 17, 1};
    private static final int[] AMI_ACTIVATION_PATH = new int[]{3, 0, 0, 0, 0, 0, 20, 40};
    private static final int[] MEDIA_IMPORT_RIPPING_PATH = new int[]{3, 0, 0, 0, 0, 0, 20, 37};
    private static final int[] MEDIA_APT_IMPORT_RIPPING_PATH = new int[]{3, 0, 0, 0, 0, 0, 17, 13};
    private StorageManager sm;
    private LogChannel log;
    private boolean highNoNad = false;
    private int SteeringWheelDerivat = -1;
    private int ConfigurationLine = -1;
    private int VehicleModelLine = -1;
    private int VehicleDerivat = -1;
    private byte[] HWVariant = new byte[]{0, 93, 10};
    private int MFL = -1;
    private int hfpActivation = -1;
    private int appDeaktivation = 0;
    private int amiFlags = 0;
    private int mediaImportFlags = 0;
    private int mediaAPTImportFlags = 0;

    CarCodingEEPROM(LogChannel logChannel) {
        this.log = logChannel;
        this.sm = Framework.getStorageManager();
        try {
            this.SteeringWheelDerivat = this.sm.getInt(SteeringWheelDerivatAddress, -1);
            this.ConfigurationLine = this.sm.getInt(ConfigurationLineAddress, -1);
            this.VehicleModelLine = this.sm.getInt(VehicleModelLineAddress, -1);
            this.VehicleDerivat = this.sm.getInt(VehicleDerivatAddress, -1);
            this.HWVariant = this.sm.getByteArray(HWVersionAddress, this.HWVariant);
            this.MFL = this.sm.getInt(MFL_PRESENT_PATH, -1);
            this.hfpActivation = this.readPhoneFlags();
            this.appDeaktivation = this.sm.getInt(APP_DEACTIVATION_PATH, 0);
            this.amiFlags = this.readAMIFlags();
            this.mediaImportFlags = this.readMediaImportFlags();
            this.mediaAPTImportFlags = this.readMediaAPTImportFlags(this.mediaImportFlags);
        }
        catch (Exception exception) {
            exception.printStackTrace();
            Framework.getErrorManager().handleError(exception, "Reading car coding options failed! Cannot access SysConst!", 0, 3, 1);
        }
    }

    private int readPhoneFlags() {
        try {
            byte[] byArray = Framework.getStorageManager().getByteArray(hfpActivationAddress, new byte[]{0, 0, 1});
            if (byArray.length > 2) {
                return byArray[2] & 7;
            }
            return 7;
        }
        catch (Exception exception) {
            return 7;
        }
    }

    int getEOLFlagHFPActivation() {
        this.log.log(10000000, 2031855, (Object)Integer.toBinaryString(this.hfpActivation));
        if (this.HWVariant[2] == 85) {
            return 0;
        }
        switch (this.hfpActivation & 1) {
            case 0: {
                return 0;
            }
            case 1: {
                return 1;
            }
        }
        return -1;
    }

    int getEOLFlagBTActivation() {
        this.log.log(10000000, 0x1F00F0, (Object)Integer.toBinaryString(this.hfpActivation));
        switch (this.hfpActivation & 2) {
            case 0: {
                return 0;
            }
            case 2: {
                return 1;
            }
        }
        return -1;
    }

    int getEOLFlagNADActivation() {
        this.log.log(10000000, 0x1F00F1, (Object)Integer.toBinaryString(this.hfpActivation));
        if (this.highNoNad) {
            return 0;
        }
        switch (this.hfpActivation & 4) {
            case 0: {
                return 0;
            }
            case 4: {
                return 1;
            }
        }
        return -1;
    }

    int getEOLFlagSteeringWheel() {
        switch (this.SteeringWheelDerivat) {
            case 0: {
                return 0;
            }
            case 1: {
                return 1;
            }
        }
        return -1;
    }

    int getEOLFlagVehicleLine() {
        switch (this.ConfigurationLine) {
            case 0: {
                return 3;
            }
            case 1: {
                return 0;
            }
            case 2: {
                return 1;
            }
            case 3: {
                return 2;
            }
        }
        return -1;
    }

    int getEOLFlagVehicleType() {
        switch (this.VehicleModelLine) {
            case 0: {
                return 0;
            }
            case 1: {
                return 5;
            }
            case 2: {
                return 1;
            }
            case 3: {
                return 6;
            }
            case 4: {
                return 2;
            }
            case 5: {
                return 4;
            }
            case 6: {
                return 3;
            }
            case 7: {
                return 7;
            }
            case 8: {
                return 8;
            }
            case 9: {
                return 9;
            }
        }
        return -1;
    }

    int getEOLFlagHWVersion() {
        this.highNoNad = false;
        switch (this.HWVariant[2]) {
            case 85: {
                return 1;
            }
            case 86: {
                if (SysConst.getSysConst(52) == 3) {
                    System.out.println("\n#########\n# BASIC BT NAR\n#########");
                    return 3;
                }
                return 2;
            }
            case 87: {
                return 10;
            }
            case 88: {
                return 11;
            }
            case 92: {
                System.out.println("High Nav Phone: " + this.HWVariant[2]);
                return SysConst.getSysConst(52);
            }
        }
        System.out.println("High Nav: " + this.HWVariant[2]);
        this.highNoNad = true;
        return SysConst.getSysConst(52);
    }

    int getEOLFlagVehicleSubType() {
        switch (this.VehicleDerivat) {
            case 0: {
                return 0;
            }
            case 1: {
                return 1;
            }
            case 2: {
                return 3;
            }
            case 3: {
                return 2;
            }
            case 4: {
                return 4;
            }
            case 5: {
                return 5;
            }
            case 6: {
                return 6;
            }
        }
        return -1;
    }

    int getEOLFlagMFL() {
        switch (this.MFL) {
            case 0: {
                return 0;
            }
            case 1: {
                return 1;
            }
        }
        return -1;
    }

    int getEOLFlagSDS() {
        return (this.appDeaktivation & 1) == 0 ? 1 : 0;
    }

    int getEOLFlagNav() {
        return (this.appDeaktivation & 2) == 0 ? 1 : 0;
    }

    int readAMIFlags() {
        try {
            int n = this.sm.getInt(AMI_ACTIVATION_PATH, 7);
            return n & 7;
        }
        catch (Exception exception) {
            Framework.getLogChannel("App.Media.Main").log(10000, 2031858, (Throwable)exception);
            return 7;
        }
    }

    int readMediaImportFlags() {
        try {
            int n = this.sm.getInt(MEDIA_IMPORT_RIPPING_PATH, 0);
            return n & 3;
        }
        catch (Exception exception) {
            return 0;
        }
    }

    int readMediaAPTImportFlags(int n) {
        try {
            int n2 = this.sm.getInt(MEDIA_APT_IMPORT_RIPPING_PATH, n);
            return n2 & 3;
        }
        catch (Exception exception) {
            return 0;
        }
    }

    int getAMIFlags() {
        return this.amiFlags;
    }

    int getMediaImportFlags() {
        return this.mediaImportFlags;
    }

    int getMediaAPTImportFlags() {
        return this.mediaAPTImportFlags;
    }
}

