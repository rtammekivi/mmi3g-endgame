/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.commons.configuration;

import fi.hybrid.commons.platforms.JSEPlatform;
import fi.hybrid.commons.profiles.FoundationProfile;
import fi.hybrid.hwg.NativeProxyNoFinalizer;

public final class Config {
    private Config() {
    }

    public static String getPropertyAsString(String string) {
        if ("hybrid.platform.class".equals(string)) {
            return "fi.hybrid.commons.platforms.JSEPlatform";
        }
        if ("hybrid.profile.class".equals(string)) {
            return "fi.hybrid.commons.profiles.FoundationProfile";
        }
        if ("hybrid.nativeProxy.class".equals(string)) {
            return "fi.hybrid.hwg.NativeProxyNoFinalizer";
        }
        if ("hybrid.audi2DLibraryVersion".equals(string)) {
            return "20080626";
        }
        return null;
    }

    public static Object getPropertyAsInstance(String string) {
        if ("hybrid.platform.class".equals(string)) {
            return new JSEPlatform();
        }
        if ("hybrid.profile.class".equals(string)) {
            return new FoundationProfile();
        }
        if ("hybrid.nativeProxy.class".equals(string)) {
            return new NativeProxyNoFinalizer();
        }
        return null;
    }
}

