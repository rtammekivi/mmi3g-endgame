package de.audi.tghu.fwhmi;

import de.audi.atip.hmi.combi.CombiCursorBarElement;
import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.combi.CombiTextElement;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.combi.CombiScreen;
import de.audi.tghu.hmi.view.combi.CombiSignConverter;

public class AndroidAutoClusterProbe extends CombiScreen {
    public static final int ID = 190094;
    static final int SIGNS = 39;
    static final int RAW = 64;
    private static int top = 1;

    public AndroidAutoClusterProbe(AbstractScreenFactory abstractScreenFactory) {
        super(ID);
        this.setLogicalWidgetID(2);
        this.setStyle(2);
        this.setScreenFactory(abstractScreenFactory);
    }

    public void connected(boolean bl) {
        super.connected(bl);
        this.paint();
    }

    private static String line(int n) {
        if (n < SIGNS) {
            return "S" + n + " [" + CombiSignConverter.convertSign(n) + "]";
        }
        int n2 = n - SIGNS;
        if (n2 < RAW) {
            return "E0" + Integer.toHexString(0x100 + n2).substring(1) + " [" + (char)(57344 + n2) + "]";
        }
        return "";
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        int n = wheelButtonEvent.getClickCount() > 0 ? wheelButtonEvent.getClickCount() : 1;
        top += wheelButtonEvent.getDirection() == 0 ? n : -n;
        if (top < 1) {
            top = 1;
        }
        if (top > SIGNS + RAW - 4) {
            top = SIGNS + RAW - 4;
        }
        AndroidAutoLink.clusterKey("probe at " + top);
        wheelButtonEvent.consume();
        this.paint();
    }

    public void keyPressed(KeyEvent keyEvent) {
        keyEvent.consume();
        AndroidAutoLink.clusterKey("probe press " + keyEvent.getKeyCode());
    }

    public void paint() {
        CombiElementBank combiElementBank = CombiElementBank.getInstance();
        for (int i = 0; i < 4; ++i) {
            CombiTextElement combiTextElement = combiElementBank.getTextElementAt(i + 1);
            combiTextElement.text = AndroidAutoClusterProbe.line(top + i);
            combiTextElement.dirty = true;
        }
        CombiTextElement combiTextElement = combiElementBank.getTextElementAt(13);
        combiTextElement.text = "Signs " + top;
        combiTextElement.dirty = true;
        CombiCursorBarElement combiCursorBarElement = combiElementBank.getCursorBarElement();
        combiCursorBarElement.position = 0;
        combiCursorBarElement.showCursor = true;
        combiCursorBarElement.showArrowUp = top > 1;
        combiCursorBarElement.showArrowDown = true;
        combiCursorBarElement.dirty = true;
        super.paint();
    }
}
