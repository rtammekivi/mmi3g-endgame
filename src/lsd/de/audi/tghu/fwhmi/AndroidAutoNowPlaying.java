package de.audi.tghu.fwhmi;

import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.combi.CombiSign;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.combi.CombiScreen;
import de.audi.tghu.hmi.view.combi.CombiSignConverter;

public class AndroidAutoNowPlaying extends CombiScreen {
    public static final int ID = 190095;
    static final int SEGMENTS = 10;
    private static String song = "";
    private static String artist = "";
    private static int state;
    private static int seconds;
    private static int duration;
    private static AndroidAutoNowPlaying shown;

    public AndroidAutoNowPlaying(AbstractScreenFactory abstractScreenFactory) {
        super(ID);
        this.setLogicalWidgetID(3);
        this.setStyle(0);
        this.setScreenFactory(abstractScreenFactory);
    }

    public void connected(boolean bl) {
        CombiElementBank.getInstance().setReceptionBarElementAvailable(true);
        super.connected(bl);
        shown = this;
        this.paint();
    }

    public void disconnecting() {
        if (shown == this) {
            shown = null;
        }
        CombiElementBank.getInstance().setReceptionBarElementAvailable(false);
        super.disconnecting();
    }

    static void status(int n, int n2) {
        synchronized (AndroidAutoNowPlaying.class) {
            state = n;
            seconds = n2;
        }
        AndroidAutoNowPlaying.repaint();
    }

    static void metadata(String string, String string2, int n) {
        synchronized (AndroidAutoNowPlaying.class) {
            song = string;
            artist = string2;
            duration = n;
        }
        AndroidAutoNowPlaying.repaint();
    }

    static synchronized String song() {
        return song;
    }

    static synchronized void reset() {
        song = "";
        artist = "";
        state = 0;
        seconds = 0;
        duration = 0;
    }

    private static void repaint() {
        AndroidAutoNowPlaying screen = shown;
        if (screen != null) {
            screen.paint();
        }
    }

    private static String bar() {
        if (duration <= 0) {
            return "";
        }
        int n = seconds * SEGMENTS / duration;
        if (n > SEGMENTS) {
            n = SEGMENTS;
        }
        StringBuffer stringBuffer = new StringBuffer();
        for (int i = 0; i < SEGMENTS; ++i) {
            stringBuffer.append(CombiSignConverter.convertSign(i < n ? CombiSign.FULL_FISHBONE : CombiSign.EMPTY_FISHBONE));
        }
        return stringBuffer.toString();
    }

    private static void set(CombiElementBank combiElementBank, int n, String string) {
        combiElementBank.getTextElementAt(n).setText(string);
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        wheelButtonEvent.consume();
        AndroidAutoLink.clusterKey("now playing turn " + wheelButtonEvent.getDirection());
        AndroidAutoLink.openClusterList();
    }

    public void keyPressed(KeyEvent keyEvent) {
        keyEvent.consume();
        AndroidAutoLink.clusterKey("now playing press " + keyEvent.getKeyCode());
        AndroidAutoLink.openClusterList();
    }

    public void keyReleased(KeyEvent keyEvent) {
        keyEvent.consume();
    }

    public void paint() {
        CombiElementBank combiElementBank = CombiElementBank.getInstance();
        synchronized (AndroidAutoNowPlaying.class) {
            String string = song.length() > 0 ? song : "Android Auto";
            if (state == 3) {
                string = CombiSignConverter.convertSign(CombiSign.SYMBOL_AUDIO_MUTE) + " " + string;
            }
            AndroidAutoNowPlaying.set(combiElementBank, 9, string);
            AndroidAutoNowPlaying.set(combiElementBank, 11, string);
            AndroidAutoNowPlaying.set(combiElementBank, 13, artist);
            AndroidAutoNowPlaying.set(combiElementBank, 12, AndroidAutoNowPlaying.bar());
        }
        super.paint();
    }
}
