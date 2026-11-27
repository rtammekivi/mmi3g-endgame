// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.development.manager;

import java.util.Iterator;
import fi.hybrid.hwg.Composite;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.a2dg.SolidPaint;
import fi.hybrid.hwg.TextElement;
import fi.hybrid.hwg.Font;
import fi.hybrid.a2dg.Disposable;
import fi.hybrid.hwg.Drawable;
import de.audi.tghu.fwhmi.HMITerminalRegistry;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.hwg.Graphics;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import java.util.ArrayList;

public class ResMan
{
    private static ResMan resourceManager;
    private int screenId;
    private ArrayList composites;
    private ArrayList temporaryHWG;
    private ArrayList temporaryA2DG;
    private ArrayList longLifeHWG;
    private ArrayList longLifeA2DG;
    private HMITerminalImpl terminal;
    private HWGManager hwgManager;
    private Graphics hwg;
    private Graphics2D g2d;
    private boolean isRunning;
    
    public static ResMan getInstance() {
        if (ResMan.resourceManager == null) {
            ResMan.resourceManager = new ResMan();
        }
        return ResMan.resourceManager;
    }
    
    private ResMan() {
        this.isRunning = false;
        this.screenId = -999;
        this.composites = new ArrayList();
        this.temporaryHWG = new ArrayList();
        this.temporaryA2DG = new ArrayList();
        this.longLifeHWG = new ArrayList();
        this.longLifeA2DG = new ArrayList();
        this.terminal = (HMITerminalImpl)HMITerminalRegistry.getTerminal(0);
        this.hwgManager = this.getTerminal().getHWGManager();
        this.hwg = this.hwgManager.getGraphicsHWG();
        this.g2d = Graphics2D.getInstance();
    }
    
    public int getSizeHWG() {
        return this.temporaryHWG.size() + this.longLifeHWG.size();
    }
    
    public int getSizeA2DG() {
        return this.temporaryA2DG.size() + this.longLifeA2DG.size();
    }
    
    public int getSizeComposites() {
        return this.composites.size();
    }
    
    public HMITerminalImpl getTerminal() {
        return this.terminal;
    }
    
    public Graphics getHWG() {
        return this.hwg;
    }
    
    public HWGManager getHWGManager() {
        return this.hwgManager;
    }
    
    public Graphics2D getG2D() {
        return this.g2d;
    }
    
    private void gc(final int screenId) {
        if (this.screenId != screenId) {
            this.cleanUp();
            this.screenId = screenId;
        }
    }
    
    private void addHWG(final Drawable drawable, final boolean b) {
        if (!b) {
            this.temporaryHWG.add(drawable);
        }
        else {
            this.longLifeHWG.add(drawable);
        }
    }
    
    private void addA2DG(final Disposable disposable, final boolean b) {
        if (!b) {
            this.temporaryA2DG.add(disposable);
        }
        else {
            this.longLifeA2DG.add(disposable);
        }
    }
    
    public TextElement newTextElement(final int n, final Font font, final String s, final boolean b) {
        if (!b) {
            this.gc(n);
        }
        final TextElement textElement = this.hwg.createTextElement(font, s, 0);
        this.addHWG(textElement, b);
        return textElement;
    }
    
    public SolidPaint newSolidPaint(final int n, final int n2, final boolean b) {
        if (!b) {
            this.gc(n);
        }
        final SolidPaint solidPaint = new SolidPaint(n2);
        this.addA2DG(solidPaint, b);
        return solidPaint;
    }
    
    public Bitmap newBitmap(final int n, final int n2, final int n3, final boolean b) {
        if (!b) {
            this.gc(n);
        }
        final Bitmap bitmap = this.hwg.createBitmap(1, n2, n3);
        this.addHWG(bitmap, b);
        return bitmap;
    }
    
    public Path newPath(final int n, final int n2, final int n3, final boolean b) {
        if (!b) {
            this.gc(n);
        }
        final Path path = new Path(n2, n3);
        this.addA2DG(path, b);
        return path;
    }
    
    public Composite newComposite(final int n, final int n2, final int n3) {
        this.gc(n);
        final Composite composite = this.hwg.createComposite(n2, n3);
        this.composites.add(composite);
        return composite;
    }
    
    private void cleanUp() {
        if (!this.isRunning) {
            this.isRunning = true;
            if (this.composites != null) {
                final Iterator iterator = this.composites.iterator();
                while (iterator.hasNext()) {
                    final Composite composite = (Composite)iterator.next();
                    composite.clearDrawables();
                    this.hwg.destroyDrawable(composite);
                }
                this.composites.clear();
            }
            if (this.temporaryHWG != null) {
                final Iterator iterator2 = this.temporaryHWG.iterator();
                while (iterator2.hasNext()) {
                    final Drawable drawable = (Drawable)iterator2.next();
                    this.hwg.destroyDrawable(drawable);
                }
                this.temporaryHWG.clear();
            }
            if (this.temporaryA2DG != null) {
                final Iterator iterator3 = this.temporaryA2DG.iterator();
                while (iterator3.hasNext()) {
                    Disposable disposable2;
                    (disposable2 = (Disposable)iterator3.next()).dispose();
                }
                this.temporaryA2DG.clear();
            }
            this.isRunning = false;
        }
    }
    
    public void finalCleanUp() {
        this.cleanUp();
        if (this.longLifeHWG != null) {
            final Iterator iterator = this.longLifeHWG.iterator();
            while (iterator.hasNext()) {
                final Drawable drawable = (Drawable)iterator.next();
                this.hwg.destroyDrawable(drawable);
            }
            this.longLifeHWG.clear();
        }
        if (this.longLifeA2DG != null) {
            final Iterator iterator2 = this.longLifeA2DG.iterator();
            while (iterator2.hasNext()) {
                Disposable disposable1;
                (disposable1 = (Disposable)iterator2.next()).dispose();
            }
            this.longLifeA2DG.clear();
        }
    }
    
    static {
        ResMan.resourceManager = null;
    }
}
