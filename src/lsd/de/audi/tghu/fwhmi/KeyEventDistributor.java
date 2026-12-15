/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.fwhmi;

import de.audi.atip.hmi.IRootWindow;
import de.audi.atip.hmi.event.JoystickEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.KeyListener;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.tghu.fwhmi.FwHMI;
import de.audi.tghu.fwhmi.IRootWindowImpl;
import de.audi.tghu.fwhmi.KbdHandlerDSI;
import de.audi.tghu.fwhmi.LogManager;
import java.util.Enumeration;
import java.util.Vector;

public class KeyEventDistributor
implements KeyListener {
    private Vector hardkeyListeners;
    private KeyListener keyLogger;
    private IRootWindowImpl rootWindow;
    private IRootWindow rootWindowCombi;
    private KeyEvent heldPress;
    private static KeyEventDistributor instance;

    public KeyEventDistributor(Vector vector, IRootWindowImpl iRootWindowImpl) {
        this.hardkeyListeners = vector;
        this.rootWindow = iRootWindowImpl;
        AndroidAutoLink.start();
        instance = this;
    }

    static void hardkey(int n) {
        KeyEventDistributor keyEventDistributor = instance;
        if (keyEventDistributor == null) {
            return;
        }
        Vector vector = keyEventDistributor.hardkeyListeners;
        if (vector == null) {
            return;
        }
        KeyEvent keyEvent = new KeyEvent(keyEventDistributor.rootWindow, KeyEvent.KEY_PRESSED, n);
        KeyEvent keyEvent2 = new KeyEvent(keyEventDistributor.rootWindow, KeyEvent.KEY_RELEASED, n);
        Enumeration enumeration = vector.elements();
        while (enumeration.hasMoreElements()) {
            ((KeyListener)enumeration.nextElement()).keyPressed(keyEvent);
        }
        enumeration = vector.elements();
        while (enumeration.hasMoreElements()) {
            ((KeyListener)enumeration.nextElement()).keyReleased(keyEvent2);
        }
    }

    public void setKeyLogger(KeyListener keyListener) {
        this.keyLogger = keyListener;
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        FwHMI.logATIPEvent.log(10000000, 2032333, (Object)wheelButtonEvent);
        if (this.keyLogger != null) {
            this.keyLogger.keyTurned(wheelButtonEvent);
        }
        int n = wheelButtonEvent.getKeyCode();
        if (LogManager.logDebug) {
            System.out.println("LOG: Event = WheelButtonEvent, key = " + KbdHandlerDSI.keyCodeToAudiText(wheelButtonEvent.getKeyCode()) + ", " + wheelButtonEvent);
        }
        if (n == 16) {
            if (this.hardkeyListeners != null) {
                Enumeration enumeration = this.hardkeyListeners.elements();
                while (enumeration.hasMoreElements()) {
                    FwHMI.logATIPEvent.log(10000000, 2032334);
                    ((KeyListener)enumeration.nextElement()).keyTurned(wheelButtonEvent);
                }
            }
        } else if (n == 20) {
            if (this.rootWindowCombi == null) {
                this.rootWindowCombi = IRootWindowImpl.getInstance(1);
            }
            if (this.rootWindowCombi != null) {
                FwHMI.logATIPEvent.log(10000000, 2032335);
                if (this.rootWindowCombi.getCurrentScreen() != null) {
                    this.rootWindowCombi.getCurrentScreen().keyTurned(wheelButtonEvent);
                }
            }
        } else if (this.rootWindow.getCurrentScreen() != null) {
            FwHMI.logATIPEvent.log(10000000, 2032336);
            this.rootWindow.getCurrentScreen().keyTurned(wheelButtonEvent);
        }
    }

    public void keyPressed(KeyEvent keyEvent) {
        FwHMI.logATIPEvent.log(10000000, 2032337, (Object)keyEvent);
        if (this.keyLogger != null) {
            this.keyLogger.keyPressed(keyEvent);
        }
        if (DisplayOffKey.pressed(keyEvent)) {
            return;
        }
        this.dispatchPressed(keyEvent);
    }

    private void dispatchPressed(KeyEvent keyEvent) {
        if (AndroidAutoLink.pressed(keyEvent.getKeyCode(), true)) {
            this.heldPress = keyEvent;
            return;
        }
        this.dispatchStock(keyEvent);
    }

    private void dispatchStock(KeyEvent keyEvent) {
        int n = keyEvent.getKeyCode();
        if (LogManager.logDebug) {
            System.out.println("LOG: Event = KeyPressed, key = " + KbdHandlerDSI.keyCodeToAudiText(keyEvent.getKeyCode()));
        }
        boolean bl = false;
        if (n == 17 && KbdHandlerDSI.sdsService != null) {
            bl = KbdHandlerDSI.sdsService.startDDSPress();
        }
        if (this.isAppChangeHardkey(n) && FwHMI.popupRemoved() && FwHMI.popupVisible(0)) {
            FwHMI.logATIPEvent.log(10000000, 2032338);
            return;
        }
        if (this.isAppChangeHardkey(n) || this.isSoftkey(n) || n == 15 || n == 36) {
            FwHMI.removeAllPopins();
        }
        if (n == 15 && this.rootWindow.getCurrentScreen() != null) {
            FwHMI.logATIPEvent.log(10000000, 2032339);
            this.rootWindow.getCurrentScreen().keyPressed(keyEvent);
        }
        if (this.isHardkey(n) || n == 15 && !keyEvent.isConsumed()) {
            if (this.hardkeyListeners != null) {
                Enumeration enumeration = this.hardkeyListeners.elements();
                while (enumeration.hasMoreElements()) {
                    FwHMI.logATIPEvent.log(10000000, 2032340);
                    ((KeyListener)enumeration.nextElement()).keyPressed(keyEvent);
                }
            }
        } else if (this.isCombiOnlyKey(n)) {
            if (this.rootWindowCombi == null) {
                this.rootWindowCombi = IRootWindowImpl.getInstance(1);
            }
            if (this.rootWindowCombi != null) {
                FwHMI.logATIPEvent.log(10000000, 2032341);
                if (this.rootWindowCombi.getCurrentScreen() != null) {
                    this.rootWindowCombi.getCurrentScreen().keyPressed(keyEvent);
                }
            }
        } else if (this.rootWindow.getCurrentScreen() != null) {
            FwHMI.logATIPEvent.log(10000000, 2032339);
            FwHMI.getHMIServiceImpl().logTimestamp("KeyEventDistributor.keyPressed: sending KeyEvent to current screen");
            this.rootWindow.getCurrentScreen().keyPressed(keyEvent);
        }
        if (bl) {
            KbdHandlerDSI.sdsService.endDDSPress();
        }
    }

    public void keyReleased(KeyEvent keyEvent) {
        FwHMI.logATIPEvent.log(10000000, 2032342, (Object)keyEvent);
        if (this.keyLogger != null) {
            this.keyLogger.keyReleased(keyEvent);
        }
        KeyEvent keyEvent2 = DisplayOffKey.released(keyEvent);
        if (keyEvent2 == null) {
            return;
        }
        if (keyEvent2 != keyEvent) {
            this.dispatchPressed(keyEvent2);
        }
        if (AndroidAutoLink.pressed(keyEvent.getKeyCode(), false)) {
            return;
        }
        KeyEvent keyEvent3 = this.heldPress;
        if (AndroidAutoLink.stockPress(keyEvent.getKeyCode()) && keyEvent3 != null && keyEvent3.getKeyCode() == keyEvent.getKeyCode()) {
            this.heldPress = null;
            this.dispatchStock(keyEvent3);
        }
        int n = keyEvent.getKeyCode();
        if (LogManager.logDebug) {
            System.out.println("LOG: Event = KeyReleased, key = " + KbdHandlerDSI.keyCodeToAudiText(n));
        }
        if (n == 15 && this.rootWindow.getCurrentScreen() != null) {
            FwHMI.logATIPEvent.log(10000000, 2032343);
            this.rootWindow.getCurrentScreen().keyReleased(keyEvent);
        }
        if (this.isHardkey(n) || n == 15 && !keyEvent.isConsumed()) {
            if (this.hardkeyListeners != null) {
                Enumeration enumeration = this.hardkeyListeners.elements();
                while (enumeration.hasMoreElements()) {
                    FwHMI.logATIPEvent.log(10000000, 2032344);
                    ((KeyListener)enumeration.nextElement()).keyReleased(keyEvent);
                }
            }
        } else if (this.isCombiOnlyKey(n)) {
            if (this.rootWindowCombi == null) {
                this.rootWindowCombi = IRootWindowImpl.getInstance(1);
            }
            if (this.rootWindowCombi != null) {
                FwHMI.logATIPEvent.log(10000000, 2032345);
                if (this.rootWindowCombi.getCurrentScreen() != null) {
                    this.rootWindowCombi.getCurrentScreen().keyReleased(keyEvent);
                }
            }
        } else if (this.rootWindow.getCurrentScreen() != null) {
            FwHMI.logATIPEvent.log(10000000, 2032343);
            this.rootWindow.getCurrentScreen().keyReleased(keyEvent);
        }
    }

    public void keyMoved(JoystickEvent joystickEvent) {
        FwHMI.logATIPEvent.log(10000000, 2032346, (Object)joystickEvent);
        if (this.keyLogger != null) {
            this.keyLogger.keyMoved(joystickEvent);
        }
        if (LogManager.logDebug) {
            System.out.println("LOG: Event = KeyMoved, key = " + KbdHandlerDSI.keyCodeToAudiText(joystickEvent.getKeyCode()));
        }
        if (this.rootWindow.getCurrentScreen() != null) {
            FwHMI.logATIPEvent.log(10000000, 2032347);
            this.rootWindow.getCurrentScreen().keyMoved(joystickEvent);
        }
    }

    private boolean isAppChangeHardkey(int n) {
        if (n == 1 || n == 2 || n == 3 || n == 4 || n == 5 || n == 6 || n == 7 || n == 8) {
            return true;
        }
        return false;
    }

    private boolean isHardkey(int n) {
        if (n == 1 || n == 2 || n == 3 || n == 4 || n == 5 || n == 6 || n == 7 || n == 8 || n == 24 || n == 25 || n == 27 || n == 36 || n == 18 || n == 23 || n == 28 || n == 19 || n == 43 || n == 21 || n == 13 || n == 14 || n == 16) {
            return true;
        }
        return false;
    }

    private boolean isSoftkey(int n) {
        if (n == 9 || n == 11 || n == 12 || n == 10) {
            return true;
        }
        return false;
    }

    private boolean isCombiOnlyKey(int n) {
        if (n == 20 || n == 19) {
            return true;
        }
        return false;
    }
}

