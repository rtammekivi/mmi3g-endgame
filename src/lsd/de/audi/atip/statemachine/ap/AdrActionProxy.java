/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.statemachine.ap;

import de.audi.atip.statemachine.ActionProxy;

public interface AdrActionProxy
extends ActionProxy {
    public static final int ADR_LEFT = 0;
    public static final int ADR_ENTERED = 1;

    public void adrNavStartGuidance();

    public void adrEditNavEntered();

    public void adrEditNavMainLeft();

    public void adrEditTelDetailLeft();

    public void adrEditTelDetailLeftWithHKReturn();

    public void adrSetupMainEntered();

    public void adrState(int var1);

    public void hkNamePressedInAdrMainScreen();

    public void adrEditFormScreenLeft();

    public void adrDetailMainScreenLeft();
}

