/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.statemachine.ap;

import de.audi.atip.statemachine.ActionProxy;

public interface FrameworkActionProxy
extends ActionProxy {
    public void hkSetupDuringPowerPopup();

    public void activeApplication(int var1);

    public void activeAudio(int var1);
}

