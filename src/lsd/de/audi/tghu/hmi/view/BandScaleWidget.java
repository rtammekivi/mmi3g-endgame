package de.audi.tghu.hmi.view;

import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;

/** The FM band as a scale with a pointer at the tuned frequency, which it reads from the frequency's label model. */
public class BandScaleWidget
extends LabelWidget {
    private static final float FIRST = 87.5f;
    private static final float LAST = 108.0f;
    private static final int SCALE_X = 20;
    private static final int SCALE_WIDTH = 520;

    public BandScaleWidget(int n, int n2) {
        super(n, n2, SCALE_WIDTH + 2 * SCALE_X, 44);
    }

    public void render(RedrawContext redrawContext) {
        if (!this.compositeDirty[0]) {
            return;
        }
        Composite composite = this.initializeDefaultComposite(redrawContext, this.depth);
        composite.clearDrawables();
        float f = BandScaleWidget.parse(this.text);
        if (f < FIRST || f > LAST) {
            return;
        }
        HWGManager hWGManager = this.terminal.getHWGManager();
        Bitmap bitmap = hWGManager.getPermanentBitmap(Theme.BITMAP_BAND_POINTER, 1);
        bitmap.setPosition(SCALE_X + (int)((f - FIRST) / (LAST - FIRST) * SCALE_WIDTH + 0.5f) - bitmap.getWidth() / 2, 0);
        composite.addDrawable(hWGManager.getPermanentBitmap(Theme.BITMAP_BAND_SCALE, 1), 1);
        composite.addDrawable(bitmap, 0);
    }

    private static float parse(String string) {
        if (string != null) {
            try {
                return Float.parseFloat(string.trim().replace(',', '.'));
            }
            catch (NumberFormatException numberFormatException) {
                return 0.0f;
            }
        }
        return 0.0f;
    }
}
