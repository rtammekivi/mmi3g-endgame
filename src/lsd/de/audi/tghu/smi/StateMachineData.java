/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.smi;

import de.audi.atip.statemachine.ApplicationSMM;
import de.audi.atip.statemachine.EventMediator;
import de.audi.atip.statemachine.Popup;
import de.audi.atip.statemachine.SMModule;
import de.audi.atip.statemachine.State;
import de.audi.atip.statemachine.SystemSMM;
import de.audi.atip.statemachine.Transition;
import de.audi.tghu.smi.AbstractStateMachine;
import de.audi.tghu.smi.Logger;

class StateMachineData {
    static final int MAX_SMMS = 24;
    private Logger logger;
    final int terminalID;
    final String terminalName;
    private SMModule[] smmList = new SMModule[24];
    private boolean initialised = false;

    public StateMachineData(int n, String string, Logger logger) {
        this.terminalID = n;
        this.terminalName = string;
        this.logger = logger;
    }

    public boolean addSysSMM(SystemSMM systemSMM) {
        if (systemSMM == null) {
            return false;
        }
        int n = systemSMM.getModuleID();
        if (n != 0) {
            this.logger.sm[this.terminalID].log(1000, 2032777, (long)n);
            AbstractStateMachine.criticalError("invalid SysSMM");
            return false;
        }
        try {
            if (systemSMM == this.smmList[0]) {
                return true;
            }
            if (this.smmList[0] != null) {
                this.logger.sm[this.terminalID].log(10000, 2032778);
                this.logger.sm[this.terminalID].log(1000000, 2032779);
                return false;
            }
            ApplicationSMM applicationSMM;
            int n4;
            String string;
            int n2;
            for (int i = 1; i < this.smmList.length; ++i) {
                applicationSMM = (ApplicationSMM)this.smmList[i];
                if (applicationSMM != null) {
                    this.logger.sm[this.terminalID].log(100000000, 2032780, (Object)applicationSMM.getSMMName(), (long)applicationSMM.getModuleID());
                    systemSMM.registerSMM(applicationSMM);
                    n4 = applicationSMM.externalStates();
                    int n3;
                    for (n3 = 0; n3 < n4; ++n3) {
                        string = applicationSMM.getExternalStateLabel(n3);
                        n2 = applicationSMM.getExternalStateID(n3);
                        this.logger.sm[this.terminalID].log(100000000, 2032781, (Object)string, (Object)applicationSMM.getSMMName(), (long)applicationSMM.getModuleID());
                        systemSMM.registerExternalState(string, n2);
                    }
                    n4 = systemSMM.externalStates();
                    for (n3 = 0; n3 < n4; ++n3) {
                        string = systemSMM.getExternalStateLabel(n3);
                        n2 = systemSMM.getExternalStateID(n3);
                        this.logger.sm[this.terminalID].log(100000000, 2032782, (Object)string, (Object)applicationSMM.getSMMName(), (long)applicationSMM.getModuleID());
                        applicationSMM.registerExternalState(string, n2);
                    }
                }
            }
            this.smmList[0] = systemSMM;
            this.logger.sm[this.terminalID].log(1000000, 2032783);
            this.initialised = true;
        }
        catch (ArrayIndexOutOfBoundsException arrayIndexOutOfBoundsException) {
            this.logger.smi.log(1000, 2032784, (Throwable)arrayIndexOutOfBoundsException);
            AbstractStateMachine.criticalError("critical error during SMI init", arrayIndexOutOfBoundsException);
            return false;
        }
        return true;
    }

    public boolean removeSysSMM(final SystemSMM systemSMM) {
        if (systemSMM == null) {
            return true;
        }
        try {
            if (systemSMM == this.smmList[0]) {
                this.initialised = false;
                this.smmList[0] = null;
                ApplicationSMM applicationSMM;
                int externalStates;
                String externalStateLabel;
                for (int i = 1; i < this.smmList.length; ++i) {
                    int j;
                    applicationSMM = (ApplicationSMM)this.smmList[i];
                    if (applicationSMM != null) {
                        this.logger.sm[this.terminalID].log(100000000, 2032785, applicationSMM.getSMMName(), applicationSMM.getModuleID());
                        systemSMM.deregisterSMM(applicationSMM);
                        externalStates = applicationSMM.externalStates();
                        for (j = 0; j < externalStates; ++j) {
                            externalStateLabel = applicationSMM.getExternalStateLabel(j);
                            this.logger.sm[this.terminalID].log(100000000, 2032786, externalStateLabel, applicationSMM.getSMMName(), applicationSMM.getModuleID());
                            systemSMM.deregisterExternalState(externalStateLabel);
                        }
                        externalStates = systemSMM.externalStates();
                        for (j = 0; j < externalStates; ++j) {
                            externalStateLabel = systemSMM.getExternalStateLabel(j);
                            this.logger.sm[this.terminalID].log(100000000, 2032787, externalStateLabel, applicationSMM.getSMMName(), applicationSMM.getModuleID());
                            applicationSMM.deregisterExternalState(externalStateLabel);
                        }
                    }
                }
            }
            else {
                if (this.smmList[0] == null) {
                    return true;
                }
                this.logger.sm[this.terminalID].log(10000, 2032778);
                this.logger.sm[this.terminalID].log(1000000, 2032788);
                return false;
            }
        }
        catch (final ArrayIndexOutOfBoundsException ex) {
            this.logger.smi.log(1000, 2032789, ex);
            AbstractStateMachine.criticalError("critical error during SMI deinit", ex);
            return false;
        }
        return true;
    }

