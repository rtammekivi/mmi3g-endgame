// 
// Decompiled by Procyon v0.6.0
// 

package fi.hybrid.a2dg;

import fi.hybrid.commons.NativeProxy;
import fi.hybrid.hwg.Bitmap;
import java.util.Hashtable;
import fi.hybrid.commons.HGContext;
import fi.hybrid.hwg.Resource;

public final class Graphics2D extends Resource
{
    public static final int RENDERING_QUALITY_DRAFT = 4608;
    public static final int RENDERING_QUALITY_FAST = 4609;
    public static final int RENDERING_QUALITY_BEST = 4610;
    public static final int CAPSTYLE_BUTT = 5888;
    public static final int CAPSTYLE_ROUND = 5889;
    public static final int CAPSTYLE_SQUARE = 5890;
    public static final int JOINSTYLE_MITER = 6144;
    public static final int JOINSTYLE_ROUND = 6145;
    public static final int JOINSTYLE_BEVEL = 6146;
    public static final int FILLRULE_EVENODD = 6400;
    public static final int FILLRULE_NONZERO = 6401;
    static final int STROKE_PATH = 1;
    static final int FILL_PATH = 2;
    static final int FILL_AND_STROKE_PATH = 3;
    static final int VERSION_MAJOR = 2;
    static final int VERSION_MINOR = 0;
    static final int VERSION_PATCH = 0;
    private static Graphics2D theInstance;
    HGContext ctx;
    Hashtable properties;
    private Object currentTarget;
    private Object prevTarget;
    
    private Graphics2D() {
        this.ctx = HGContext.getInstance();
        synchronized (fi.hybrid.commons.HGContext.class) {
            final HGContext ctx = this.ctx;
            super.peer = ctx.returnFromNative(create(ctx.getHandle()));
        }
        super.peer.setJavaPeer(this);
        (this.properties = new Hashtable()).put("version", "2.0.0");
        final int[] array = new int[2];
        synchronized (fi.hybrid.commons.HGContext.class) {
            getIntProperties(super.peer.getHandle(), array);
            this.ctx.returnFromNative();
        }
        this.properties.put("maxDashCount", new Integer(array[0]));
        this.properties.put("maxGradientStops", new Integer(array[1]));
    }
    
    public static void shutdown() {
        if (Graphics2D.theInstance != null) {
            Graphics2D.theInstance.destroy();
            Graphics2D.theInstance = null;
        }
    }
    
    private static native int create(final int p0);
    
    private static native void getIntProperties(final int p0, final int[] p1);
    
    public static Graphics2D getInstance() {
        synchronized (fi.hybrid.commons.HGContext.class) {
            if (Graphics2D.theInstance == null) {
                Graphics2D.theInstance = new Graphics2D();
            }
            return Graphics2D.theInstance;
        }
    }
    
    public Hashtable getProperties() {
        return (Hashtable)this.properties.clone();
    }
    
    public void bindTarget(final Bitmap currentTarget) {
        if (this.currentTarget != null) {
            throw new IllegalStateException("Target already bound");
        }
        synchronized (fi.hybrid.commons.HGContext.class) {
            bindTarget(super.peer.getHandle(), this.ctx.getNativeProxy(currentTarget, 3).getHandle());
            this.ctx.returnFromNative();
        }
        this.currentTarget = currentTarget;
    }
    
    private static native void bindTarget(final int p0, final int p1);
    
    public void releaseTarget() {
        if (this.currentTarget == null) {
            throw new IllegalStateException("No rendering target bound");
        }
        synchronized (fi.hybrid.commons.HGContext.class) {
            releaseTarget(super.peer.getHandle());
            this.ctx.returnFromNative();
        }
        this.prevTarget = this.currentTarget;
        this.currentTarget = null;
    }
    
    private static native void releaseTarget(final int p0);
    
