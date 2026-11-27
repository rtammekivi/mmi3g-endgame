/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.sm;

import de.audi.tghu.navi.sm.NaviSMM;
import de.audi.tghu.statemachine.AbstractSMM;
import de.audi.tghu.statemachine.AbstractSMMActivator;

public class Activator
extends AbstractSMMActivator {
    public void init() {
        this.smmList = new AbstractSMM[1];
        this.smmList[0] = new NaviSMM(0, "main");
        this.reqActionProxies = new int[]{4, 14, 10, 20};
    }
}

