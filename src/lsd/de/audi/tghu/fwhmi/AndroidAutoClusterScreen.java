package de.audi.tghu.fwhmi;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.combi.CombiCursorBarElement;
import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.combi.CombiSign;
import de.audi.atip.hmi.combi.CombiTextElement;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.HMIView;
import de.audi.tghu.hmi.view.combi.CombiLabel;
import de.audi.tghu.hmi.view.combi.CombiScreen;
import de.audi.tghu.hmi.view.combi.CombiSignConverter;
import java.util.Vector;

public class AndroidAutoClusterScreen extends CombiScreen {
    public static final int ID = 190097;
    static final int SOURCE_CHOICE = 20167;
    static final int TRACK_NAME_LABEL = 20172;
    static final int LINES = 4;
    static final String[] DISPLAY_OFF = new String[]{"D", "", "Display off"};
    private static Vector items = new Vector();
    private static Vector stack = new Vector();
    private static String title;
    private static String path = null;
    private static int total = -1;
    private static int cursor;
    private static int top;
    private static boolean pending;
    private static AndroidAutoClusterScreen shown;

    public AndroidAutoClusterScreen(AbstractScreenFactory abstractScreenFactory) {
        super(ID);
        Title title = new Title();
        title.setLogicalWidgetID(9);
        title.setModelID(TRACK_NAME_LABEL);
        this.setViews(new HMIView[]{title});
        this.add(title);
        this.setLogicalWidgetID(2);
        this.setStyle(2);
        this.setScreenFactory(abstractScreenFactory);
    }

    public void connected(boolean bl) {
        super.connected(bl);
        shown = this;
        AndroidAutoLink.clusterShown(true);
        AndroidAutoLink.clusterList();
        this.paint();
    }

    private static boolean bluetooth() {
        try {
            return ((ChoiceModel)Framework.getHMIService().getModel(SOURCE_CHOICE)).getValue() == 11;
        }
        catch (Throwable throwable) {
            return false;
        }
    }

    static void refresh() {
        AndroidAutoClusterScreen screen = shown;
        if (screen != null) {
            AndroidAutoLink.clusterList();
            screen.paint();
        }
    }

    public void disconnecting() {
        if (shown == this) {
            shown = null;
        }
        AndroidAutoLink.clusterShown(false);
        super.disconnecting();
    }

    static synchronized boolean hasItems() {
        return path != null;
    }

    static synchronized void skipList() {
        items.removeAllElements();
        stack.removeAllElements();
        items.addElement(new String[]{"N", "", "Next track"});
        items.addElement(new String[]{"P", "", "Previous track"});
        items.addElement(DISPLAY_OFF);
        path = "";
        total = -1;
        cursor = 0;
        top = 0;
        pending = false;
        title = null;
    }

    static synchronized void node(String string, String string2, int n, int n2) {
        boolean bl = !string.equals(path);
        if (n == 0 || bl) {
            items.removeAllElements();
            if (!stack.isEmpty()) {
                items.addElement(new String[]{"U", "", AndroidAutoClusterScreen.sign(CombiSign.SYMBOL_FOLDER_UP) + ".."});
            }
        }
        path = string;
        total = n2;
        pending = false;
        if (string2 != null && string2.length() > 0) {
            title = string2;
        } else if (stack.isEmpty()) {
            title = null;
        }
        if (bl) {
            cursor = 0;
            top = 0;
        }
    }

    static synchronized void item(String string, String string2, String string3, int n) {
        int n2 = 0;
        if (string.equals("S")) {
            n2 = CombiSign.SYMBOL_AUDIO_ORDNER;
        } else if (string.equals("L")) {
            n2 = n == 1 ? CombiSign.SYMBOL_PLAYLIST_ORDNER : (n == 4 ? CombiSign.SYMBOL_POD_CAST_ORDNER : CombiSign.SYMBOL_AUDIO_ORDNER);
        }
        items.addElement(new String[]{string, string2, n2 > 0 ? AndroidAutoClusterScreen.sign(n2) + string3 : string3});
    }

    private static String sign(int n) {
        String string = CombiSignConverter.convertSign(n);
        return string == null || string.length() == 0 ? "" : string + " ";
    }

    static void end() {
        synchronized (AndroidAutoClusterScreen.class) {
            if (stack.isEmpty() && path != null && total <= received() && !items.contains(DISPLAY_OFF)) {
                items.addElement(DISPLAY_OFF);
            }
        }
        AndroidAutoClusterScreen screen = shown;
        if (screen != null) {
            screen.paint();
        }
    }

