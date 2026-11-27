/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast;

import de.audi.atip.util.IntegerList;
import de.audi.tghu.media.app.tvbroadcast.DSIHandler;
import de.audi.tghu.media.app.tvbroadcast.TVUtil;
import org.dsi.ifc.tvtuner.ServiceInfo;

public class TVNormAreaSublist {
    private final IntegerList normAreaList = new IntegerList(30);
    private final DSIHandler dsi;

    TVNormAreaSublist(DSIHandler dSIHandler) {
        this.dsi = dSIHandler;
    }

    void add(ServiceInfo serviceInfo) {
        boolean bl = this.addService(serviceInfo);
        if (bl) {
            this.dsi.setNormAreaSubList(this);
        }
    }

    void fill(ServiceInfo[] serviceInfoArray) {
        this.normAreaList.clear();
        for (int i = 0; i < serviceInfoArray.length; ++i) {
            this.addService(serviceInfoArray[i]);
        }
        if (this.normAreaList.size() > 0) {
            this.dsi.setNormAreaSubList(this);
        }
    }

    void clear() {
        this.normAreaList.clear();
    }

    int[] toArray() {
        return this.normAreaList.toArray();
    }

    public String toString() {
        return TVUtil.toString(this.normAreaList.toArray());
    }

    private boolean addService(ServiceInfo serviceInfo) {
        if (serviceInfo != null && serviceInfo.normArea != -1 && !this.normAreaList.contains(serviceInfo.normArea)) {
            this.normAreaList.add(serviceInfo.normArea);
            return true;
        }
        return false;
    }
}

