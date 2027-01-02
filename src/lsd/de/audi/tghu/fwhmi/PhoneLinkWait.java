package de.audi.tghu.fwhmi;

import de.audi.atip.hmi.event.TimerSyncer;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.FontLoader;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.Theme;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.a2dg.SolidPaint;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;

class PhoneLinkWait extends AbstractWidget implements TimerListener {
    static final int W = 800;
    static final int H = 480;
    static final int ACCENT = Theme.isEnabled() ? Theme.graphics(-37376) : 0xFFFF0000;
    static final int DIM = Theme.isEnabled() ? 0xFF000000 | ACCENT >> 2 & 0x3F3F3F : 0xFF4A1414;
    static final int GREY = 0xFF8A8A8A;
    static final int RING = 120;
    static final int RADIUS = 54;
    static final int CX = 400;
    static final int CY = 180;
    static final int SEGMENTS = 16;
    static final float SWEEP = 90.0f;
    static final float STEP = 24.0f;
    static final int TICK_MS = 80;
    private static SolidPaint red;
    private static SolidPaint dim;
    private static volatile String fault;
    private final Timer timer = new Timer("PhoneLinkWait", TICK_MS, false, new TimerSyncer(this));
    private Bitmap back;
    private Bitmap face;
    private Bitmap arc;
    private Path arcPath;
    private float[] arcPoints;
    private TextElement line;
    private TextElement hint;
    private float angle;
    private boolean spinning;

    PhoneLinkWait() {
        this.setBounds(0, 0, W, H);
        this.setDepth(25);
    }

    protected int getCompositeCount() {
        return 1;
    }

    static void fault(String string) {
        fault = string;
    }

    void show(boolean bl) {
        this.setVisible(bl);
        this.setCompositesDirty(true);
        if (!bl && this.composites[0] != null) {
            this.composites[0].clearDrawables();
        }
        this.spin(bl && fault == null);
    }

    void spin(boolean bl) {
        if (bl == this.spinning) {
            return;
        }
        this.spinning = bl;
        if (bl) {
            this.timer.start();
        } else {
            this.timer.cancel();
        }
    }

    public void fireTimer(Timer timer) {
        if (!this.spinning || this.arc == null || !this.isVisible()) {
            return;
        }
        this.angle = (this.angle + STEP) % 360.0f;
        this.drawArc();
        this.triggerRepaint();
    }

    public void cancelTimer(Timer timer) {
    }

    public void disconnecting() {
        this.spin(false);
        HWGManager hWGManager = this.terminal.getHWGManager();
        this.freeComposites();
        if (this.back != null) {
            hWGManager.destroyDrawable(this.back);
            hWGManager.destroyDrawable(this.face);
            hWGManager.destroyDrawable(this.arc);
            hWGManager.destroyDrawable(this.line);
            hWGManager.destroyDrawable(this.hint);
            this.back = this.face = this.arc = null;
            this.line = this.hint = null;
        }
        super.disconnecting();
    }

    public void render(RedrawContext redrawContext) {
        if (!this.compositeDirty[0]) {
            return;
        }
        Composite composite = this.initializeDefaultComposite(redrawContext, this.depth);
        composite.clearDrawables();
        if (this.back == null) {
            this.build();
        }
        composite.addDrawable(this.back, 3);
        composite.addDrawable(this.face, 2);
        if (fault == null) {
            composite.addDrawable(this.arc, 1);
        }
        composite.addDrawable(this.line, 0);
        composite.addDrawable(this.hint, 0);
    }

