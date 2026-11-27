/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.iconrenderer;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSIIconrenderer
extends DSIGlobal {
    public static final int VERSION_MAJOR = 1;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final short RT_RESOURCEIDFORTMCEVENTICON = 1000;
    public static final short RT_RESOURCEIDFORPOIICON = 1001;
    public static final short RT_RENDERINGINFORMATIONFORROADICON = 1002;
    public static final short RP_RESOURCEIDFORTMCEVENTICON = 2000;
    public static final short RP_RESOURCEIDFORPOIICON = 2001;
    public static final short RP_RENDERINGINFORMATIONFORROADICON = 2002;

    public void resourceIdForTMCEventIcon(int var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void resourceIdForPOIIcon(int var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void renderingInformationForRoadIcon(int var1, int var2) throws DSINonFatalException, DSIFatalException;
}

