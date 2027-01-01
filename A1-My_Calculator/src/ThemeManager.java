import java.awt.Color;
import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.util.*;
import java.util.concurrent.TimeUnit;

public final class ThemeManager {
  public static final int SYS_IDX = 1;

  public record Theme(String name, Color... c) {
    public static Theme of(String n, int... h) {
      return new Theme(n, Arrays.stream(h).mapToObj(Color::new).toArray(Color[]::new));
    }
  }

  public static final Theme[] THEMES = {
      Theme.of("Golden (Default)", 0x16130E, 0x221D15, 0xFFE082, 0xB88A2E, 0x2E281E, 0xFAF0D7, 0x4A3E28, 0xFFE082, 0xA83E34, 0xB07C16, 0xCC941E, 0xFFFAEB),
      null,
      Theme.of("Light", 0xEEF1F6, 0xFFFFFF, 0x1E222A, 0xCDD4E0, 0xFFFFFF, 0x1E222A, 0xD6DCE8, 0x1E222A, 0xD9534F, 0x4285F4, 0x2E9E6B, 0xFFFFFF),
      Theme.of("Dark", 0x181A20, 0x22252E, 0xF5F7FA, 0x373C4A, 0x303440, 0xF5F7FA, 0x484E60, 0xF5F7FA, 0xB04141, 0xE68A24, 0x2E9E6B, 0xF5F7FA),
      Theme.of("Ocean", 0x0D1B2A, 0x1B263B, 0xE0E1DD, 0x415A77, 0x1B324F, 0xE0F0FF, 0x415A77, 0xE0F0FF, 0xC14953, 0x0096C7, 0x2A9D8F, 0xFFFFFF),
      Theme.of("Emerald", 0x0C1C16, 0x142C23, 0xD8F3DC, 0x40916C, 0x1B4332, 0xE8F8EC, 0x2D6A4F, 0xD8F3DC, 0xB54448, 0x40916C, 0x52B788, 0xFFFFFF),
      Theme.of("Lavender", 0x181226, 0x261D3A, 0xEDE6FF, 0x9469bc, 0x252b6c, 0xF3EEFF, 0xe59ded, 0xEDE6FF, 0x7b7e38, 0x583a9d, 0xf2ade5, 0xFFFFFF),
      Theme.of("Neon", 0x0C0C16, 0x141424, 0x00F5D4, 0x7209B7, 0x1C1C32, 0xEBF8FF, 0x342658, 0x00F5D4, 0xF72585, 0x7209B7, 0x00BBF9, 0xFFFFFF)
  };

  private int themeIdx = 0;
  private boolean sysDark;

  public int getThemeIdx() { return themeIdx; }
  public void setThemeIdx(int idx) {
    if (idx >= 0 && idx < THEMES.length) this.themeIdx = idx;
  }
  public boolean isSysDark() { return sysDark; }
  public boolean setSysDark(boolean dark) {
    if (dark == this.sysDark) return false;
    this.sysDark = dark;
    return true;
  }

  public Theme currentTheme() {
    return THEMES[themeIdx == SYS_IDX ? (sysDark ? 3 : 2) : themeIdx];
  }

  public String currentLabel() {
    Theme t = currentTheme();
    return themeIdx == SYS_IDX ? "System (" + (sysDark ? "Dark" : "Light") + ")" : t.name();
  }

  public static boolean isSystemDarkMode() {
    String os = System.getProperty("os.name", "").toLowerCase(Locale.ROOT);
    String root = System.getenv("SystemRoot");
    if (root == null || root.isBlank()) root = "C:\\Windows";
    String[] cmd = os.contains("win")
        ? new String[]{root + "\\System32\\reg.exe", "query", "HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", "/v", "AppsUseLightTheme"}
        : os.contains("mac")
            ? new String[]{"/usr/bin/defaults", "read", "-g", "AppleInterfaceStyle"}
            : new String[]{"/usr/bin/gsettings", "get", "org.gnome.desktop.interface", "color-scheme"};
    if (!Files.isExecutable(Path.of(cmd[0]))) return false;
    Process p = null;
    try {
      p = new ProcessBuilder(cmd).redirectErrorStream(true).start();
      try (var in = p.getInputStream()) {
        if (!p.waitFor(2, TimeUnit.SECONDS) || p.exitValue() != 0) return false;
        String out = new String(in.readAllBytes(), StandardCharsets.UTF_8).trim();
        return os.contains("mac") || (os.contains("win") ? out.endsWith("0x0") : out.contains("prefer-dark"));
      }
    } catch (Exception ignored) {
      return false;
    } finally {
      if (p != null) p.destroyForcibly();
    }
  }
}