/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.tmc;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.tmc.TmcMessageExt;

public interface DSITmcOnRouteListener
extends DSIListener {
    public void updateTmcMessagesAhead(TmcMessageExt[] var1, int var2);

    public void updateUrgentMessages(TmcMessageExt[] var1, int var2);

    public void tmcMessage(TmcMessageExt var1);
}

