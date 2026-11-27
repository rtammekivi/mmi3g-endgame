/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.CombiConnector;
import de.audi.atip.hmi.combi.FrameElement;
import de.audi.tghu.hmi.view.combi.CombiUtil;

public class PseudoCombiConnector
implements CombiConnector {
    private static PseudoCombiConnector connector = null;

    private PseudoCombiConnector() {
    }

    public static PseudoCombiConnector getInstance() {
        if (connector == null) {
            connector = new PseudoCombiConnector();
        }
        return connector;
    }

    public void paint(FrameElement frameElement, boolean bl) {
        CombiUtil.getLogChannel().log(10000000, "CombiConnector - painting frame element: %2, hidden: %1", bl, (Object)frameElement);
    }

    public int getSignSetVersion() {
        return 1;
    }

    public boolean processMFLEvents() {
        return true;
    }
}

