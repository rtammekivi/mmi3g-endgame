/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.system.sm;

import de.audi.tghu.statemachine.AbstractSMM;
import de.audi.tghu.statemachine.AbstractSMMActivator;
import de.audi.tghu.system.sm.SystemSMM;

public class Activator
extends AbstractSMMActivator {
    public void init() {
        this.smmList = new AbstractSMM[1];
        this.smmList[0] = new SystemSMM(0, "main");
        this.reqActionProxies = new int[]{1, 2, 8, 20, 11};
    }
}

