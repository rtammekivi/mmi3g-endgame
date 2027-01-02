package de.audi.tghu.hmi.view;

import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;

/**
 * Title, artist and album of the playing track, centred, from a label model with one of them per line. Any other text
 * (no track) is wrapped. Fonts: title, artist, album.
 */
public class NowPlayingWidget
extends LabelWidget {
    private static final int[] TOPS = new int[]{26, 92, 138};
    private static final int WRAPPED_TOP = 70;
    private static final int WRAPPED_STEP = 44;
    private static final int TRACK_LINES = 3;
    private TextElement[] lines = null;

    public NowPlayingWidget(int n, int n2, int n3, int n4) {
        super(n, n2, n3, n4);
    }

    public void render(RedrawContext redrawContext) {
        if (!this.compositeDirty[0]) {
            return;
        }
        Composite composite = this.initializeDefaultComposite(redrawContext, this.depth);
        composite.clearDrawables();
        this.freeLines();
        if (this.text == null || this.text.length() == 0) {
            return;
        }
        String[] stringArray = this.split();
        if (stringArray != null) {
            this.lines = new TextElement[TRACK_LINES];
            int[] colors = new int[]{RedrawContext.WHITE, Theme.TEXT, Theme.TEXT_SECONDARY};
            for (int i = 0; i < TRACK_LINES; ++i) {
                this.addLine(composite, i, stringArray[i], redrawContext.getFont(i), colors[i], TOPS[i]);
            }
        } else {
            Font font = redrawContext.getFont(1);
            stringArray = this.terminal.getStringUtility().wrapText(this.text, font, this.width, this.width);
            this.lines = new TextElement[stringArray.length];
            for (int i = 0; i < stringArray.length; ++i) {
                this.addLine(composite, i, stringArray[i], font, Theme.TEXT, WRAPPED_TOP + i * WRAPPED_STEP);
            }
        }
    }

    private void addLine(Composite composite, int n, String string, Font font, int n2, int n3) {
        TextElement textElement = this.terminal.getHWGManager().getTextElement(font, string, n2);
        this.lines[n] = textElement;
        boolean bl = textElement.getWidth() > this.width;
        if (bl) {
            this.terminal.getStringUtility().abbreviateText(string, textElement, this.width);
        }
        textElement.setPosition(bl ? 0 : (this.width - textElement.getWidth()) / 2, n3 + font.getAscent());
        composite.addDrawable(textElement, 0);
    }

    private String[] split() {
        int n = this.text.indexOf('\n');
        int n2 = n < 0 ? -1 : this.text.indexOf('\n', n + 1);
        if (n2 < 0) {
            return null;
        }
        return new String[]{this.text.substring(0, n), this.text.substring(n + 1, n2), this.text.substring(n2 + 1)};
    }

    private void freeLines() {
        if (this.lines != null) {
            for (int i = 0; i < this.lines.length; ++i) {
                if (this.lines[i] != null) {
                    this.terminal.getHWGManager().destroyDrawable(this.lines[i]);
                }
            }
            this.lines = null;
        }
    }

    public void disconnecting() {
        super.disconnecting();
        this.freeLines();
    }
}
