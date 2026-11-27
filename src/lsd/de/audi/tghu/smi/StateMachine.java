/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.smi;

import de.audi.atip.statemachine.ApplicationSMM;
import de.audi.atip.statemachine.Popup;
import de.audi.atip.statemachine.SystemSMM;
import de.audi.tghu.smi.AbstractStateMachine;
import de.audi.tghu.smi.Logger;
import de.audi.tghu.smi.PopupStateMachine;
import de.audi.tghu.smi.SMI;
import de.audi.tghu.smi.StateMachineData;
import de.audi.tghu.statemachine.ATIPServices;

class StateMachine
extends AbstractStateMachine {
    public StateMachine(int n, String string, SMI sMI, Logger logger) {
        super(sMI, logger, "main", new StateMachineData(n, string, logger));
    }

    public boolean addSysSMM(SystemSMM systemSMM) {
        boolean bl = this.data.addSysSMM(systemSMM);
        return bl;
    }

    public boolean removeSysSMM(SystemSMM systemSMM) {
        boolean bl = false;
        if (this.data.isSysSMM(systemSMM)) {
            this.stop();
            bl = this.data.removeSysSMM(systemSMM);
        }
        return bl;
    }

    public boolean addAppSMM(ApplicationSMM applicationSMM) {
        return this.data.addAppSMM(applicationSMM);
    }

    public boolean removeAppSMM(ApplicationSMM applicationSMM) {
        boolean bl = this.data.removeAppSMM(applicationSMM);
        if (bl) {
            this.reinitActiveStateStack();
        }
        return bl;
    }

    public void removeAllSMMs() {
        this.stop();
        this.data.removeAllSMMs();
    }

    protected int getTopLevelStateID() {
        return this.data.getTopLevelState();
    }

    protected void showScreen(int n, int[] nArray, boolean bl, boolean bl2, boolean bl3) {
        this.errLog.startActivatingScreen(this.getActiveScreenState(), n);
        this.smi.showScreen(this.data.terminalID, n, nArray, bl, bl2, bl3);
        this.errLog.finishedActivatingScreen();
    }

    public PopupStateMachine createPopup(int n) {
        Popup popup = this.data.getPopup(n);
        if (popup != null) {
            PopupStateMachine popupStateMachine = new PopupStateMachine(popup, this.data, this.smi, this.logger);
            popupStateMachine.setKeyboardService(this.getKeyboardService().getKbdServiceHandler());
            ATIPServices.registerDumpInfoProvider(popupStateMachine.getErrorLog());
            return popupStateMachine;
        }
        return null;
    }
}

