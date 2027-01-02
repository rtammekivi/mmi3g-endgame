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

public class PhoneLinkScreen extends ScreenWidget implements TimerListener {
    public static final int ID = 37;
    private static volatile boolean pictured;
    private static PhoneLinkScreen shown;
    private final PhoneLinkWait waiting = new PhoneLinkWait();
    private final Timer fadeTimer = new Timer("PhoneLinkFade", 460L, true, new TimerSyncer(this));

    public PhoneLinkScreen(AbstractScreenFactory abstractScreenFactory) {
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
        PhoneLink.screenShown(true);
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
        PhoneLink.screenShown(false);
        super.disconnecting();
    }

    static void ended() {
        pictured = false;
    }

    static void pictured(boolean bl) {
        pictured = bl;
        PhoneLinkScreen screen = shown;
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
        PhoneLink.screenKey("K T " + wheelButtonEvent.getKeyCode() + " " + wheelButtonEvent.getDirection() + " " + wheelButtonEvent.getClickCount() + PhoneLinkScreen.posted(wheelButtonEvent));
        wheelButtonEvent.consume();
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (!keyEvent.isConsumed() && PhoneLinkScreen.takes(keyEvent.getKeyCode())) {
            if (!PhoneLink.soundKey(keyEvent.getKeyCode(), true)) {
                PhoneLink.screenKey("K P " + keyEvent.getKeyCode() + " 0 0" + PhoneLinkScreen.posted(keyEvent));
            }
            if (keyEvent.getKeyCode() == PhoneLink.HOME_KEY) {
                PhoneLink.homeKey();
            }
            keyEvent.consume();
        }
    }

    public void keyReleased(KeyEvent keyEvent) {
        if (!keyEvent.isConsumed() && PhoneLinkScreen.takes(keyEvent.getKeyCode())) {
            if (!PhoneLink.soundKey(keyEvent.getKeyCode(), false)) {
                PhoneLink.screenKey("K R " + keyEvent.getKeyCode());
            }
            keyEvent.consume();
        }
    }

    public void keyMoved(JoystickEvent joystickEvent) {
        PhoneLink.screenKey("K M " + joystickEvent.getKeyCode() + " " + joystickEvent.getDirection() + " 0" + PhoneLinkScreen.posted(joystickEvent));
        joystickEvent.consume();
    }

    static void popinsChanged(Screen screen) {
        if (screen instanceof PhoneLinkScreen) {
            ((PhoneLinkScreen)screen).getDisplayController().switchToModelContext();
        }
    }

    private static String posted(KeyEvent keyEvent) {
        long l = keyEvent.getPosted();
        return l > 0L ? " " + l % 100000000L : "";
    }

    private static boolean takes(int n) {
        return n == 17 || n == 15 || n == 9 || n == 10 || n == 11 || n == 12;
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
