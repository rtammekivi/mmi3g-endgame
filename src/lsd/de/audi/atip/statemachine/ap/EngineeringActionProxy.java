/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.statemachine.ap;

import de.audi.atip.statemachine.ActionProxy;

public interface EngineeringActionProxy
extends ActionProxy {
    public void hmiActivated();

    public void hmiDeactivated();

    public void updateDetectedBundles();

    public void swDlEnter();

    public void swDlExit();
}

