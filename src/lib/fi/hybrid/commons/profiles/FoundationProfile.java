/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.commons.profiles;

import fi.hybrid.commons.ImageData;
import fi.hybrid.commons.ProfileSpecific;
import fi.hybrid.commons.TargetInfo;
import java.io.FileInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.net.MalformedURLException;
import java.net.URL;
import java.util.Locale;

public class FoundationProfile
implements ProfileSpecific {
    public InputStream openURLInputStream(String string) throws IOException {
        try {
            return new URL(string).openStream();
        }
        catch (Throwable throwable) {
            try {
                return new FileInputStream(string);
            }
            catch (Throwable throwable2) {
                if (throwable instanceof MalformedURLException) {
                    throw new IllegalArgumentException("invalid URL");
                }
                if (throwable instanceof IOException) {
                    throw (IOException)throwable;
                }
                if (throwable instanceof RuntimeException) {
                    throw (RuntimeException)throwable;
                }
                throw (Error)throwable;
            }
        }
    }

    public String getSystemLanguages() {
        Locale locale = Locale.getDefault();
        String string = locale.getLanguage();
        String string2 = locale.getISO3Language();
        if (string.length() == 0 && string2.length() == 0) {
            return "en,eng";
        }
        if (string.length() == 0) {
            return string2;
        }
        if (string2.length() == 0) {
            return string;
        }
        return string + "," + string2;
    }

    public boolean isGraphicsValid(Object object) {
        return false;
    }

    public void getClip(Object object, int[] nArray) {
    }

    public void lockGraphics(Object object, int n, int n2, int n3, int n4, boolean bl) {
    }

    public int[] getOriginOnSurface() {
        return null;
    }

    public int[] getSurfaceClip() {
        return null;
    }

    public int[] getSurfacePixelArray() {
        return null;
    }

    public int getSurfacePixelArrayStride() {
        return 0;
    }

    public boolean isSurfacePremultiplied() {
        return true;
    }

    public void unlockGraphics() {
    }

    public TargetInfo getLockedTargetInfo() {
        return null;
    }

    public boolean isImageValid(Object object) {
        return false;
    }

    public Object loadImage(byte[] byArray) throws IOException {
        return null;
    }

    public ImageData getImageData(Object object) {
        return null;
    }
}

