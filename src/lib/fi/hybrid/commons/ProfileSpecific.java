/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.commons;

import fi.hybrid.commons.ImageData;
import fi.hybrid.commons.TargetInfo;
import java.io.IOException;
import java.io.InputStream;

public interface ProfileSpecific {
    public String getSystemLanguages();

    public InputStream openURLInputStream(String var1) throws IOException;

    public boolean isImageValid(Object var1);

    public Object loadImage(byte[] var1) throws IOException;

    public ImageData getImageData(Object var1);

    public boolean isGraphicsValid(Object var1);

    public void getClip(Object var1, int[] var2);

    public void lockGraphics(Object var1, int var2, int var3, int var4, int var5, boolean var6);

    public TargetInfo getLockedTargetInfo();

    public void unlockGraphics();
}

