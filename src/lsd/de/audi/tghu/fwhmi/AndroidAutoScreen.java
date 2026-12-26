package de.audi.tghu.fwhmi;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.event.JoystickEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.TimerSyncer;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.IDisplayManager;
import de.audi.atip.hmi.view.Screen;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.hmi.view.DisplayControllerWidget;
import de.audi.tghu.hmi.view.ScreenWidget;

public class AndroidAutoScreen extends ScreenWidget implements TimerListener {
    public static final int ID = 37;
    private static volatile boolean pictured;
    private static AndroidAutoScreen shown;
    private final AndroidAutoWait waiting = new AndroidAutoWait();
    private final Timer fadeTimer = new Timer("AndroidAutoFade", 460L, true, new TimerSyncer(this));

    public AndroidAutoScreen(AbstractScreenFactory abstractScreenFactory) {
        super(ID);
        this.setScreenFactory(abstractScreenFactory);
        this.setScreenType(6);
        this.setDisplayController(new Video());
        this.add(this.waiting);
    }

    static void prewarm() {
        if (!pictured) {
            return;
        }
        FwHMI fwHMI = FwHMI.getHMIServiceImpl();
        if (fwHMI != null && fwHMI.getDisplayManager() != null) {
            IDisplayManager dm = fwHMI.getDisplayManager();
            dm.setOpacity(25, 0, 0);
            dm.switchContext(HMIService.CONTEXT_HMI_DVD_VIDEO, 0);
        }
    }

    public void connected(boolean bl) {
        this.waiting.show(!pictured);
        super.connected(bl);
        shown = this;
        this.fadeTimer.cancel();
        if (pictured) {
            ((Video)this.getDisplayController()).fadingIn = true;
            FwHMI fwHMI = FwHMI.getHMIServiceImpl();
            if (fwHMI != null && fwHMI.getDisplayManager() != null) {
                fwHMI.getDisplayManager().setOpacity(25, 0, 0);
                this.fadeTimer.start();
            }
        }
        AndroidAutoLink.screenShown(true);
    }

    public void fireTimer(Timer timer) {
        if (shown == this) {
            FwHMI fwHMI = FwHMI.getHMIServiceImpl();
            if (fwHMI != null && fwHMI.getDisplayManager() != null) {
                fwHMI.getDisplayManager().fadeToOpacity(25, 0, 100, 350);
            }
        }
    }

    public void cancelTimer(Timer timer) {
    }

    public void disconnecting() {
        this.fadeTimer.cancel();
        if (shown == this) {
            shown = null;
        }
        this.waiting.spin(false);
        AndroidAutoLink.screenShown(false);
        super.disconnecting();
    }

    static void ended() {
        pictured = false;
    }

    static void pictured(boolean bl) {
        pictured = bl;
        AndroidAutoScreen screen = shown;
        if (screen != null) {
            screen.waiting.show(!bl);
            screen.getDisplayController().switchToModelContext();
            if (bl) {
                screen.getDisplayController().setOpacity(25, 1.0f);
            }
            screen.triggerRepaint();
        }
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        AndroidAutoLink.screenKey("K T " + wheelButtonEvent.getKeyCode() + " " + wheelButtonEvent.getDirection() + " " + wheelButtonEvent.getClickCount() + AndroidAutoScreen.posted(wheelButtonEvent));
        wheelButtonEvent.consume();
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (!keyEvent.isConsumed() && AndroidAutoScreen.takes(keyEvent.getKeyCode())) {
            if (!AndroidAutoLink.soundKey(keyEvent.getKeyCode(), true)) {
                AndroidAutoLink.screenKey("K P " + keyEvent.getKeyCode() + " 0 0" + AndroidAutoScreen.posted(keyEvent));
            }
            if (keyEvent.getKeyCode() == AndroidAutoLink.HOME_KEY) {
                AndroidAutoLink.homeKey();
            }
            keyEvent.consume();
        }
    }

    public void keyReleased(KeyEvent keyEvent) {
        if (!keyEvent.isConsumed() && AndroidAutoScreen.takes(keyEvent.getKeyCode())) {
            if (!AndroidAutoLink.soundKey(keyEvent.getKeyCode(), false)) {
                AndroidAutoLink.screenKey("K R " + keyEvent.getKeyCode());
            }
            keyEvent.consume();
        }
    }

    public void keyMoved(JoystickEvent joystickEvent) {
        AndroidAutoLink.screenKey("K M " + joystickEvent.getKeyCode() + " " + joystickEvent.getDirection() + " 0" + AndroidAutoScreen.posted(joystickEvent));
        joystickEvent.consume();
    }

    static void popinsChanged(Screen screen) {
        if (screen instanceof AndroidAutoScreen) {
            ((AndroidAutoScreen)screen).getDisplayController().switchToModelContext();
        }
    }

    private static String posted(KeyEvent keyEvent) {
        long l = keyEvent.getPosted();
        return l > 0L ? " " + l % 100000000L : "";
    }

    private static boolean takes(int n) {
        return n == 17 || n == 15 || n == 9 || n == 11 || n == 12;
    }

    static class Video extends DisplayControllerWidget {
        boolean fadingIn;

        public int getModelContextID() {
            FwHMI fwHMI = FwHMI.getHMIServiceImpl();
            return !pictured || fwHMI != null && !fwHMI.popins.isEmpty() ? HMIService.CONTEXT_HMI_DVD_VIDEO : HMIService.CONTEXT_DVD_VIDEO;
        }

        public void setOpacityOnBackgroundLayers(float f, boolean bl) {
            if (this.fadingIn) {
                if (!bl && f >= 1.0f) {
                    this.fadingIn = false;
                }
                return;
            }
            super.setOpacityOnBackgroundLayers(f, bl);
        }
    }
}
