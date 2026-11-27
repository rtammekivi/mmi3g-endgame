/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi;

import de.audi.atip.hmi.view.Screen;
import java.io.InputStream;

public interface HMIBundle {
    public static final String PROP_KEY_APP_NAME = "ApplicationName";
    public static final String PROP_KEY_SKIN = "Skin";

    public Screen getScreen(int var1);

    public String getSkin();

    public int getId();

    public InputStream getImageInputStream(int var1);

    public InputStream getImageInputStream(int var1, int var2);

    public String getImagePath(int var1, int var2);

    public String getText(int var1);
}

