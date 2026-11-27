/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.development.sm;

import de.audi.tghu.development.sm.DevelopmentSMM;
import de.audi.tghu.statemachine.AbstractSMM;
import de.audi.tghu.statemachine.AbstractSMMActivator;

public class SMActivator
extends AbstractSMMActivator {
    public void init() {
        this.smmList = new AbstractSMM[1];
        this.smmList[0] = new DevelopmentSMM(0, "main");
        this.reqActionProxies = new int[]{16};
    }
}

