import java.awt.*;
import java.awt.image.BufferedImage;
import java.lang.foreign.*;
import java.lang.invoke.MethodHandle;
import java.nio.file.*;
import java.util.*;
import javax.imageio.ImageIO;
import javax.swing.*;
import javax.swing.border.Border;

public final class UiUtils {
  public static final String ICON = "icon.png";
  public static final Font BASE_FONT = new Font(Font.SANS_SERIF, Font.BOLD, 18);
  public static final Border DISPLAY_PAD = BorderFactory.createEmptyBorder(10, 12, 10, 12);
  private static final boolean IS_WINDOWS =
      System.getProperty("os.name", "").toLowerCase(Locale.ROOT).contains("win");

  private UiUtils() {}

  public static JButton roundedBtn(String label, Font font) {
    var b = new JButton(label) {
      @Override protected void paintComponent(Graphics g) {
        var g2 = (Graphics2D) g.create();
        g2.setRenderingHint(RenderingHints.KEY_ANTIALIASING, RenderingHints.VALUE_ANTIALIAS_ON);
        Color base = getBackground();
        if (base == null) base = Color.GRAY;
        g2.setColor(getModel().isPressed() ? base.darker() : getModel().isRollover() ? base.brighter() : base);
        g2.fillRoundRect(0, 0, getWidth(), getHeight(), 14, 14);
        g2.dispose();
        super.paintComponent(g);
      }
    };
    b.setFont(font);
    b.setContentAreaFilled(false);
    b.setBorderPainted(false);
    b.setFocusPainted(false);
    b.setOpaque(false);
    return b;
  }

  public static void applyAppIcons(JFrame frame) {
    try {
      ImageIO.setUseCache(false);
      BufferedImage src;
      try (var in = UiUtils.class.getResourceAsStream("/" + ICON)) {
        Path fallback = Path.of("src", ICON);
        src = in != null ? ImageIO.read(in) : Files.isRegularFile(fallback) ? ImageIO.read(fallback.toFile()) : null;
      }
      if (src == null) return;
      var icons = new Image[5];
      var cur = src;
      for (int i = 0, s = 256; i < 5; i++, s /= 2) {
        var img = new BufferedImage(s, s, BufferedImage.TYPE_INT_ARGB);
        var g = img.createGraphics();
        g.setRenderingHint(RenderingHints.KEY_INTERPOLATION, RenderingHints.VALUE_INTERPOLATION_BILINEAR);
        g.drawImage(cur, 0, 0, s, s, null);
        g.dispose();
        icons[i] = cur = img;
      }
      frame.setIconImages(Arrays.asList(icons));
      if (Taskbar.isTaskbarSupported() && Taskbar.getTaskbar().isSupported(Taskbar.Feature.ICON_IMAGE)) {
        Taskbar.getTaskbar().setIconImage(src);
      }
    } catch (Exception ignored) {}
  }

  /** Applies Windows DWM title bar, text, border, and caption icon theme colors when supported. */
  public static void applyTitleBarTheme(Window window, Color bg, Color fg, Color border) {
    if (!IS_WINDOWS || window == null || !window.isDisplayable()) return;
    Dwm.apply(window, bg, fg, border);
  }

  private static final class Dwm {
    private static final int DWMWA_USE_IMMERSIVE_DARK_MODE_LEGACY = 19;
    private static final int DWMWA_USE_IMMERSIVE_DARK_MODE = 20;
    private static final int DWMWA_BORDER_COLOR = 34;
    private static final int DWMWA_CAPTION_COLOR = 35;
    private static final int DWMWA_TEXT_COLOR = 36;

    private static final long PID = ProcessHandle.current().pid();
    private static final Map<Window, MemorySegment> HWNDS = new WeakHashMap<>();
    private static final MethodHandle FIND_WINDOW_EX_W;
    private static final MethodHandle GET_WINDOW_THREAD_PID;
    private static final MethodHandle IS_WINDOW;
    private static final MethodHandle DWM_SET_WINDOW_ATTRIBUTE;
    private static final boolean AVAILABLE;

