// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.atip.hmi.model;

import de.audi.atip.metrics.Metrics;
import de.audi.atip.hmi.modelaccess.MetricsModelApp;
import de.audi.atip.hmi.modelaccess.MetricsModelGUI;

public class MetricsModel extends AbstractModel implements MetricsModelGUI, MetricsModelApp
{
    private MetricsListener metricsListener;
    private Metrics metric;
    
    public MetricsModel(final int n) {
        super(n, 0);
        this.metricsListener = AbstractModel.DUMMY_LISTENER;
    }
    
    public MetricsModel(final int n, final Metrics metric) {
        super(n, 0);
        this.metricsListener = AbstractModel.DUMMY_LISTENER;
        this.metric = metric;
    }
    
    public MetricsModel(final int n, final int n2, final Metrics metric) {
        super(n, n2);
        this.metricsListener = AbstractModel.DUMMY_LISTENER;
        this.metric = metric;
    }
    
    public String dumpContent() {
        final StringBuffer sb = new StringBuffer(100);
        sb.append(super.dumpContent());
        try {
            sb.append("\nMetrics - Unit: ");
            sb.append(this.metric.getUnit());
            sb.append("\nMetrics - Value: ");
            sb.append(this.metric.getValue());
        }
        catch (final NullPointerException ex) {
            sb.append("\nMetrics: null");
        }
        sb.append("\nMetricsListener: ");
        sb.append(this.metricsListener);
        return sb.toString();
    }
    
    public int getModelType() {
        return 9;
    }
    
    protected void copy(final AbstractModel abstractModel) {
        try {
            synchronized (super.mutex) {
                final MetricsModel metricsModel = (MetricsModel)abstractModel;
                this.metric = metricsModel.metric;
                this.setChangeState(metricsModel.getChangeState());
            }
        }
        catch (final Exception ex) {
            AbstractModel.LC.log(10000, 1966145, abstractModel, super.id, ex);
        }
    }
    
    public boolean isEmpty() {
        return this.metric == null;
    }
    
    public Metrics getMetric() {
        return this.metric;
    }
    
    public void setMetricsListener(final MetricsListener metricsListener) {
        if (metricsListener != null) {
            this.metricsListener = metricsListener;
        }
    }
    
    public void setMetric(final Metrics metric) {
        synchronized (super.mutex) {
            this.metric = metric;
            this.stateChanged();
        }
        this.fireModelUpdateEvent(1);
    }
    
    public void formatChanged() {
        this.fireModelUpdateEvent(13);
    }
    
    public void metricsUpdated() {
        try {
            this.metricsListener.metricsUpdated(super.id);
        }
        catch (final Exception ex) {
            this.handleListenerException(ex);
        }
    }
}
