package de.audi.tghu.fwhmi;

import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.combi.CombiSign;
import de.audi.atip.hmi.combi.CombiTextElement;
import de.audi.tghu.hmi.view.combi.CombiScreen;
import de.audi.tghu.hmi.view.combi.CombiSignConverter;

public class AndroidAutoStatusScreen extends CombiScreen {
    static final int SEGMENTS = 10;
    static final int TITLE_ELEMENT = 9;
    static final int CENTER_ELEMENT = 11;
    static final int BAR_ELEMENT = 12;
    private static int filled = -1;
    private static AndroidAutoStatusScreen shown;
    private boolean bar;
    private boolean resend;

    public AndroidAutoStatusScreen(int n) {
        super(n);
    }

    public void connected(boolean bl) {
        this.bar = filled >= 0;
        this.resend = this.bar;
        if (this.bar) {
            CombiElementBank.getInstance().setReceptionBarElementAvailable(true);
        }
        super.connected(bl);
        shown = this;
        if (this.bar) {
            AndroidAutoLink.note("cluster status screen " + this.id + " with the progress bar");
            this.paint();
        }
    }

    public void disconnecting() {
        if (shown == this) {
            shown = null;
        }
        if (this.bar) {
            this.bar = false;
            CombiElementBank.getInstance().setReceptionBarElementAvailable(false);
        }
        super.disconnecting();
    }

    public static void progress(int n, int n2) {
        int n3 = n2 <= 0 ? -1 : Math.min(SEGMENTS, Math.max(0, n) * SEGMENTS / n2);
        synchronized (AndroidAutoStatusScreen.class) {
            if (n3 == filled) {
                return;
            }
            filled = n3;
        }
        AndroidAutoStatusScreen screen = shown;
        if (screen != null) {
            screen.paint();
        }
    }

    private static String text(int n) {
        StringBuffer stringBuffer = new StringBuffer();
        for (int i = 0; i < SEGMENTS; ++i) {
            stringBuffer.append(CombiSignConverter.convertSign(i < n ? CombiSign.FULL_FISHBONE : CombiSign.EMPTY_FISHBONE));
        }
        return stringBuffer.toString();
    }

    public void addDirtyCombiElements(CombiElementBank combiElementBank, boolean bl) {
        super.addDirtyCombiElements(combiElementBank, bl);
        CombiTextElement combiTextElement = combiElementBank.getTextElementAt(TITLE_ELEMENT);
        if (!this.bar) {
            if (this.resend) {
                this.resend = false;
                combiTextElement.dirty = true;
            }
            return;
        }
        String string = combiTextElement.text == null ? "" : combiTextElement.text;
        CombiTextElement combiTextElement2 = combiElementBank.getTextElementAt(CENTER_ELEMENT);
        if (this.resend || !string.equals(combiTextElement2.text)) {
            this.resend = false;
            combiTextElement2.text = string;
            combiTextElement2.dirty = true;
            AndroidAutoLink.note("cluster status screen " + this.id + " title '" + string + "' beside the progress bar");
        }
    }

    public void paint() {
        int n = filled;
        CombiElementBank combiElementBank = CombiElementBank.getInstance();
        if (n >= 0 != this.bar) {
            this.bar = n >= 0;
            this.resend = true;
            combiElementBank.setReceptionBarElementAvailable(this.bar);
            if (!this.bar) {
                combiElementBank.getTextElementAt(BAR_ELEMENT).setText("");
            }
        }
        if (this.bar) {
            combiElementBank.getTextElementAt(BAR_ELEMENT).setText(AndroidAutoStatusScreen.text(n));
        }
        super.paint();
    }
}