    static {
      @SuppressWarnings("restricted")
      class Init {
        static boolean load() {
          MethodHandle find = null, getPid = null, isWin = null, setAttr = null;
          boolean ok = false;
          try {
            Linker linker = Linker.nativeLinker();
            SymbolLookup user32 = SymbolLookup.libraryLookup("user32", Arena.global());
            SymbolLookup dwmapi = SymbolLookup.libraryLookup("dwmapi", Arena.global());
            find = linker.downcallHandle(
                user32.find("FindWindowExW").orElseThrow(),
                FunctionDescriptor.of(ValueLayout.ADDRESS, ValueLayout.ADDRESS, ValueLayout.ADDRESS,
                    ValueLayout.ADDRESS, ValueLayout.ADDRESS));
            getPid = linker.downcallHandle(
                user32.find("GetWindowThreadProcessId").orElseThrow(),
                FunctionDescriptor.of(ValueLayout.JAVA_INT, ValueLayout.ADDRESS, ValueLayout.ADDRESS));
            isWin = linker.downcallHandle(
                user32.find("IsWindow").orElseThrow(),
                FunctionDescriptor.of(ValueLayout.JAVA_INT, ValueLayout.ADDRESS));
            setAttr = linker.downcallHandle(
                dwmapi.find("DwmSetWindowAttribute").orElseThrow(),
                FunctionDescriptor.of(ValueLayout.JAVA_INT, ValueLayout.ADDRESS, ValueLayout.JAVA_INT,
                    ValueLayout.ADDRESS, ValueLayout.JAVA_INT));
            ok = true;
          } catch (Throwable ignored) {}
          findHandle = find;
          getPidHandle = getPid;
          isWinHandle = isWin;
          setAttrHandle = setAttr;
          return ok;
        }
        static MethodHandle findHandle, getPidHandle, isWinHandle, setAttrHandle;
      }
      AVAILABLE = Init.load();
      FIND_WINDOW_EX_W = Init.findHandle;
      GET_WINDOW_THREAD_PID = Init.getPidHandle;
      IS_WINDOW = Init.isWinHandle;
      DWM_SET_WINDOW_ATTRIBUTE = Init.setAttrHandle;
    }

    static synchronized void apply(Window window, Color bg, Color fg, Color border) {
      if (!AVAILABLE) return;
      try (Arena arena = Arena.ofConfined()) {
        MemorySegment hwnd = resolveHwnd(arena, window);
        if (hwnd.equals(MemorySegment.NULL)) return;
        int darkMode = isDark(bg) ? 1 : 0;
        if (setIntAttr(arena, hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, darkMode) != 0) {
          setIntAttr(arena, hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE_LEGACY, darkMode);
        }
        setIntAttr(arena, hwnd, DWMWA_CAPTION_COLOR, toColorRef(bg));
        setIntAttr(arena, hwnd, DWMWA_TEXT_COLOR, toColorRef(fg));
        setIntAttr(arena, hwnd, DWMWA_BORDER_COLOR, toColorRef(border));
      } catch (Throwable ignored) {}
    }

    private static MemorySegment resolveHwnd(Arena arena, Window window) throws Throwable {
      MemorySegment cached = HWNDS.get(window);
      if (cached != null && (int) IS_WINDOW.invokeExact(cached) != 0) {
        return cached;
      }
      String title = window instanceof Frame f ? f.getTitle() : window instanceof Dialog d ? d.getTitle() : "";
      if (title == null || title.isEmpty()) return MemorySegment.NULL;
      MemorySegment titleSeg = toWideString(arena, title);
      MemorySegment pidOut = arena.allocate(ValueLayout.JAVA_INT);
      MemorySegment prev = MemorySegment.NULL;
      while (true) {
        MemorySegment found = (MemorySegment) FIND_WINDOW_EX_W.invokeExact(
            MemorySegment.NULL, prev, MemorySegment.NULL, titleSeg);
        if (found.equals(MemorySegment.NULL)) return MemorySegment.NULL;
        int ignoredTid = (int) GET_WINDOW_THREAD_PID.invokeExact(found, pidOut);
        if (pidOut.get(ValueLayout.JAVA_INT, 0) == PID) {
          HWNDS.put(window, found);
          return found;
        }
        prev = found;
      }
    }

    private static int setIntAttr(Arena arena, MemorySegment hwnd, int attr, int value) throws Throwable {
      MemorySegment pVal = arena.allocateFrom(ValueLayout.JAVA_INT, value);
      return (int) DWM_SET_WINDOW_ATTRIBUTE.invokeExact(hwnd, attr, pVal, Integer.BYTES);
    }

    private static MemorySegment toWideString(Arena arena, String s) {
      char[] chars = s.toCharArray();
      MemorySegment seg = arena.allocate(ValueLayout.JAVA_CHAR, chars.length + 1L);
      MemorySegment.copy(chars, 0, seg, ValueLayout.JAVA_CHAR, 0, chars.length);
      seg.set(ValueLayout.JAVA_CHAR, (long) chars.length * Character.BYTES, '\0');
      return seg;
    }

    private static int toColorRef(Color c) {
      return (c.getBlue() << 16) | (c.getGreen() << 8) | c.getRed();
    }

    private static boolean isDark(Color c) {
      double luminance = (0.2126 * c.getRed() + 0.7152 * c.getGreen() + 0.0722 * c.getBlue()) / 255.0;
      return luminance < 0.5;
    }
  }
}