package mmi3gaa.hmi;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.event.JoystickEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.KeyListener;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.view.IDisplayManager;
import de.audi.tghu.fwhmi.IRootWindowImpl;
import de.audi.tghu.fwhmi.KeyEventDistributor;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.OutputStream;
import java.lang.reflect.Field;
import java.net.InetAddress;
import java.net.ServerSocket;
import java.net.Socket;
import java.util.Vector;
import org.osgi.framework.BundleActivator;
import org.osgi.framework.BundleContext;

public class Activator implements BundleActivator, KeyListener, Runnable {
	static final String LOG = "/tmp/aa-hmi.log";
	static final String CTX_FILE = "/tmp/aa-ctx";
	static final int PORT = 37001;
	static final int TERMINAL = 0;

	private volatile boolean running;
	private KeyListener chained;
	private boolean hooked;
	private int appliedCtx = -1;
	private int savedCtx = -1;
	private final Vector clients = new Vector();
	private OutputStream log;

	public void start(BundleContext bc) throws Exception {
		running = true;
		log("start " + System.getProperty("java.version") + " " + System.getProperty("os.name"));
		Thread t = new Thread(this, "mmi3gaa-main");
		t.setDaemon(true);
		t.start();
		Thread s = new Thread(new Runnable() {
			public void run() {
				serve();
			}
		}, "mmi3gaa-socket");
		s.setDaemon(true);
		s.start();
	}

	public void stop(BundleContext bc) throws Exception {
		running = false;
		log("stop");
	}

	public void run() {
		int lastCtx = -2;
		while (running) {
			try {
				if (!hooked)
					hook();
				int cur = currentContext();
				if (cur != lastCtx) {
					log("context " + cur);
					lastCtx = cur;
				}
				pollCtxFile();
			} catch (Throwable e) {
				log("loop error " + e);
			}
			sleep(300);
		}
	}

	private void hook() throws Exception {
		Field f = IRootWindowImpl.class.getDeclaredField("keyEventDistributor");
		f.setAccessible(true);
		KeyEventDistributor d = (KeyEventDistributor) f.get(null);
		if (d == null)
			return;
		Field lf = KeyEventDistributor.class.getDeclaredField("keyLogger");
		lf.setAccessible(true);
		Object prev = lf.get(d);
		if (prev == this)
			return;
		chained = (KeyListener) prev;
		d.setKeyLogger(this);
		hooked = true;
		log("key logger installed, chained=" + prev);
	}

	private IDisplayManager displayManager() {
		HMIService s = Framework.getHMIService();
		return s == null ? null : s.getDisplayManager();
	}

	private int currentContext() {
		IDisplayManager dm = displayManager();
		return dm == null ? -1 : dm.getCurrentContextID(TERMINAL);
	}

	synchronized void switchTo(int ctx) {
		IDisplayManager dm = displayManager();
		if (dm == null) {
			log("no display manager");
			return;
		}
		if (savedCtx < 0)
			savedCtx = dm.getCurrentContextID(TERMINAL);
		log("switchContext " + ctx + " (saved " + savedCtx + ")");
		dm.switchContext(ctx, TERMINAL);
		appliedCtx = ctx;
	}

	synchronized void restore() {
		IDisplayManager dm = displayManager();
		if (dm == null || savedCtx < 0)
			return;
		log("restore context " + savedCtx);
		dm.switchContext(savedCtx, TERMINAL);
		savedCtx = -1;
		appliedCtx = -1;
	}

	private void pollCtxFile() {
		File f = new File(CTX_FILE);
		if (!f.exists()) {
			if (appliedCtx >= 0)
				restore();
			return;
		}
		String s = readSmall(f).trim();
		if (s.length() == 0)
			return;
		try {
			int ctx = Integer.parseInt(s);
			if (ctx != appliedCtx)
				switchTo(ctx);
		} catch (NumberFormatException e) {
			log("bad ctx file: " + s);
		}
	}

	private void serve() {
		ServerSocket ss = null;
		try {
			ss = new ServerSocket(PORT, 2, InetAddress.getByName("127.0.0.1"));
			log("listening on " + PORT);
		} catch (Throwable e) {
			log("socket error " + e);
			return;
		}
		while (running) {
			try {
				final Socket c = ss.accept();
				clients.addElement(c);
				log("client connected");
				Thread t = new Thread(new Runnable() {
					public void run() {
						handle(c);
					}
				}, "mmi3gaa-client");
				t.setDaemon(true);
				t.start();
			} catch (Throwable e) {
				log("accept error " + e);
				sleep(1000);
			}
		}
	}

	void handle(Socket c) {
		try {
			InputStream in = c.getInputStream();
			StringBuffer line = new StringBuffer();
			int ch;
			while ((ch = in.read()) >= 0) {
				if (ch != '\n') {
					line.append((char) ch);
					continue;
				}
				command(line.toString().trim());
				line.setLength(0);
			}
		} catch (Throwable e) {
			log("client error " + e);
		}
		clients.removeElement(c);
		try {
			c.close();
		} catch (Throwable e) {
		}
		log("client disconnected");
	}

	void command(String cmd) {
		log("cmd " + cmd);
		if (cmd.startsWith("CTX ")) {
			try {
				switchTo(Integer.parseInt(cmd.substring(4).trim()));
			} catch (NumberFormatException e) {
				log("bad CTX");
			}
		} else if (cmd.equals("RESTORE")) {
			restore();
		}
	}

	void broadcast(String msg) {
		byte[] b = (msg + "\n").getBytes();
		for (int i = clients.size() - 1; i >= 0; i--) {
			Socket c = (Socket) clients.elementAt(i);
			try {
				c.getOutputStream().write(b);
			} catch (Throwable e) {
				clients.removeElement(c);
			}
		}
	}

	public void keyPressed(KeyEvent e) {
		event("P " + e.getKeyCode());
		if (chained != null)
			chained.keyPressed(e);
	}

	public void keyReleased(KeyEvent e) {
		event("R " + e.getKeyCode());
		if (chained != null)
			chained.keyReleased(e);
	}

	public void keyTurned(WheelButtonEvent e) {
		event("T " + e.getKeyCode() + " " + e.getDirection() + " " + e.getClickCount());
		if (chained != null)
			chained.keyTurned(e);
	}

	public void keyMoved(JoystickEvent e) {
		event("M " + e.getKeyCode());
		if (chained != null)
			chained.keyMoved(e);
	}

	private void event(String s) {
		log("key " + s);
		broadcast("K " + s);
	}

	private static String readSmall(File f) {
		try {
			FileInputStream in = new FileInputStream(f);
			byte[] b = new byte[64];
			int n = in.read(b);
			in.close();
			return n > 0 ? new String(b, 0, n) : "";
		} catch (Throwable e) {
			return "";
		}
	}

	private static void sleep(long ms) {
		try {
			Thread.sleep(ms);
		} catch (InterruptedException e) {
		}
	}

	synchronized void log(String s) {
		try {
			if (log == null)
				log = new FileOutputStream(LOG, true);
			log.write((System.currentTimeMillis() + " " + s + "\n").getBytes());
			log.flush();
		} catch (Throwable e) {
		}
	}
}
