/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.hmi.evolution;

import de.audi.atip.base.AbstractHMIActivator;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.phone.hmi.evolution.PhoneScreenFactory;

public class Activator
extends AbstractHMIActivator {
    public Activator() {
        super(3, "Phone", "Evolution");
    }

    protected AbstractScreenFactory getScreenFactory() {
        return PhoneScreenFactory.getInstance();
    }
}