    public void setStroke(final Paint paint) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            setPaint(super.peer.getHandle(), (paint == null) ? 0 : paint.getPeerHandle(), 1);
            this.ctx.returnFromNative();
        }
    }
    
    public void setFill(final Paint paint) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            setPaint(super.peer.getHandle(), (paint == null) ? 0 : paint.getPeerHandle(), 2);
            this.ctx.returnFromNative();
        }
    }
    
    private static native void setPaint(final int p0, final int p1, final int p2);
    
    public void setFillRule(final int n) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            setFillRule(super.peer.getHandle(), n);
            this.ctx.returnFromNative();
        }
    }
    
    private static native void setFillRule(final int p0, final int p1);
    
    public int getFillRule() {
        synchronized (fi.hybrid.commons.HGContext.class) {
            return getFillRule(super.peer.getHandle());
        }
    }
    
    private static native int getFillRule(final int p0);
    
    public void setStrokeWidth(final float n) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            setStrokeWidth(super.peer.getHandle(), n);
            this.ctx.returnFromNative();
        }
    }
    
    private static native void setStrokeWidth(final int p0, final float p1);
    
    public float getStrokeWidth() {
        synchronized (fi.hybrid.commons.HGContext.class) {
            return getStrokeWidth(super.peer.getHandle());
        }
    }
    
    private static native float getStrokeWidth(final int p0);
    
    public void setStrokeCapStyle(final int n) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            setStrokeCapStyle(super.peer.getHandle(), n);
            this.ctx.returnFromNative();
        }
    }
    
    private static native void setStrokeCapStyle(final int p0, final int p1);
    
    public int getStrokeCapStyle() {
        synchronized (fi.hybrid.commons.HGContext.class) {
            return getStrokeCapStyle(super.peer.getHandle());
        }
    }
    
    private static native int getStrokeCapStyle(final int p0);
    
    public void setStrokeLineJoinStyle(final int n) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            setStrokeLineJoinStyle(super.peer.getHandle(), n);
            this.ctx.returnFromNative();
        }
    }
    
    private static native void setStrokeLineJoinStyle(final int p0, final int p1);
    
    public int getStrokeLineJoinStyle() {
        synchronized (fi.hybrid.commons.HGContext.class) {
            return getStrokeLineJoinStyle(super.peer.getHandle());
        }
    }
    
    private static native int getStrokeLineJoinStyle(final int p0);
    
    public void setStrokeMiterLimit(final float n) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            setStrokeMiterLimit(super.peer.getHandle(), n);
            this.ctx.returnFromNative();
        }
    }
    
    private static native void setStrokeMiterLimit(final int p0, final float p1);
    
    public float getStrokeMiterLimit() {
        synchronized (fi.hybrid.commons.HGContext.class) {
            return getStrokeMiterLimit(super.peer.getHandle());
        }
    }
    
    private static native float getStrokeMiterLimit(final int p0);
    
    public Paint getFill() {
        synchronized (fi.hybrid.commons.HGContext.class) {
            final NativeProxy returnFromNative = this.ctx.returnFromNative(getPaint(super.peer.getHandle(), 2));
            if (returnFromNative == null) {
                return null;
            }
            return (Paint)returnFromNative.getJavaPeer();
        }
    }
    
    public Paint getStroke() {
        synchronized (fi.hybrid.commons.HGContext.class) {
            final NativeProxy returnFromNative = this.ctx.returnFromNative(getPaint(super.peer.getHandle(), 1));
            if (returnFromNative == null) {
                return null;
            }
            return (Paint)returnFromNative.getJavaPeer();
        }
    }
    
    private static native int getPaint(final int p0, final int p1);
    
    public void setStrokeDashArray(final float[] array) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            setStrokeDashArray(super.peer.getHandle(), array);
            this.ctx.returnFromNative();
        }
    }
    
    private static native void setStrokeDashArray(final int p0, final float[] p1);
    
    public void getStrokeDashArray(final float[] array) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            getStrokeDashArray(super.peer.getHandle(), array);
            this.ctx.returnFromNative();
        }
    }
    
    private static native void getStrokeDashArray(final int p0, final float[] p1);
    
    public int getStrokeDashArrayLength() {
        synchronized (fi.hybrid.commons.HGContext.class) {
            return getStrokeDashArrayLength(super.peer.getHandle());
        }
    }
    
    private static native int getStrokeDashArrayLength(final int p0);
    
    public void setStrokeDashPhase(final float n) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            setStrokeDashPhase(super.peer.getHandle(), n);
            this.ctx.returnFromNative();
        }
    }
    
    private static native void setStrokeDashPhase(final int p0, final float p1);
    
    public float getStrokeDashPhase() {
        synchronized (fi.hybrid.commons.HGContext.class) {
            return getStrokeDashPhase(super.peer.getHandle());
        }
    }
    
    private static native float getStrokeDashPhase(final int p0);
    
    public void setRenderingQuality(final int n) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            setRenderingQuality(super.peer.getHandle(), n);
            this.ctx.returnFromNative();
        }
    }
    
    private static native void setRenderingQuality(final int p0, final int p1);
    
    public int getRenderingQuality() {
        synchronized (fi.hybrid.commons.HGContext.class) {
            return getRenderingQuality(super.peer.getHandle());
        }
    }
    
    private static native int getRenderingQuality(final int p0);
    
    public void strokePath(final Path path) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            drawPath(super.peer.getHandle(), path.getPeerHandle(), 1);
            this.ctx.returnFromNative();
        }
    }
    
    public void fillPath(final Path path) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            drawPath(super.peer.getHandle(), path.getPeerHandle(), 2);
            this.ctx.returnFromNative();
        }
    }
    
    public void fillAndStrokePath(final Path path) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            drawPath(super.peer.getHandle(), path.getPeerHandle(), 3);
            this.ctx.returnFromNative();
        }
    }
    
    private static native void drawPath(final int p0, final int p1, final int p2);
    
    public void fillRect(final int n, final int n2, final int n3, final int n4) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            drawRect(super.peer.getHandle(), n, n2, n3, n4, 2);
            this.ctx.returnFromNative();
        }
    }
    
    private static native void drawRect(final int p0, final int p1, final int p2, final int p3, final int p4, final int p5);
    
    public final void clear(final int n) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            clear(super.peer.getHandle(), n);
            this.ctx.returnFromNative();
        }
    }
    
    private static native void clear(final int p0, final int p1);
    
    public final void clearRect(final int n, final int n2, final int n3, final int n4, final int n5) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            clearRect(super.peer.getHandle(), n, n2, n3, n4, n5);
            this.ctx.returnFromNative();
        }
    }
    
    private static native void clearRect(final int p0, final int p1, final int p2, final int p3, final int p4, final int p5);
    
    public void strokeRect(final int n, final int n2, final int n3, final int n4) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            drawRect(super.peer.getHandle(), n, n2, n3, n4, 1);
            this.ctx.returnFromNative();
        }
    }
    
    public void fillAndStrokeRect(final int n, final int n2, final int n3, final int n4) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            drawRect(super.peer.getHandle(), n, n2, n3, n4, 3);
            this.ctx.returnFromNative();
        }
    }
    
    public void setClip(final int n, final int n2, final int n3, final int n4) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            setClip(super.peer.getHandle(), n, n2, n3, n4);
            this.ctx.returnFromNative();
        }
    }
    
    private static native void setClip(final int p0, final int p1, final int p2, final int p3, final int p4);
    
    public void getClip(final int[] array) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            getClip(super.peer.getHandle(), array);
            this.ctx.returnFromNative();
        }
    }
    
    private static native void getClip(final int p0, final int[] p1);
    
    public void resetClip() {
        synchronized (fi.hybrid.commons.HGContext.class) {
            resetClip(super.peer.getHandle());
            this.ctx.returnFromNative();
        }
    }
    
    private static native void resetClip(final int p0);
    
    public void setTransform(final Transform transform) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            setTransform(super.peer.getHandle(), (transform == null) ? 0 : transform.getPeerHandle());
            this.ctx.returnFromNative();
        }
    }
    
    private static native void setTransform(final int p0, final int p1);
    
    public Transform getTransform() {
        synchronized (fi.hybrid.commons.HGContext.class) {
            final NativeProxy returnFromNative = this.ctx.returnFromNative(getTransform(super.peer.getHandle()));
            if (returnFromNative == null) {
                return null;
            }
            return (Transform)returnFromNative.getJavaPeer();
        }
    }
    
    private static native int getTransform(final int p0);
    
}
