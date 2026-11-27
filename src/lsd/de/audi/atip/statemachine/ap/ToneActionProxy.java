/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.statemachine.ap;

import de.audi.atip.statemachine.ActionProxy;

public interface ToneActionProxy
extends ActionProxy {
    public void enteredVolumeSetup();

    public void storeValues();

    public void enteredLocalSetup();

    public void enteredLocalSetup(int var1);

    public void exitedLocalSetup();

    public void hmiActivated();

    public void volumeNavEntered();

    public void volumeNavExited();

    public void volumeSDSEntered();

    public void volumeSDSExited();

    public void volumeTPEntered();

    public void volumeTPExited();

    public void volumeTelEntered();

    public void volumeTelExited();

    public void volumeLoweredEntertainmentEntered();

    public void volumeLoweredEntertainmentExited();

    public void applicationEntered(int var1);

    public void applicationLeft();

    public void phoneVolumeEntered();

    public void phoneVolumeLeft();

    public void phoneCallVolumeEntered();

    public void phoneCallVolumeLeft();

    public void tunerVolumeEntered();

    public void tunerVolumeLeft();

    public void infoLoweredEntertainmentVolumeEntered();

    public void infoLoweredEntertainmentVolumeLeft();

    public void infoNaviAnnVolumeEntered();

    public void infoNaviAnnVolumeLeft();

    public void infoTrafficAnnVolumeEntered();

    public void infoTrafficAnnVolumeLeft();

    public void carLoweredEntertainmentEntered();

    public void carLoweredEntertainmentLeft();

    public void naviLoweredEntertainmentEntered();

    public void naviLoweredEntertainmentLeft();

    public void naviAnnVolumeEntered();

    public void naviAnnVolumeLeft();

    public void mediaLoweredEntertainmentEntered();

    public void mediaLoweredEntertainmentLeft();

    public void mediaAuxLevelEntered();

    public void mediaAuxLevelLeft();
}

