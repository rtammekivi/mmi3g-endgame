/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIFatalException
 *  org.dsi.ifc.base.DSINonFatalException
 *  org.dsi.ifc.keypanel.DSIKeyPanel
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.NullDSIBaseAdapter;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.keypanel.DSIKeyPanel;

public class NullDSIKeyPanelAdapter
extends NullDSIBaseAdapter
implements DSIKeyPanel {
    public void setIllumination(int n, int n2, boolean bl) throws DSINonFatalException, DSIFatalException {
    }
}

