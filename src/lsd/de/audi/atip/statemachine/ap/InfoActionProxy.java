/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.statemachine.ap;

import de.audi.atip.statemachine.ActionProxy;

public interface InfoActionProxy
extends ActionProxy {
    public void tpMemoAppEntered();

    public void tpMemoAppLeft();

    public void tpMemoListEntered();

    public void tpMemoListLeft();

    public void tpMemoListReset();

    public void hmiActivated();

    public void hmiDeactivated();

    public void tpMemoTimerLeft();

    public void tmcOverviewListEntered();

    public void tmcOverviewListLeft();

    public void tmcDetailViewEntered();

    public void tmcDetailViewLeft();

    public void tmcMapEntered();

    public void tmcMapLeft();

    public void tmcReadoutOverviewListEntered();

    public void tmcReadoutOverviewListLeft();

    public void tmcReadoutDetailViewEntered();

    public void tmcReadoutDetailViewLeft();

    public void tmcReadoutMapEntered();

    public void tmcReadoutMapLeft();

    public void tmcBreakfastMapEntered();

    public void tmcBreakfastMapLeft();
}

