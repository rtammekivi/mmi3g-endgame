package de.audi.tghu.fwhmi;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.event.JoystickEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.Screen;
import de.audi.tghu.hmi.view.DisplayControllerWidget;
import de.audi.tghu.hmi.view.ScreenWidget;

public class AndroidAutoScreen extends ScreenWidget {
    public static final int ID = 37;
    private static volatile boolean pictured;
    private static AndroidAutoScreen shown;
    private final AndroidAutoWait waiting = new AndroidAutoWait();

    public AndroidAutoScreen(AbstractScreenFactory abstractScreenFactory) {
        super(ID);
        this.setScreenFactory(abstractScreenFactory);
        Video video = new Video();
        video.setMaxOpacities(new int[][]{{25, 100}});
        this.setDisplayController(video);
        this.add(this.waiting);
    }

    public void connected(boolean bl) {
        this.waiting.show(!pictured);
        super.connected(bl);
        shown = this;
        AndroidAutoLink.screenShown(true);
    }

    public void disconnecting() {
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
        public int getModelContextID() {
            FwHMI fwHMI = FwHMI.getHMIServiceImpl();
            return !pictured || fwHMI != null && !fwHMI.popins.isEmpty() ? HMIService.CONTEXT_HMI_DVD_VIDEO : HMIService.CONTEXT_DVD_VIDEO;
        }
    }
}
