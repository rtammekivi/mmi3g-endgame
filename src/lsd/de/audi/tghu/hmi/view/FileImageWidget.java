package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import java.io.IOException;

public class FileImageWidget
extends AbstractWidget {
    private final String path;
    private Bitmap bitmap;

    public FileImageWidget(int n, int n2, int n3, int n4, String string) {
        this.setBounds(n, n2, n3, n4);
        this.path = string;
        this.depth = 100;
    }

    protected int getCompositeCount() {
        return 1;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        this.setCompositeDirty(0);
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void setVisible(boolean bl) {
        super.setVisible(bl);
        if (bl) {
            this.setCompositeDirty(0);
        } else if (this.composites[0] != null) {
            this.composites[0].clearDrawables();
        }
    }

    public void disconnecting() {
        this.propagateDisconnecting();
        this.freeComposites();
        if (this.bitmap != null) {
            this.terminal.getHWGManager().getGraphicsHWG().destroyDrawable(this.bitmap);
            this.bitmap = null;
        }
    }

    public void render(RedrawContext redrawContext) {
        if (!this.compositeDirty[0]) {
            return;
        }
        Composite composite = this.initializeDefaultComposite(redrawContext, this.depth);
        composite.clearDrawables();
        if (this.bitmap == null) {
            try {
                this.bitmap = this.terminal.getHWGManager().getGraphicsHWG().createBitmap(1, this.path, false);
            }
            catch (IOException iOException) {
                AbstractWidget.logChannel.log(10000, "FileImageWidget#render no bitmap at %1", (Object)this.path);
                return;
            }
        }
        this.bitmap.setPosition((this.width - this.bitmap.getWidth()) / 2, (this.height - this.bitmap.getHeight()) / 2);
        composite.addDrawable(this.bitmap, 10);
    }
}
