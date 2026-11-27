/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.sm;

import de.audi.tghu.statemachine.AbstractSMM;
import de.audi.tghu.statemachine.AbstractSMMActivator;
import de.audi.tghu.tone.sm.ToneSMM;

public class Activator
extends AbstractSMMActivator {
    public void init() {
        this.smmList = new AbstractSMM[1];
        this.smmList[0] = new ToneSMM(0, "main");
        this.reqActionProxies = new int[]{1, 10};
    }
}

