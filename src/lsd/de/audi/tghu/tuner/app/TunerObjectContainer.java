/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app;

import de.audi.tghu.tuner.app.AbstractListHandler;
import org.dsi.ifc.amfmtuner.Station;
import org.dsi.ifc.dabtuner.ComponentInfo;
import org.dsi.ifc.dabtuner.EnsembleInfo;
import org.dsi.ifc.dabtuner.ServiceInfo;
import org.dsi.ifc.sdarstuner.CategoryInfo;
import org.dsi.ifc.sdarstuner.StationInfo;

public class TunerObjectContainer {
    public static final int TYPE_UNKNOWN = -1;
    public static final int TYPE_DAB_SERVICE = 0;
    public static final int TYPE_DAB_COMPONENT = 1;
    public static final int TYPE_DAB_ENSEMBLE = 2;
    public static final int TYPE_AMFM_SERVICE = 3;
    public static final int TYPE_SDARS_CATEGORY = 4;
    public static final int TYPE_SDARS_SERVICE = 5;
    public int type = -1;
    public Object object = null;
    public int parameter1 = Integer.MIN_VALUE;
    public int parameter2 = Integer.MIN_VALUE;
    public int hdChannel = 1;

    public TunerObjectContainer(int n, Object object, int n2, int n3) {
        this.type = n;
        this.object = object;
        this.parameter1 = n2;
        this.parameter2 = n3;
        if (this.type == 3) {
            this.hdChannel = n2;
        }
    }

    public TunerObjectContainer() {
        this.type = -1;
        this.object = null;
    }

    public String toString() {
        String string;
        switch (this.type) {
            case 0: {
                string = ((ServiceInfo)this.object).toString();
                break;
            }
            case 1: {
                string = ((ComponentInfo)this.object).toString();
                break;
            }
            case 2: {
                string = ((EnsembleInfo)this.object).toString();
                break;
            }
            case 3: {
                string = ((Station)this.object).toString();
                break;
            }
            case 4: {
                string = ((CategoryInfo)this.object).toString();
                break;
            }
            case 5: {
                string = ((StationInfo)this.object).toString();
                break;
            }
            default: {
                string = "unknown container object type";
            }
        }
        return string;
    }

    public ComponentInfo getComponent() {
        if (this.type == 1) {
            return (ComponentInfo)this.object;
        }
        return null;
    }

    public ServiceInfo getDABService() {
        if (this.type == 0) {
            return (ServiceInfo)this.object;
        }
        return null;
    }

    public EnsembleInfo getEnsemble() {
        if (this.type == 2) {
            return (EnsembleInfo)this.object;
        }
        return null;
    }

    public Station getAMFMService() {
        if (this.type == 3) {
            return (Station)this.object;
        }
        return null;
    }

    public StationInfo getSDARSService() {
        if (this.type == 5) {
            return (StationInfo)this.object;
        }
        return null;
    }

    public CategoryInfo getSDARSCategory() {
        if (this.type == 4) {
            return (CategoryInfo)this.object;
        }
        return null;
    }

    public boolean equals(Object object) {
        TunerObjectContainer tunerObjectContainer;
        try {
            tunerObjectContainer = (TunerObjectContainer)object;
        }
        catch (ClassCastException classCastException) {
            return false;
        }
        return AbstractListHandler.compareTunerObjects(this, tunerObjectContainer);
    }
}

