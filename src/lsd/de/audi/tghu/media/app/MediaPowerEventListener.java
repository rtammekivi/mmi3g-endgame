/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

import de.audi.atip.power.PowerEventListener;
import java.util.ArrayList;
import java.util.List;

public class MediaPowerEventListener
implements PowerEventListener {
    private final List listeners = new ArrayList();

    public void registerListener(PowerEventListener powerEventListener) {
        this.listeners.add(powerEventListener);
    }

    public void processPowerEvent(int n) {
        for (int i = 0, n2 = this.listeners.size(); i < n2; ++i) {
            ((PowerEventListener)this.listeners.get(i)).processPowerEvent(n);
        }
    }
}