    public boolean addAppSMM(ApplicationSMM applicationSMM) {
        if (applicationSMM == null) {
            return false;
        }
        int n = applicationSMM.getModuleID();
        if (n == 0) {
            this.logger.sm[this.terminalID].log(10000, 2032790, (Object)applicationSMM.getSMMName());
            this.logger.sm[this.terminalID].log(1000000, 2032791, (Object)applicationSMM.getSMMName());
            return false;
        }
        try {
            if (applicationSMM == this.smmList[n]) {
                return true;
            }
            if (this.smmList[n] != null) {
                this.logger.sm[this.terminalID].log(10000, 2032792, (long)n);
                this.logger.sm[this.terminalID].log(1000000, 2032793, (long)n);
                return false;
            }
            SystemSMM systemSMM = (SystemSMM)this.smmList[0];
            if (systemSMM != null) {
                this.logger.sm[this.terminalID].log(100000000, 2032780, (Object)applicationSMM.getSMMName(), (long)applicationSMM.getModuleID());
                systemSMM.registerSMM(applicationSMM);
            }
            SMModule sMModule;
            int n4;
            String string;
            int n2;
            for (int i = 0; i < this.smmList.length; ++i) {
                int n3;
                sMModule = this.smmList[i];
                if (sMModule != null) {
                    n4 = sMModule.externalStates();
                    for (n3 = 0; n3 < n4; ++n3) {
                        string = sMModule.getExternalStateLabel(n3);
                        n2 = sMModule.getExternalStateID(n3);
                        this.logger.sm[this.terminalID].log(100000000, 2032794, (Object)string, (long)sMModule.getModuleID(), (long)applicationSMM.getModuleID());
                        applicationSMM.registerExternalState(string, n2);
                    }
                    n4 = applicationSMM.externalStates();
                    for (n3 = 0; n3 < n4; ++n3) {
                        string = applicationSMM.getExternalStateLabel(n3);
                        n2 = applicationSMM.getExternalStateID(n3);
                        this.logger.sm[this.terminalID].log(100000000, 2032795, (Object)string, (long)applicationSMM.getModuleID(), (long)sMModule.getModuleID());
                        sMModule.registerExternalState(string, n2);
                    }
                }
            }
            this.smmList[n] = applicationSMM;
            this.logger.sm[this.terminalID].log(1000000, 2032796, (Object)applicationSMM.getSMMName(), (long)n);
        }
        catch (ArrayIndexOutOfBoundsException arrayIndexOutOfBoundsException) {
            if (n >= this.smmList.length) {
                this.logger.smi.log(1000, 2032797, (long)n, (Throwable)arrayIndexOutOfBoundsException);
                AbstractStateMachine.criticalError("critical error during SMI init", arrayIndexOutOfBoundsException);
                return false;
            }
            this.logger.smi.log(1000, 2032798, (Throwable)arrayIndexOutOfBoundsException);
            AbstractStateMachine.criticalError("critical error during SMI init", arrayIndexOutOfBoundsException);
            return false;
        }
        return true;
    }

