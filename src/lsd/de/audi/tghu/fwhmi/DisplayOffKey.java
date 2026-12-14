package de.audi.tghu.fwhmi;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;

public class DisplayOffKey
implements TimerListener {
    static final int KEY = 9;
    static final long LONG_MS = 800L;
    private static final DisplayOffKey instance = new DisplayOffKey();
    private final Timer timer = new Timer("DisplayOffKey", LONG_MS, true, this);
    private KeyEvent pending;
    private boolean fired;

    static boolean pressed(KeyEvent keyEvent) {
        if (keyEvent.getKeyCode() != KEY) {
            return false;
        }
        synchronized (instance) {
            instance.pending = keyEvent;
            instance.fired = false;
            instance.timer.restart();
        }
        return true;
    }

    static KeyEvent released(KeyEvent keyEvent) {
        if (keyEvent.getKeyCode() != KEY) {
            return keyEvent;
        }
        synchronized (instance) {
            instance.timer.cancel();
            KeyEvent keyEvent2 = instance.pending;
            boolean bl = instance.fired;
            instance.pending = null;
            instance.fired = false;
            if (bl) {
                return null;
            }
            return keyEvent2 != null ? keyEvent2 : keyEvent;
        }
    }

    public void fireTimer(Timer timer) {
        synchronized (this) {
            if (this.pending == null) {
                return;
            }
            this.pending = null;
            this.fired = true;
        }
        Framework.getPowerManager().displayButtonTyped();
    }

    public void cancelTimer(Timer timer) {
    }
}
