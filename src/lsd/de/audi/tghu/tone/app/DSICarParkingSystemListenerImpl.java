/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app;

import de.audi.tghu.tone.app.ToneAppFull;
import org.dsi.ifc.carparkingsystem.DSICarParkingSystemListener;
import org.dsi.ifc.carparkingsystem.DistanceValuesFront;
import org.dsi.ifc.carparkingsystem.DistanceValuesRear;
import org.dsi.ifc.carparkingsystem.ParkingSystemCapabilities;
import org.dsi.ifc.carparkingsystem.RVCInfo;

public class DSICarParkingSystemListenerImpl
implements DSICarParkingSystemListener {
    private final ToneAppFull tone;

    DSICarParkingSystemListenerImpl(ToneAppFull toneAppFull) {
        this.tone = toneAppFull;
    }

    public void updateParkingSystemCapabilities(ParkingSystemCapabilities parkingSystemCapabilities, int n) {
        if (parkingSystemCapabilities != null && n == 1) {
            this.tone.logger.app.log(1000000, 655460, (long)parkingSystemCapabilities.entertainmentVolume);
            switch (parkingSystemCapabilities.entertainmentVolume) {
                case 2: {
                    this.tone.volSliderController.updateLoweredVolumeAvailability(true);
                    break;
                }
                case 0: {
                    this.tone.volSliderController.updateLoweredVolumeAvailability(false);
                    break;
                }
                default:
            }
        }
    }

    public void asyncException(int n, String string, int n2) {
        this.tone.logger.app.log(10000, 655461, (Object)string, (long)n, (long)n2);
    }

    public void acknowledgePopup(int n) {
    }

    public void acknowledgePopupSvc(int n) {
    }

    public void cancelPopupSvc(int n) {
    }

    public void updateActiveSvcMode(int n, int n2) {
    }

    public void cancelPopup(int n) {
    }

    public void requestPopup(int n) {
    }

    public void updateActiveOpsRvcMode(int n, int n2) {
    }

    public void updateAPSDefaultParkingMode(int n, int n2) {
    }

    public void updateAPSFrequenceFront(int n, int n2) {
    }

    public void updateAPSFrequenceRear(int n, int n2) {
    }

    public void updateAPSMute(boolean bl, int n) {
    }

    public void updateAPSVolumeFront(int n, int n2) {
    }

    public void updateAPSVolumeRear(int n, int n2) {
    }

    public void updateDistanceValuesFront(DistanceValuesFront distanceValuesFront, int n) {
    }

    public void updateDistanceValuesRear(DistanceValuesRear distanceValuesRear, int n) {
    }

    public void updateRVCBrightness(int n, int n2) {
    }

    public void updateRVCColor(int n, int n2) {
    }

    public void updateRVCContrast(int n, int n2) {
    }

    public void updateRVCDefaultParkingMode(int n, int n2) {
    }

    public void updateRVCFollowUpTime(int n, int n2) {
    }

    public void updateRVCInfo(RVCInfo rVCInfo, int n) {
    }

    public void updateRVCParkingMode(int n, int n2) {
    }

    public void updateTrailerHitched(boolean bl, int n) {
    }

    public void updateSvcRvcActivateSequence(int n, int n2) {
    }
}