    private void build() {
        HWGManager hWGManager = this.terminal.getHWGManager();
        Graphics2D graphics2D = Graphics2D.getInstance();
        if (red == null) {
            red = new SolidPaint(ACCENT);
            dim = new SolidPaint(DIM);
        }
        this.back = hWGManager.getBitmap(1, W, H);
        graphics2D.bindTarget(this.back);
        graphics2D.clear(0xFF000000);
        graphics2D.releaseTarget();
        this.back.setPosition(0, 0);
        this.face = hWGManager.getBitmap(1, RING, RING);
        float f = graphics2D.getStrokeWidth();
        int n = graphics2D.getStrokeLineJoinStyle();
        graphics2D.bindTarget(this.face);
        graphics2D.clear(0);
        graphics2D.setStrokeWidth(3.0f);
        graphics2D.setStroke(dim);
        graphics2D.strokePath(this.circle());
        graphics2D.setStrokeWidth(2.5f);
        graphics2D.setStrokeLineJoinStyle(Graphics2D.JOINSTYLE_ROUND);
        graphics2D.setStroke(RedrawContext.whitePaint);
        graphics2D.strokePath(this.phone());
        graphics2D.setStrokeWidth(f);
        graphics2D.setStrokeLineJoinStyle(n);
        graphics2D.releaseTarget();
        this.face.setPosition(CX - RING / 2, CY - RING / 2);
        this.arc = hWGManager.getBitmap(1, RING, RING);
        this.arc.setPosition(CX - RING / 2, CY - RING / 2);
        this.arcPoints = new float[(SEGMENTS + 1) * 2];
        this.arcPath = new Path(SEGMENTS + 1, this.arcPoints.length);
        byte[] byArray = new byte[SEGMENTS + 1];
        byArray[0] = Path.MOVE_TO_ABS;
        for (int i = 1; i <= SEGMENTS; ++i) {
            byArray[i] = Path.LINE_TO_ABS;
        }
        this.arcPath.append(byArray, this.arcPoints);
        this.drawArc();
        FontLoader fontLoader = this.terminal.getFontLoader();
        Font font = fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 28).getFont();
        Font font2 = fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 22).getFont();
        String string = fault == null ? "Connecting to phone...|Unlock the phone if it asks" : fault;
        int n2 = string.indexOf('|');
        this.line = this.text(hWGManager, font, n2 < 0 ? string : string.substring(0, n2), ACCENT, 270);
        this.hint = this.text(hWGManager, font2, n2 < 0 ? " " : string.substring(n2 + 1), GREY, 318);
    }

    private TextElement text(HWGManager hWGManager, Font font, String string, int n, int n2) {
        TextElement textElement = hWGManager.getTextElement(font, string, n);
        textElement.setPosition((W - textElement.getWidth()) / 2, n2 + font.getAscent());
        return textElement;
    }

    private Path circle() {
        int n = 48;
        byte[] byArray = new byte[n + 1];
        float[] fArray = new float[(n + 1) * 2];
        for (int i = 0; i <= n; ++i) {
            double d = Math.PI * 2.0 * (double)i / (double)n;
            byArray[i] = (byte)(i == 0 ? Path.MOVE_TO_ABS : Path.LINE_TO_ABS);
            fArray[i * 2] = (float)((double)(RING / 2) + (double)RADIUS * Math.cos(d));
            fArray[i * 2 + 1] = (float)((double)(RING / 2) + (double)RADIUS * Math.sin(d));
        }
        Path path = new Path(n + 1, fArray.length);
        path.append(byArray, fArray);
        return path;
    }

    private Path phone() {
        float f = RING / 2;
        byte[] byArray = new byte[]{Path.MOVE_TO_ABS, Path.LINE_TO_ABS, Path.LINE_TO_ABS, Path.LINE_TO_ABS, Path.CLOSE_PATH, Path.MOVE_TO_ABS, Path.LINE_TO_ABS};
        float[] fArray = new float[]{f - 12.0f, f - 21.0f, f + 12.0f, f - 21.0f, f + 12.0f, f + 21.0f, f - 12.0f, f + 21.0f, f - 4.0f, f + 13.0f, f + 4.0f, f + 13.0f};
        Path path = new Path(byArray.length, fArray.length);
        path.append(byArray, fArray);
        return path;
    }

    private void drawArc() {
        for (int i = 0; i <= SEGMENTS; ++i) {
            double d = Math.toRadians(this.angle - 90.0f + SWEEP * (float)i / (float)SEGMENTS);
            this.arcPoints[i * 2] = (float)((double)(RING / 2) + (double)RADIUS * Math.cos(d));
            this.arcPoints[i * 2 + 1] = (float)((double)(RING / 2) + (double)RADIUS * Math.sin(d));
        }
        this.arcPath.modify(0, SEGMENTS + 1, this.arcPoints, 0);
        Graphics2D graphics2D = Graphics2D.getInstance();
        float f = graphics2D.getStrokeWidth();
        int n = graphics2D.getStrokeCapStyle();
        graphics2D.bindTarget(this.arc);
        graphics2D.clear(0);
        graphics2D.setStrokeWidth(3.0f);
        graphics2D.setStrokeCapStyle(Graphics2D.CAPSTYLE_ROUND);
        graphics2D.setStroke(red);
        graphics2D.strokePath(this.arcPath);
        graphics2D.setStrokeWidth(f);
        graphics2D.setStrokeCapStyle(n);
        graphics2D.releaseTarget();
    }
}
