/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.smi;

import de.audi.atip.statemachine.Popup;
import de.audi.tghu.smi.AbstractStateMachine;
import de.audi.tghu.smi.Logger;
import de.audi.tghu.smi.SMI;
import de.audi.tghu.smi.StateMachineData;

public class PopupStateMachine
extends AbstractStateMachine {
    private final Popup popup;
    private int lastScrID = -1;

    public PopupStateMachine(Popup popup, StateMachineData stateMachineData, SMI sMI, Logger logger) {
        super(sMI, logger, "p" + popup.getPopupID(), stateMachineData);
        this.popup = popup;
    }

    public int getID() {
        return this.popup.getPopupID();
    }

    public int getPriority() {
        return this.popup.getPriority();
    }

    public int getLastScreen() {
        return this.lastScrID;
    }

    protected int getTopLevelStateID() {
        return this.popup.getTopLevelState();
    }

    protected void showScreen(int n, int[] nArray, boolean bl, boolean bl2, boolean bl3) {
        this.errLog.startActivatingScreen(this.getActiveScreenState(), n);
        this.smi.showPopupScreen(this.data.terminalID, this.popup, this.lastScrID, n, nArray, bl, bl2, bl3);
        this.lastScrID = n;
        this.errLog.finishedActivatingScreen();
    }
}

