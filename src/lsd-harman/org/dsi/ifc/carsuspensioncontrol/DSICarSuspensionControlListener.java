/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carsuspensioncontrol;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.carsuspensioncontrol.AirSuspensionCapabilities;
import org.dsi.ifc.carsuspensioncontrol.CharismaCapabilities;

public interface DSICarSuspensionControlListener
extends DSIListener {
    public void updateCharismaCapabilities(CharismaCapabilities var1, int var2);

    public void updateCharismaDriveConcept(int var1, int var2);

    public void updateCharismaSteering(int var1, int var2);

    public void updateCharismaSuspensionControl(int var1, int var2);

    public void updateCharismaQuattroSport(int var1, int var2);

    public void updateCharismaActiveProfile(int var1, int var2);

    public void updateCharismaAmbienceLight(int var1, int var2);

    public void updateCharismaActiveSeat(int var1, int var2);

    public void updateCharismaSteeringLight(int var1, int var2);

    public void updateCharismaSound(int var1, int var2);

    public void updateCharismaBeltPretensioner(int var1, int var2);

    public void updateCharismaACC(int var1, int var2);

    public void updateAirSuspensionCapabilities(AirSuspensionCapabilities var1, int var2);

    public void updateAirSuspensionActiveProfile(int var1, int var2);

    public void updateAirSuspensionActualNiveau(int var1, int var2);

    public void updateAirSuspensionTargetNiveau(int var1, int var2);

    public void updateAirSuspensionLiftVehicle(boolean var1, int var2);

    public void updateAirSuspensionSinkVehicle(boolean var1, int var2);

    public void updateAirSuspensionLoadingMode(boolean var1, int var2);

    public void updateAirSuspensionTrailerMode(boolean var1, int var2);

    public void updateAirSuspensionCarJackMode(boolean var1, int var2);
}

