/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.combi;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.combi.AbstractHMISMMActivator;
import de.audi.tghu.combi.hmi.CombiScreenFactory;
import de.audi.tghu.combi.sm.CombiSMM;
import de.audi.tghu.statemachine.AbstractSMM;

public class Activator
extends AbstractHMISMMActivator {
    public void init() {
        this.smmList = new AbstractSMM[1];
        this.smmList[0] = new CombiSMM(1, "combi");
        this.reqActionProxies = new int[]{1, 2, 19};
    }

    protected AbstractScreenFactory getScreenFactory() {
        return CombiScreenFactory.getInstance();
    }
}

