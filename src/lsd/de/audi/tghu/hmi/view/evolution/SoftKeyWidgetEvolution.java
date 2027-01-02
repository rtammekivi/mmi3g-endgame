// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.hmi.view.evolution;

import de.audi.tghu.hmi.view.DecoratorWidget;
import de.audi.tghu.hmi.view.Layout;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Bitmap;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.AbstractWidget;
import fi.hybrid.hwg.Drawable;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.Theme;
import de.audi.tghu.hmi.view.AbstractSoftKeyWidget;

public class SoftKeyWidgetEvolution extends AbstractSoftKeyWidget
{
    private static final int INDEX_BACKGROUND = 0;
    private static final int INDEX_LAMP = 1;
    private boolean telBitmapsPositioned;
    
    public SoftKeyWidgetEvolution() {
        this.telBitmapsPositioned = false;
        super.role |= 0xC0;
    }
    
    public SoftKeyWidgetEvolution(final int n, final int n2, final int n3, final int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }
    
    protected int getCompositeCount() {
        return 2;
    }
    
    public void render(final RedrawContext redrawContext) {
        if (!this.telBitmapsPositioned) {
            this.positionTelBitmaps();
        }
        if (super.compositeDirty[0]) {
            final HWGManager hwgManager = super.terminal.getHWGManager();
            final Layout layout0 = hwgManager.getLayout();
            int distance = layout0.getDistance(16);
            if (super.bitmapIndices.length <= 2 + distance) {
                distance = 0;
            }
            final Bitmap permanentBitmap = hwgManager.getPermanentBitmap(super.bitmapIndices[2 + distance], 1);
            if (super.composites[0] == null) {
                super.composites[0] = hwgManager.getComposite(permanentBitmap.getWidth(), permanentBitmap.getHeight());
                hwgManager.addDrawable(super.composites[0], 20);
            }
            final Composite composite = super.composites[0];
            composite.clearDrawables();
            composite.addDrawable(permanentBitmap, 1);
            this.addLitKey(composite);
            composite.setOpacity(super.opacity);
            composite.setPosition(super.x, super.y);
        }
        if (super.compositeDirty[1]) {
            final int currentVisState = this.getCurrentVisState();
            if (currentVisState > 0) {
                final HWGManager hwgManager2 = super.terminal.getHWGManager();
                final Layout layout = hwgManager2.getLayout();
                int distance2 = layout.getDistance(16);
                if (super.bitmapIndices.length <= currentVisState + distance2) {
                    distance2 = 0;
                }
                final Bitmap permanentBitmap2 = hwgManager2.getPermanentBitmap(super.bitmapIndices[currentVisState + distance2], 1);
                if (super.composites[1] == null) {
                    super.composites[1] = hwgManager2.getComposite(permanentBitmap2.getWidth(), permanentBitmap2.getHeight());
                    hwgManager2.addDrawable(super.composites[1], 19);
                }
                final Composite composite2 = super.composites[1];
                composite2.clearDrawables();
                composite2.addDrawable(permanentBitmap2, 0);
                composite2.setOpacity(super.opacity);
                switch (super.listenEvent) {
                    case 9: {
                        composite2.setPosition(super.x + layout.getDistance(4), super.y + layout.getDistance(5));
                        break;
                    }
                    case 11: {
                        composite2.setPosition(super.x + layout.getDistance(6), super.y + layout.getDistance(7));
                        break;
                    }
                    case 10: {
                        composite2.setPosition(super.x + layout.getDistance(8), super.y + layout.getDistance(9));
                        break;
                    }
                    case 12: {
                        composite2.setPosition(super.x + layout.getDistance(10), super.y + layout.getDistance(11));
                        break;
                    }
                    default: {
                        AbstractWidget.logChannel.log(10000, "SoftkeyWidgetEvolution#connected unknown listenEvent cannot determine softkey position. listenEvent: %1", super.listenEvent);
                        break;
                    }
                }
            }
            else if (super.composites[1] != null) {
                super.composites[1].clearDrawables();
            }
        }
    }
    
    private void addLitKey(final Composite composite) {
        final int key = Theme.isEnabled() ? Theme.key(super.screenFactory) : -1;
        if (key < 0 || Theme.corner(key) != this.getCorner()) {
            return;
        }
        final Bitmap bitmap = super.terminal.getHWGManager().getPermanentBitmap(Theme.BITMAP_KEY + key, 1);
        bitmap.setPosition((Theme.corner(key) < 2) ? 0 : (composite.getWidth() - bitmap.getWidth()), Theme.keyY(key));
        composite.addDrawable(bitmap, 0);
    }

    private int getCorner() {
        switch (super.listenEvent) {
            case 9: {
                return 0;
            }
            case 10: {
                return 1;
            }
            case 11: {
                return 2;
            }
            case 12: {
                return 3;
            }
        }
        return -1;
    }

    private void positionTelBitmaps() {
        if (super.children != null) {
            final HWGManager hwgManager = super.terminal.getHWGManager();
            final Layout layout = hwgManager.getLayout();
            for (int size = super.children.size(), i = 0; i < size; ++i) {
                Object value = super.children.get(i);
                if (value instanceof DecoratorWidget) {
                    final DecoratorWidget decoratorWidget = (DecoratorWidget)value;
                    decoratorWidget.setY(decoratorWidget.getY() + layout.getDistance(17));
                }
            }
        }
        this.telBitmapsPositioned = true;
    }
    
    protected int getCurrentVisState() {
        if (this.isEnabled()) {
            if (this.pressed) {
                return 4;
            }
            if (this.isHighlighted()) {
                return 3;
            }
            return 1;
        }
        return 0;
    }
    
    public void setVisible(final boolean visible) {
        super.setVisible(visible);
        if (super.composites[0] != null) {
            if (visible) {
                super.terminal.getHWGManager().addDrawable(super.composites[0], 20);
                this.setCompositesDirty(true);
            }
            else {
                super.terminal.getHWGManager().releaseDrawable(super.composites[0]);
            }
        }
    }
    
    public void setEnabled(final boolean enabled) {
        super.setEnabled(enabled);
        this.setCompositeDirty(1);
    }
    
    public void setPressed(final boolean pressed) {
        super.setPressed(pressed);
        this.setCompositeDirty(1);
    }
}
