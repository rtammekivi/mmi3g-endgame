/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carparkingsystem;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.carparkingsystem.DistanceValuesFront;
import org.dsi.ifc.carparkingsystem.DistanceValuesRear;
import org.dsi.ifc.carparkingsystem.ParkingSystemCapabilities;
import org.dsi.ifc.carparkingsystem.RVCInfo;

public interface DSICarParkingSystemListener
extends DSIListener {
    public void updateParkingSystemCapabilities(ParkingSystemCapabilities var1, int var2);

    public void updateAPSDefaultParkingMode(int var1, int var2);

    public void updateAPSFrequenceFront(int var1, int var2);

    public void updateAPSFrequenceRear(int var1, int var2);

    public void updateAPSVolumeFront(int var1, int var2);

    public void updateAPSVolumeRear(int var1, int var2);

    public void updateTrailerHitched(boolean var1, int var2);

    public void updateDistanceValuesFront(DistanceValuesFront var1, int var2);

    public void updateDistanceValuesRear(DistanceValuesRear var1, int var2);

    public void updateAPSMute(boolean var1, int var2);

    public void updateRVCDefaultParkingMode(int var1, int var2);

    public void updateRVCParkingMode(int var1, int var2);

    public void updateRVCInfo(RVCInfo var1, int var2);

    public void updateActiveOpsRvcMode(int var1, int var2);

    public void updateActiveSvcMode(int var1, int var2);

    public void updateSvcRvcActivateSequence(int var1, int var2);

    public void cancelPopup(int var1);

    public void acknowledgePopup(int var1);

    public void cancelPopupSvc(int var1);

    public void acknowledgePopupSvc(int var1);
}