    static synchronized void reset() {
        items.removeAllElements();
        stack.removeAllElements();
        path = null;
        total = -1;
        cursor = 0;
        top = 0;
        pending = false;
        title = null;
    }

    private static synchronized int received() {
        return items.size() - (stack.isEmpty() ? 0 : 1) - (items.contains(DISPLAY_OFF) ? 1 : 0);
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        int n = wheelButtonEvent.getClickCount();
        if (n <= 0) {
            n = 1;
        }
        AndroidAutoLink.clusterKey("turn " + wheelButtonEvent.getKeyCode() + " " + wheelButtonEvent.getDirection() + " " + n);
        String string = null;
        synchronized (AndroidAutoClusterScreen.class) {
            cursor += wheelButtonEvent.getDirection() == 0 ? -n : n;
            if (cursor >= items.size()) {
                cursor = items.size() - 1;
            }
            if (cursor < 0) {
                cursor = 0;
            }
            if (cursor >= items.size() - 2 && total > received() && !pending && path != null) {
                pending = true;
                string = "B G " + received() + " " + path;
            }
        }
        if (string != null) {
            AndroidAutoLink.post(string);
        }
        wheelButtonEvent.consume();
        this.paint();
    }

    public void keyPressed(KeyEvent keyEvent) {
        AndroidAutoLink.clusterKey("press " + keyEvent.getKeyCode());
        String string = null;
        synchronized (AndroidAutoClusterScreen.class) {
            if (cursor < items.size()) {
                String[] stringArray = (String[])items.elementAt(cursor);
                if (stringArray[0].equals("D")) {
                    Framework.getPowerManager().displayButtonTyped();
                } else if (stringArray[0].equals("N") || stringArray[0].equals("P")) {
                    AndroidAutoLink.skip(stringArray[0].equals("N"));
                } else if (stringArray[0].equals("U")) {
                    String string2 = stack.isEmpty() ? "" : (String)stack.lastElement();
                    if (!stack.isEmpty()) {
                        stack.removeElementAt(stack.size() - 1);
                    }
                    path = null;
                    string = "B G 0 " + string2;
                } else if (stringArray[0].equals("M")) {
                    string = "B I 5 " + stringArray[1];
                } else {
                    stack.addElement(path == null ? "" : path);
                    path = null;
                    string = "B G 0 " + stringArray[1];
                }
            }
        }
        if (string != null) {
            AndroidAutoLink.post(string);
        }
        keyEvent.consume();
    }

    public void keyReleased(KeyEvent keyEvent) {
        keyEvent.consume();
    }

    public void paint() {
        CombiElementBank combiElementBank = CombiElementBank.getInstance();
        synchronized (AndroidAutoClusterScreen.class) {
            if (cursor < top) {
                top = cursor;
            }
            if (cursor >= top + LINES) {
                top = cursor - LINES + 1;
            }
            for (int i = 0; i < LINES; ++i) {
                CombiTextElement combiTextElement = combiElementBank.getTextElementAt(i + 1);
                int n = top + i;
                combiTextElement.text = n < items.size() ? ((String[])items.elementAt(n))[2] : (i == 0 && path == null ? "..." : "");
                combiTextElement.dirty = true;
            }
            CombiTextElement combiTextElement = combiElementBank.getTextElementAt(13);
            combiTextElement.text = title != null ? title : (AndroidAutoClusterScreen.bluetooth() ? "Bluetooth" : "Android Auto");
            combiTextElement.dirty = true;
            CombiCursorBarElement combiCursorBarElement = combiElementBank.getCursorBarElement();
            combiCursorBarElement.position = cursor - top;
            combiCursorBarElement.showCursor = items.size() > 0;
            combiCursorBarElement.showArrowUp = top > 0;
            combiCursorBarElement.showArrowDown = top + LINES < items.size() || total > received();
            combiCursorBarElement.dirty = true;
        }
        super.paint();
    }

    private static class Title extends CombiLabel {
        protected void updateText() {
            super.updateText();
            boolean bl = AndroidAutoClusterScreen.bluetooth();
            if (this.text == null || !bl && this.text.equals("Android Auto")) {
                this.text = "";
            }
            AndroidAutoLink.note("cluster list header '" + this.text + "'" + (bl ? " (Bluetooth)" : " (Android Auto)"));
        }
    }
}
