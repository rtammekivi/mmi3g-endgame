// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.tuner.app.amfm;

import de.audi.tghu.tuner.app.AbstractTuner;
import org.dsi.ifc.amfmtuner.Station;
import de.audi.atip.util.SimpleIntObjectMap;

public class HDStationNameHandler
{
    private SimpleIntObjectMap hdStationNames;
    
    public HDStationNameHandler() {
        this.hdStationNames = new SimpleIntObjectMap();
    }
    
    public void setStationName(final Station station) {
        if (station.name == null) {
            return;
        }
        if (station.name.length() != 0 && !station.name.equals(Integer.toString((int)station.frequency))) {
            this.hdStationNames.add((int)station.frequency, station.name);
        }
    }
    
    public String getStationName(final long n) {
        final Object value = this.hdStationNames.get((int)n);
        if (value != null) {
            return (String)value;
        }
        return null;
    }
    
    public void resetAM() {
        final int[] keys = this.hdStationNames.getKeys();
        for (int i = 0; i < keys.length; ++i) {
            if (AbstractTuner.getBandState().getComponentByFrequency(keys[i]) == 2) {
                this.hdStationNames.remove(keys[i]);
            }
        }
    }
    
    public boolean removeStationName(final long n) {
        if (this.hdStationNames.get((int)n) != null) {
            AbstractTuner.logTunerAmFmHD.log(10000000, "HDStationNameHandler: remove StationName of %1", n);
            this.hdStationNames.remove((int)n);
            return true;
        }
        return false;
    }
}
