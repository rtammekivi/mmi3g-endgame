/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.tghu.hmi.view.combi.CombiController;

public interface CombiTitle {
    public static final int TYPE_NONE = 0;
    public static final int TYPE_TITLE = 1;
    public static final int TYPE_TA_PTY = 2;
    public static final int TYPE_SDS = 3;

    public int getType();

    public void setType(int var1);

    public int getStatus();

    public void setActive(boolean var1);

    public void setCombiController(CombiController var1);

    public void keyPressed(KeyEvent var1);
}