    public boolean removeAppSMM(final ApplicationSMM applicationSMM) {
        if (applicationSMM == null) {
            return true;
        }
        final int moduleID = applicationSMM.getModuleID();
        if (moduleID == 0) {
            this.logger.sm[this.terminalID].log(10000, 2032790, applicationSMM.getSMMName());
            this.logger.sm[this.terminalID].log(1000000, 2032791, applicationSMM.getSMMName());
            return true;
        }
        try {
            if (applicationSMM == this.smmList[moduleID]) {
                final SystemSMM systemSMM = (SystemSMM)this.smmList[0];
                this.smmList[moduleID] = null;
                if (systemSMM != null) {
                    this.logger.sm[this.terminalID].log(100000000, 2032785, applicationSMM.getSMMName(), applicationSMM.getModuleID());
                    systemSMM.deregisterSMM(applicationSMM);
                }
                SMModule smModule;
                int externalStates;
                String externalStateLabel;
                for (int i = 0; i < this.smmList.length; ++i) {
                    int j;
                    smModule = this.smmList[i];
                    if (smModule != null) {
                        externalStates = smModule.externalStates();
                        for (j = 0; j < externalStates; ++j) {
                            externalStateLabel = smModule.getExternalStateLabel(j);
                            this.logger.sm[this.terminalID].log(100000000, 2032799, externalStateLabel, smModule.getModuleID(), applicationSMM.getModuleID());
                            applicationSMM.deregisterExternalState(externalStateLabel);
                        }
                        externalStates = applicationSMM.externalStates();
                        for (j = 0; j < externalStates; ++j) {
                            externalStateLabel = applicationSMM.getExternalStateLabel(j);
                            this.logger.sm[this.terminalID].log(100000000, 2032799, externalStateLabel, applicationSMM.getModuleID(), smModule.getModuleID());
                            smModule.deregisterExternalState(externalStateLabel);
                        }
                    }
                }
            }
            else {
                if (this.smmList[moduleID] == null) {
                    return true;
                }
                this.logger.sm[this.terminalID].log(10000, 2032792, moduleID);
                this.logger.sm[this.terminalID].log(1000000, 2032800, moduleID);
                return false;
            }
        }
        catch (final ArrayIndexOutOfBoundsException ex) {
            if (moduleID >= this.smmList.length) {
                this.logger.smi.log(1000, 2032797, moduleID, ex);
                AbstractStateMachine.criticalError("critical error during SMI deinit", ex);
                return false;
            }
            this.logger.smi.log(1000, 2032801, ex);
            AbstractStateMachine.criticalError("critical error during SMI deinit", ex);
            return false;
        }
        return true;
    }

    public void removeAllSMMs() {
        this.initialised = false;
        try {
            for (int i = this.smmList.length - 1; i > 0; --i) {
                this.removeAppSMM((ApplicationSMM)this.smmList[i]);
            }
            this.removeSysSMM((SystemSMM)this.smmList[0]);
        }
        catch (ArrayIndexOutOfBoundsException arrayIndexOutOfBoundsException) {
            this.logger.smi.log(1000, 2032802, (Throwable)arrayIndexOutOfBoundsException);
            AbstractStateMachine.criticalError("critical error during SMI deinit", arrayIndexOutOfBoundsException);
        }
    }

    public boolean isInitialised() {
        return this.initialised;
    }

    public boolean isSMMregistered(int n) {
        if (n >= this.smmList.length) {
            return false;
        }
        return this.smmList[n] != null;
    }

    public boolean isSMM4IDregistered(int n) {
        int n2 = n / 10000;
        return this.isSMMregistered(n2);
    }

    public boolean isSysSMM(SMModule sMModule) {
        return sMModule != null && sMModule == this.smmList[0];
    }

    public SMModule getSMM4ID(int n) {
        SMModule sMModule = null;
        int n2 = n / 10000;
        if (n2 < this.smmList.length) {
            sMModule = this.smmList[n2];
        }
        if (sMModule == null) {
            this.logger.sm[this.terminalID].log(100000, 2032803, (long)n);
            this.logger.smi.log(1000, 2032804, (long)n2);
            AbstractStateMachine.criticalError("critical error during SMI processing");
        }
        return sMModule;
    }

    public int getTopLevelState() {
        return this.smmList[0].getTopLevelState();
    }

    public State getState(int n) {
        SMModule sMModule = this.getSMM4ID(n);
        State state = sMModule.getState(n);
        if (state == null) {
            this.logger.sm[this.terminalID].log(1000, 2032805, (long)n);
            AbstractStateMachine.criticalError("critical model error during SMI processing");
        }
        return state;
    }

    public Transition getTransition(int n) {
        SMModule sMModule = this.getSMM4ID(n);
        Transition transition = sMModule.getTransition(n);
        if (transition == null) {
            this.logger.sm[this.terminalID].log(1000, 2032806, (long)n);
            AbstractStateMachine.criticalError("critical model error during SMI processing");
        }
        return transition;
    }

    public EventMediator getMediator(int n) {
        SMModule sMModule = this.getSMM4ID(n);
        EventMediator eventMediator = sMModule.getEventMediator(n);
        if (eventMediator == null) {
            this.logger.sm[this.terminalID].log(1000, 2032807, (long)n);
            AbstractStateMachine.criticalError("critical model error during SMI processing");
        }
        return eventMediator;
    }

    public Popup getPopup(int n) {
        SMModule sMModule = this.getSMM4ID(n);
        Popup popup = null;
        if (sMModule != null) {
            popup = sMModule.getPopup(n);
        }
        return popup;
    }
}

