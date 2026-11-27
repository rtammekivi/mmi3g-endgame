/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.statemachine.ap;

import de.audi.atip.statemachine.ActionProxy;

public interface NavAsiaActionProxy
extends ActionProxy {
    public void hkNavPressed();

    public void navLeft();

    public void hkReturnPressed();

    public void hkSetupPressed();

    public void navEntered();

    public void wrongScreenIdSelected();

    public void infoLeft();

    public void infoEntered();

    public void hkInfoPressed();

    public void jpBrowserEntered();

    public void jpBrowserLeft();

    public void infoTIMenuEntered();
}

