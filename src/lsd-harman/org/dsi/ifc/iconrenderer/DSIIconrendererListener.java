/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.iconrenderer;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.iconrenderer.TextRenderingInfo;

public interface DSIIconrendererListener
extends DSIListener {
    public void resourceIdForTMCEventIcon(int var1);

    public void resourceIdForPOIIcon(int var1);

    public void renderingInformationForRoadIcon(int var1, TextRenderingInfo var2);
}

