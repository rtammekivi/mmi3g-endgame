/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.hmi.evolution;

import de.audi.atip.base.AbstractHMIActivator;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.info.hmi.evolution.InfoScreenFactory;

public class Activator
extends AbstractHMIActivator {
    public Activator() {
        super(5, "Info", "Evolution");
    }

    protected AbstractScreenFactory getScreenFactory() {
        return InfoScreenFactory.getInstance();
    }
}

