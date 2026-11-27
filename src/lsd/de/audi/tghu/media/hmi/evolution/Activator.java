/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.hmi.evolution;

import de.audi.atip.base.AbstractHMIActivator;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.media.hmi.evolution.MediaScreenFactory;

public class Activator
extends AbstractHMIActivator {
    public Activator() {
        super(2, "Media", "Evolution");
    }

    protected AbstractScreenFactory getScreenFactory() {
        return MediaScreenFactory.getInstance();
    }
}

