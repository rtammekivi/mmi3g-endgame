/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.keypanel;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.keypanel.EncoderInfo;
import org.dsi.ifc.keypanel.KeyInfo;

public interface DSIKeyPanelListener
extends DSIListener {
    public void updateKey(KeyInfo var1, int var2);

    public void updateEncoder(EncoderInfo var1, int var2);
}

