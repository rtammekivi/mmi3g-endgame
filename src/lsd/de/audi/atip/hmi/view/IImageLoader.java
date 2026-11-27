/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.view;

import java.io.InputStream;

public interface IImageLoader {
    public void clearImageCache();

    public Object getHybridImageFromCache(int var1, int var2);

    public Object loadHybridImage(String var1, boolean var2, int var3);

    public Object loadHybridImage(int var1, InputStream var2, int var3);

    public Object loadHybridImage(int var1, InputStream var2, boolean var3, int var4);

    public Object loadHybridImage(int var1, String var2, boolean var3, int var4);

    public Object getRessourceIconViaExtractor(int var1, boolean var2, int var3);

    public Object getRessourceIconViaPath(String var1, boolean var2, int var3);

    public Object getHybridErrorImage();

    public Object getEmptyImage();
}

