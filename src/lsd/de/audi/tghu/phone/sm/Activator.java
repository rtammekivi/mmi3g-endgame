/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.sm;

import de.audi.tghu.phone.sm.PhoneSMM;
import de.audi.tghu.statemachine.AbstractSMM;
import de.audi.tghu.statemachine.AbstractSMMActivator;

public class Activator
extends AbstractSMMActivator {
    public void init() {
        this.smmList = new AbstractSMM[1];
        this.smmList[0] = new PhoneSMM(0, "main");
        this.reqActionProxies = new int[]{3, 11, 14, 10, 20};
    }
}

