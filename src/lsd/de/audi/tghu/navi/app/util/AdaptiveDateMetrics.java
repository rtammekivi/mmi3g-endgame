/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.util;

import de.audi.atip.metrics.DateMetric;
import de.audi.atip.sysapp.SysApp;
import java.util.Date;

public class AdaptiveDateMetrics
extends DateMetric {
    public static final double TRAILOR_MODE_MULTIPLIER = 1.2;

    public AdaptiveDateMetrics(Date date, int n) throws NullPointerException, IllegalArgumentException {
        super(date, n);
    }

    public void setDate(long l) {
        if (this.isTrailorModeActive()) {
            this.value = (long)((double)this.value * 1.2);
        }
        super.setDate(l);
    }

    private boolean isTrailorModeActive() {
        return SysApp.getInstance().getModelBank().carSetupMenuTrailerChoice.getValue() == 1;
    }
}

