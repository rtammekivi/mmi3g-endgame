/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.modelaccess;

import de.audi.atip.metrics.Metrics;

public interface MetricsModelGUI {
    public Metrics getMetric();

    public void metricsUpdated();
}

