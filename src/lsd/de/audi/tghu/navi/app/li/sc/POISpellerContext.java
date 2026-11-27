// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.li.sc;

import de.audi.tghu.navi.app.util.LocationFormatter;
import org.dsi.ifc.navigation.Location;

public class POISpellerContext extends SpellerContext
{
    private Location poiContext;
    private Location selectedPOILocation;
    private boolean childrenAvailable;
    
    public POISpellerContext(final int n) {
        super(n);
    }
    
    public Location getPOIContext() {
        return this.poiContext;
    }
    
    public void setPOIContext(final Location location) {
        if (location != null) {
            this.poiContext = (Location)location.clone();
        }
        else {
            this.poiContext = null;
        }
    }
    
    public Location getSelectedPOILocation() {
        return this.selectedPOILocation;
    }
    
    public void setSelectedPOILocation(final Location location) {
        this.selectedPOILocation = (Location)location.clone();
    }
    
    public boolean hasChildren() {
        return this.childrenAvailable;
    }
    
    public void setChildrenAvailable(final boolean childrenAvailable) {
        this.childrenAvailable = childrenAvailable;
    }
    
    public void reset() {
        super.reset();
        this.poiContext = null;
        this.selectedPOILocation = null;
        this.childrenAvailable = false;
    }
    
    public String printStatus() {
        final StringBuffer sb = new StringBuffer();
        sb.append(this).append('\n');
        sb.append("poiContext: ").append(LocationFormatter.formatLocationShort(this.poiContext)).append('\n');
        sb.append("selectedPOILocation: ").append(LocationFormatter.formatLocationShort(this.selectedPOILocation)).append('\n');
        sb.append("childrenAvailable: ").append(this.childrenAvailable).append('\n');
        return sb.toString();
    }
}
