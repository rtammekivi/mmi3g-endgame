/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.system.sm;

import de.audi.atip.statemachine.EventMediator;
import de.audi.tghu.statemachine.AbstractSysSMM;
import java.util.NoSuchElementException;

public class SystemCombiSMM
extends AbstractSysSMM {
    public static final int MODULE_ID = 0;
    public static final String SMM_NAME = "Sys_SMM";

    public SystemCombiSMM(int n, String string) {
        super(n, string, 0, SMM_NAME);
    }

    protected void init() {
        this.topLevelStateID = 1;
        this.stateSuperstateList = new int[]{-1, -1, 1, 1};
        this.stateDHSList = new int[]{-1, -1, 5001, 5002};
        this.stateFlagList = new int[]{0, 1, 0, 0};
        this.stateTriggerEventList = new int[4][];
        this.stateOutTransList = new int[4][];
        this.stateTriggerEventList[1] = new int[]{1};
        this.stateOutTransList[1] = new int[]{1};
        this.stateTriggerEventList[2] = new int[]{102};
        this.stateOutTransList[2] = new int[]{2};
        this.stateTriggerEventList[3] = new int[]{101};
        this.stateOutTransList[3] = new int[]{3};
        this.stateMediatorList = new int[4][];
        this.mediatorList = new EventMediator[1];
        this.transFlagList = new int[]{0, 0, 0, 0};
        this.transTrgtStateList = new int[4][];
        this.transTrgtStateList[1] = new int[]{2};
        this.transTrgtStateList[2] = new int[]{3};
        this.transTrgtStateList[3] = new int[]{2};
        this.transTrgtFlagList = new int[4][];
        this.transTrgtFlagList[1] = new int[]{0};
        this.transTrgtFlagList[2] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[3] = this.transTrgtFlagList[1];
    }

    public void execEnterAction(int n) {
        switch (n) {
            default: 
        }
    }

    public void execExitAction(int n) {
        switch (n) {
            default: 
        }
    }

    public void execTransitionAction(int n, int n2) {
        switch (n) {
            default: 
        }
    }

    public boolean checkGuard(int n, int n2) {
        try {
            switch (n) {
                default: 
            }
            return false;
        }
        catch (NullPointerException nullPointerException) {
            if (this.hmiService == null) {
                this.logChannel.log(10000, "Model Broker not registered");
                return false;
            }
            throw nullPointerException;
        }
        catch (NoSuchElementException noSuchElementException) {
            this.logChannel.log(10000, "unable to retrieve all required models to check guard of transition %1.%2", (long)n, (long)n2, (Throwable)noSuchElementException);
            return false;
        }
    }
}

