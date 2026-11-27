// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.atip.metrics;

public abstract class Metrics
{
    protected float value;
    protected final int unit;
    protected String lastFormat;
    protected boolean useInstanceUnit;
    
    public Metrics(final float value, final int unit) {
        this.value = value;
        this.unit = unit;
    }
    
    public abstract void setValue(final float p0);
    
    public abstract float getValue();
    
    public int getUnit() {
        return this.unit;
    }
    
    public abstract float getValue(final int p0);
    
    public abstract String format();
    
    public abstract String format(final int p0);
    
    protected static boolean contentEquals(final String s, final StringBuffer sb) {
        if (s == null || sb == null) {
            return false;
        }
        if (s.length() != sb.length()) {
            return false;
        }
        for (int length = s.length(), i = 0; i < length; ++i) {
            if (s.charAt(i) != sb.charAt(i)) {
                return false;
            }
        }
        return true;
    }
    
    public void setUseInstanceUnit(final boolean useInstanceUnit) {
        this.useInstanceUnit = useInstanceUnit;
    }
}
