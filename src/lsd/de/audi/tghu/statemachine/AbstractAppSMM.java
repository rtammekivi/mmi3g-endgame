/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.statemachine;

import de.audi.atip.statemachine.ApplicationSMM;
import de.audi.tghu.statemachine.AbstractSMM;

public abstract class AbstractAppSMM
extends AbstractSMM
implements ApplicationSMM {
    public AbstractAppSMM(int n, String string, int n2, String string2) {
        super(n, string, n2, string2);
    }

    protected abstract void init();

    public void setTopLevelSuperstate(int n) {
        int n2 = this.id2ArrayIdx(this.topLevelStateID);
        this.stateSuperstateList[n2] = n;
        this.logChannel.log(1000000, 2032895, (long)n);
    }
}

