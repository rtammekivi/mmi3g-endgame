/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.interapp.icon;

import de.audi.atip.interapp.icon.ExtRenderingInfo;
import de.audi.atip.interapp.icon.RenderingInfo;

public interface RenderingInfoProvider {
    public void getResourceIdForPoiIconAsync(int var1, int var2, PoiIconCallback var3);

    public RenderingInfo getResourceIdForTMCEventIcon(int var1, int var2);

    public RenderingInfo getResourceIdForPOIIcon(int var1, int var2);

    public ExtRenderingInfo getRenderingInformationForRoadIcon(int var1, int var2);

    public static interface PoiIconCallback {
        public void renderingInfoReceived(int var1, int var2, RenderingInfo var3);
    }
}

