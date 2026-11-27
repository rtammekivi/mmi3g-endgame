/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.commons;

import fi.hybrid.commons.ProfileSpecific;
import fi.hybrid.commons.TargetInfo;

public class TargetManager {
    private ProfileSpecific profile;

    TargetManager(ProfileSpecific profileSpecific) {
        this.profile = profileSpecific;
    }

    public boolean isGraphicsValid(Object object) {
        return this.profile.isGraphicsValid(object);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public TargetInfo bindTarget(Object object, int n, int n2, int n3, int n4, boolean bl) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            if (!this.profile.isGraphicsValid(object)) {
                return null;
            }
            this.profile.lockGraphics(object, n, n2, n3, n4, bl);
            return this.profile.getLockedTargetInfo();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void releaseTarget() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            this.profile.unlockGraphics();
        }
    }

    public void getClip(Object object, int[] nArray) {
        this.profile.getClip(object, nArray);
    }

    public boolean canRenderDirect() {
        return this.profile.getLockedTargetInfo().getSurfacePixelArray() == null;
    }

}

