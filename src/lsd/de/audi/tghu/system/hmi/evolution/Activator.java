/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.system.hmi.evolution;

import de.audi.atip.base.AbstractHMIActivator;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.system.hmi.evolution.SystemScreenFactory;

public class Activator
extends AbstractHMIActivator {
    public Activator() {
        super(0, "System", "Evolution");
    }

    protected AbstractScreenFactory getScreenFactory() {
        return SystemScreenFactory.getInstance();
    }
}

