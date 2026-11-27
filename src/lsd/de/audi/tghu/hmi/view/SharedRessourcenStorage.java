// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.hmi.view;

import fi.hybrid.hwg.Drawable;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Bitmap;

public class SharedRessourcenStorage
{
    private HWGManager hwgManager;
    private Bitmap[] bitmaps;
    private boolean[] bitmapsDirty;
    private Composite[] composites;
    private int[] destroyOrder;
    private Path[] paths;
    
    public SharedRessourcenStorage(final HWGManager hwgManager, final int n, final int n2, final int n3) {
        if (n > 0) {
            this.composites = new Composite[n];
        }
        if (n2 > 0) {
            this.bitmaps = new Bitmap[n2];
            this.bitmapsDirty = new boolean[n2];
        }
        if (n3 > 0) {
            this.paths = new Path[n3];
        }
        this.hwgManager = hwgManager;
    }
    
    public Bitmap getBitmap(final int n) {
        if (this.bitmaps != null && this.bitmaps.length > n) {
            return this.bitmaps[n];
        }
        AbstractWidget.logChannel.log(10000, "SharedRessourcenStorage#getBitmap no bitmap for index: %1", n);
        return null;
    }
    
    public Composite getComposite(final int n) {
        if (this.composites != null && this.composites.length > n) {
            return this.composites[n];
        }
        AbstractWidget.logChannel.log(10000, "SharedRessourcenStorage#getComposite no composite for index: %1", n);
        return null;
    }
    
    public void setDestroyOrderComposites(final int[] destroyOrder) {
        this.destroyOrder = destroyOrder;
    }
    
    public Path getPath(final int n) {
        if (this.paths != null && this.paths.length > n) {
            return this.paths[n];
        }
        AbstractWidget.logChannel.log(10000, "SharedRessourcenStorage#getPath no path for index: %1", n);
        return null;
    }
    
    public void clearComposite(final int n) {
        final Composite composite = this.getComposite(n);
        if (composite != null) {
            composite.clearDrawables();
            composite.setMask(null);
        }
    }
    
    public void destroyBitmap(final int n) {
        final Bitmap bitmap = this.getBitmap(n);
        if (bitmap != null) {
            this.hwgManager.destroyDrawable(bitmap);
            this.removeBitmap(n);
        }
    }
    
    public void destroyComposite(final int n) {
        final Composite composite = this.getComposite(n);
        if (composite != null) {
            composite.clearDrawables();
            this.hwgManager.destroyDrawable(composite);
            this.removeComposite(n);
        }
    }
    
    public void destroyPath(final int n) {
        final Path path = this.getPath(n);
        if (path != null) {
            path.dispose();
            this.removePath(n);
        }
    }
    
    public void destroyRessources() {
        if (this.destroyOrder != null) {
            for (int i = 0; i < this.destroyOrder.length; ++i) {
                this.destroyComposite(this.destroyOrder[i]);
            }
        }
        else if (this.composites != null) {
            AbstractWidget.logChannel.log(10000000, "SharedRessourcenStorage#destroyRessources no destroyorder set for composites");
            for (int j = 0; j < this.composites.length; ++j) {
                this.destroyComposite(j);
            }
        }
        if (this.bitmaps != null) {
            for (int k = 0; k < this.bitmaps.length; ++k) {
                this.destroyBitmap(k);
            }
        }
        if (this.paths != null) {
            for (int l = 0; l < this.paths.length; ++l) {
                this.destroyPath(l);
            }
        }
    }
    
    public void removeBitmap(final int n) {
        if (this.bitmaps != null && n < this.bitmaps.length) {
            this.bitmaps[n] = null;
        }
        else {
            AbstractWidget.logChannel.log(10000000, "SharedRessourcenStorage#removeBitmap can't remove bimtap for index: %1", n);
        }
    }
    
    public void removeComposite(final int n) {
        if (this.composites != null && n < this.composites.length) {
            this.composites[n] = null;
        }
        else {
            AbstractWidget.logChannel.log(10000000, "SharedRessourcenStorage#removeComposite can't remove composite for index: %1", n);
        }
    }
    
    public void removePath(final int n) {
        if (this.paths != null && n < this.paths.length) {
            this.paths[n] = null;
        }
        else {
            AbstractWidget.logChannel.log(10000000, "SharedRessourcenStorage#removePath can't remove path for index: %1", n);
        }
    }
    
    public void storeBitmap(final int n, final Bitmap bitmap) {
        if (this.bitmaps != null && n < this.bitmaps.length) {
            this.bitmaps[n] = bitmap;
        }
        else {
            AbstractWidget.logChannel.log(10000000, "SharedRessourcenStorage#storeBitmap can't store bitmap for index: %1", n);
        }
    }
    
    public void storeComposite(final int n, final Composite composite) {
        if (this.composites != null && n < this.composites.length) {
            this.composites[n] = composite;
        }
        else {
            AbstractWidget.logChannel.log(10000000, "SharedRessourcenStorage#storeComposite can't store composite for index: %1", n);
        }
    }
    
    public void storePath(final int n, final Path path) {
        if (this.paths != null && n < this.paths.length) {
            this.paths[n] = path;
        }
        else {
            AbstractWidget.logChannel.log(10000000, "SharedRessourcenStorage#storePath can't store path for index: %1", n);
        }
    }
    
    public void setBitmapDirty(final int n, final boolean b) {
        if (this.bitmapsDirty != null && n < this.bitmapsDirty.length) {
            this.bitmapsDirty[n] = b;
        }
        else {
            AbstractWidget.logChannel.log(10000000, "SharedRessourcenStorage#setBitmapDirty can't set bitmap dirty for index: %1", n);
        }
    }
    
    public boolean isBitmapDirty(final int n) {
        if (this.bitmapsDirty != null && n < this.bitmapsDirty.length) {
            return this.bitmapsDirty[n];
        }
        AbstractWidget.logChannel.log(10000000, "SharedRessourcenStorage#isBitmapDirty can't get information for index: %1", n);
        return false;
    }
}
