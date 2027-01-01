<p align="center">
  <img src="./Readme_assets/Banner.svg" alt="My Calculator Banner" width="100%" height="auto" />
</p>

<br />

<div align="center">

<a href="https://dev.java/" target="_blank" rel="noopener">
  <img src="./Readme_assets/JavaBadge.svg" alt="Java Badge" width="156" height="auto" />
</a>

</div>

<br />
<br />
<br />
<br />

<div align="center">

# Golden Calculator

<br />

<img src="./Readme_assets/ReadmeRessource.png" alt="Golden Calculator — Golden Theme Interface" width="250" align="center" />

*"Golden Theme Interface"*

</div>

<br />
<br />

<div align="center">

## {🗂️} Summary

<br />

<h3>
  <a href="#context" style="text-decoration: none;">
    <kbd style="font-size: 0.9em; padding: 0.3em 0.6em; font-weight: bold;">Context</kbd>
  </a>
</h3>

<br />

<h3>
  <a href="#guide" style="text-decoration: none;">
    <kbd style="font-size: 0.9em; padding: 0.3em 0.6em; font-weight: bold;">Guide</kbd>
  </a>
</h3>

<br />

<h3>
  <a href="#more-information" style="text-decoration: none;">
    <kbd style="font-size: 0.9em; padding: 0.3em 0.6em; font-weight: bold;">More Information</kbd>
  </a>
</h3>

<br />

<h3>
  <a href="#download" style="text-decoration: none;">
    <kbd style="font-size: 0.9em; padding: 0.3em 0.6em; font-weight: bold;">Download</kbd>
  </a>
</h3>

<br />

<h3>
  <a href="#future" style="text-decoration: none;">
    <kbd style="font-size: 0.9em; padding: 0.3em 0.6em; font-weight: bold;">Future</kbd>
  </a>
</h3>

<br />

<h3>
  <a href="#credits" style="text-decoration: none;">
    <kbd style="font-size: 0.9em; padding: 0.3em 0.6em; font-weight: bold;">Credits</kbd>
  </a>
</h3>

<br />
<br />

> **Clickable Buttons!**

</div>

<br />
<br />

<div align="center">

<h2 id="context">{📚} Context</h2>

</div>

<br />

> ---
>
> A clean, responsive desktop utility built to perform everyday arithmetic and scientific operations without relying on external libraries or frameworks.
>
> Designed as a lightweight standalone application, it combines a custom-painted rounded interface, a single cross-platform high-resolution icon with adaptive scaling, and a theme switcher capable of matching the host operating system's appearance on Windows, Linux, and macOS.
>
> **Consequently, I developed `Golden Calculator` in Java using Swing and AWT as a modular, self-contained graphical calculator.**
>
> ---

<br />

<div align="center">

<img src="./Readme_assets/ReadmeRessource1.png" alt="Java Logo" width="160" align="center" />

<br />

*"Java Logo"*

<br />
<br />

<h2 id="guide">{📖} Guide</h2>

</div>

<br />

> <a href="https://dev.java/" target="_blank" rel="noopener">
>   <img src="./Readme_assets/JavaBadge.svg" alt="Java Badge" width="142" height="50" />
> </a>
>
> <br />
> <br />
>
> The application is written in **Java** using standard **Swing (`javax.swing`)** and **AWT (`java.awt`)** libraries, split into focused classes inside `src/` (default package):
> * **`Main.java`** — Entry point launching the UI on the EDT via `SwingUtilities.invokeLater(CalculatorFrame::new)`.
> * **`CalculatorFrame.java`** — `JFrame` window, layout, menus, event wiring, and asynchronous OS theme refresh.
> * **`CalculatorEngine.java`** — Arithmetic state machine, constants (`ERASE`, `SQRT`, `POW`, `ERROR`), and formatting.
> * **`ThemeManager.java`** — Theme presets (`record Theme`), active selection, and OS dark-mode detection.
> * **`UiUtils.java`** — Shared fonts/padding, anti-aliased rounded buttons (`roundedBtn`), and mipmap icon loading (`applyAppIcons`).

```java
public final class Main {
  private Main() {}

  public static void main(String[] args) {
    SwingUtilities.invokeLater(CalculatorFrame::new);
  }
}
```

<br />
<br />
<br />

> **Theme Architecture:**
>
> * Each visual preset is modeled using a compact Java **`record Theme(String name, Color... c)`** inside **`ThemeManager`** storing **12 color roles** (window background, display background/text/border, digit background/text, utility background/text, clear, operator, equals, and accent text).
> * The **`THEMES`** array defines **7 built-in color palettes** (`Golden (Default)`, `Light`, `Dark`, `Ocean`, `Emerald`, `Lavender`, `Neon`) alongside a **`System`** entry (`null` slot at index `1`) that automatically resolves to `Dark` (`THEMES[3]`) or `Light` (`THEMES[2]`) based on the operating system.

```java
  public record Theme(String name, Color... c) {
    public static Theme of(String n, int... h) {
      return new Theme(n, Arrays.stream(h).mapToObj(Color::new).toArray(Color[]::new));
    }
  }
```

<br />
<br />
<br />

> **Window Initialization & Cross-Platform Icon Scaling:**
>
> * **`Main.main()`** schedules GUI startup safely via **`SwingUtilities.invokeLater(CalculatorFrame::new)`**.
> * **`CalculatorFrame()`** configures a fixed **`345 x 500`** centered frame titled **`"Golden Calculator"`**, applies the default theme, loads **`src/icon.png`** via **`UiUtils.applyAppIcons(this)`**, and runs an asynchronous daemon check (`refreshSystemThemeAsync()`) to detect OS dark mode without blocking startup.
> * **`UiUtils.applyAppIcons()`** generates crisp mipmap icons (`256px`, `128px`, `64px`, `32px`, `16px`) in memory for **`setIconImages()`** (Windows & Linux) and registers the full-resolution image via **`Taskbar.setIconImage()`** (macOS Dock & supported desktops), with a fallback to `src/icon.png` when running unpackaged.

```java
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
```

<br />
<br />
<br />

> **Custom Rounded Keypad & Layout:**
>
> * The top bar displays the **`"By: EliasFCS"`** credit label alongside a **`Theme`** dropdown button connected to a **`JPopupMenu`**.
> * The keypad arranges **20 custom-painted buttons** in a **`5 x 4`** grid (`C`, `⌫`, `√`, `^`, digits `0–9`, `/`, `*`, `-`, `+`, `%`, `=`).
> * **`UiUtils.roundedBtn()`** overrides **`paintComponent()`** with anti-aliased **`Graphics2D`** rendering to draw rounded buttons (`14px` corner radius) with live hover (**`brighter()`**) and press (**`darker()`**) feedback.

```java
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
```

<br />
<br />
<br />

> **Arithmetic Engine & Error Handling:**
>
> * **`CalculatorEngine.handleInput()`** dispatches button commands to clear (`C`), backspace (`⌫`), immediate unary square root (`√`), digit entry, binary operators (`+`, `-`, `*`, `/`, `%`, `^`), and evaluation (`=`).
> * **`eval()`** safely guards against **division by zero**, **modulo by zero**, **negative square roots**, and **`NaN` / `Infinity`** overflow across all operations via **`Double.isFinite()`**, displaying **`"Error"`** and resetting state cleanly.
> * **`format()`** removes redundant trailing `.0` decimals for exact integers within `|value| < 9e18`.

```java
  private String eval(double r) {
    double res = switch (op) {
      case "+" -> stored + r;
      case "-" -> stored - r;
      case "*" -> stored * r;
      case "/" -> r == 0 ? Double.NaN : stored / r;
      case "%" -> r == 0 ? Double.NaN : stored % r;
      case POW -> Math.pow(stored, r);
      default -> r;
    };
    if (!Double.isFinite(res)) return reset(ERROR);
    if (res == 0.0) res = 0.0;
    stored = res;
    return setDisplay(format(res));
  }
```

<br />
<br />
<br />
<br />

<div align="center">

<h2 id="more-information">{🗞️} More Information</h2>

<em>Technical overview of core methods, OS integration, and theme presets.</em>

<br />

</div>

> ---
>
> **`SwingUtilities.invokeLater()`:** Schedules GUI creation and theme updates asynchronously onto Java's Event Dispatch Thread (**EDT**) to guarantee thread safety.
>
> **`CalculatorFrame` & `JPanel`:** Top-level desktop window and layout containers structured using `BorderLayout` (window regions) and `GridLayout(5, 4, 8, 8)` (keypad matrix).
>
> **`Graphics2D` & `RenderingHints`:** Used inside `UiUtils.roundedBtn()` for smooth anti-aliased rounded buttons and inside `UiUtils.applyAppIcons()` for bilinear mipmap icon scaling.
>
> **`JPopupMenu` & `JRadioButtonMenuItem`:** Implements the interactive **`Theme`** selector menu grouped via **`ButtonGroup`** so only one theme is active at a time.
>
> **`ThemeManager.isSystemDarkMode()`:** Detects OS dark-mode preferences across **Windows** (`%SystemRoot%\System32\reg.exe`), **macOS** (`/usr/bin/defaults`), and **Linux** (`/usr/bin/gsettings`), using fixed system paths, stream cleanup, a 2-second timeout, and an `AtomicBoolean`-guarded daemon thread.
>
> **`Taskbar.getTaskbar()`:** Registers the `src/icon.png` asset with the desktop environment's dock or taskbar when supported (e.g., macOS).
>
> **`ImageIO.read()`:** Loads `icon.png` with `ImageIO.setUseCache(false)` (avoiding temporary disk cache writes) from either the classpath (`/icon.png`) or local `src/icon.png`.
>
> <br />
>
> ### Available Themes
>
> | Theme | Mode | Primary Accent | Description |
> |:---:|:---:|:---:|:---|
> | **Golden (Default)** | Dark | `#CC941E` / `#FFE082` | Warm espresso background with metallic gold highlights |
> | **System** | Adaptive | OS-dependent | Automatically switches between **Light** and **Dark** based on OS settings |
> | **Light** | Light | `#4285F4` / `#2E9E6B` | Clean high-contrast light slate palette |
> | **Dark** | Dark | `#E68A24` / `#2E9E6B` | Deep charcoal dark mode with amber operators |
> | **Ocean** | Dark | `#0096C7` / `#2A9D8F` | Deep maritime navy tones with cyan and teal accents |
> | **Emerald** | Dark | `#40916C` / `#52B788` | Rich forest green palette with mint display highlights |
> | **Lavender** | Dark | `#583A9D` / `#F2ADE5` | Deep violet backdrop paired with pastel lilac accents |
> | **Neon** | Dark | `#7209B7` / `#00BBF9` | Cyberpunk dark palette with electric cyan and magenta |
>
> <br />
>
> ### Supported Operations
>
> * **Basic Arithmetic:** Addition (`+`), Subtraction (`-`), Multiplication (`*`), Division (`/`).
> * **Extended Operations:** Modulo / Remainder (`%`), Exponentiation (`^`), Square Root (`√`).
> * **Controls:** All Clear (`C`), Backspace / Erase last digit (`⌫`), Evaluate (`=`).
>
> ---

> [!NOTE]
> **Quick Terminal Commands (Compile & Run)**:
>
> Compile all sources into `out/`:
> ```bash
> javac -d out src/*.java
> cp src/icon.png out/icon.png
> ```
>
> Launch the compiled application:
> ```bash
> java --enable-native-access=ALL-UNNAMED -cp out Main
> ```

<br />

> [!WARNING]
> **Working Directory:** Always execute commands from the **project root directory** (`A1-My_Calculator/`), so the `src/icon.png` fallback stays reachable if `out/icon.png` was not copied.

<br />
<br />
<br />

<div align="center">

<h2 id="download">{📥} Download</h2>

</div>

<br />

> ---
> #### Prerequisites:
>
> Make sure you have **installed**:
>
> <br />
>
> <a href="https://dev.java/" target="_blank" rel="noopener">
>   <img src="./Readme_assets/JavaBadge.svg" alt="Java Badge" width="142" height="50" />
> </a>
> 
> &nbsp;&nbsp;(**JDK 22 or higher** — required for `record`, `switch` expressions, `Taskbar` API, `jpackage`, and the Foreign Function & Memory API for Windows title bar theming)
>
> <br />
> <br />
>
> **Verify your Java installation in the terminal:**
> ```bash
> java -version
> javac -version
> jpackage --version
> ```
>
> **Clone the repository and run the application locally:**
> ```bash
> git clone https://github.com/EliasFCS/Evaluations_In_Progress.git
> cd Evaluations_In_Progress/A1-My_Calculator
> javac -d out src/*.java
> cp src/icon.png out/icon.png
> java --enable-native-access=ALL-UNNAMED -cp out Main
> ```
>
> **Convert the project to a standalone Windows `.exe` (PowerShell, JDK 22+):**
> ```powershell
> mkdir build\classes, build\in -Force | Out-Null
> javac --release 22 -d build\classes src\*.java
> jar --create --file build\in\Calculator.jar --main-class Main -C build\classes . -C src icon.png
> Add-Type -AssemblyName System.Drawing; $b = New-Object System.Drawing.Bitmap([System.Drawing.Image]::FromFile("$PWD\src\icon.png"), 256, 256); $m = New-Object System.IO.MemoryStream; $b.Save($m, [System.Drawing.Imaging.ImageFormat]::Png); $p = $m.ToArray(); [IO.File]::WriteAllBytes("build\icon.ico", [byte[]](0,0,1,0,1,0,0,0,0,0,1,0,32,0) + [BitConverter]::GetBytes([uint32]$p.Length) + [BitConverter]::GetBytes([uint32]22) + $p)
> jpackage --type app-image --name "Golden Calculator" --input build\in --main-jar Calculator.jar --main-class Main --icon build\icon.ico --java-options "--enable-native-access=ALL-UNNAMED" --dest build
> ```
>
> The generated standalone executable is created at `build\Golden Calculator\Golden Calculator.exe` (no external installer tools required, and `src/icon.png` is converted on the fly to `.ico` for the `.exe` launcher while keeping a single cross-platform icon in the repository).
>
> ---

<br />
<br />
<br />

| File | Definition |
|:---:|:---|
| **`Main.java`** | Application entry point launching `CalculatorFrame` on the EDT. |
| **`CalculatorFrame.java`** | Swing `JFrame`, layout, theme menu, and async OS theme watcher. |
| **`CalculatorEngine.java`** | Calculation state machine, operators, error handling, and formatting. |
| **`ThemeManager.java`** | Color palettes (`record Theme`) and cross-platform dark-mode detection. |
| **`UiUtils.java`** | Shared fonts/padding, rounded buttons, and cross-platform icon scaling. |
| **`icon.png`** | Single high-resolution PNG application icon scaled cleanly at runtime. |

<br />
<br />

```text
{🗂️}: A1-My_Calculator/
│
├── [📁] lib/
├── [📁] out/
├── [📁] Readme_assets/
│   └── *All the assets of "[📖] README.md"*
│
├── [📁] src/
│   ├── [📄] CalculatorEngine.java
│   ├── [📄] CalculatorFrame.java
│   ├── [📄] Main.java
│   ├── [📄] ThemeManager.java
│   ├── [📄] UiUtils.java
│   └── [📄] icon.png
└── [📖] README.md
```

<br />
<br />

<div align="center">

```mermaid
flowchart TB
    Main(("Main.java\n 'Entry Point'")) --> Frame["CalculatorFrame.java\nSwing UI"]
    Frame --> Engine["CalculatorEngine.java\nMath Logic"]
    Frame --> Themes["ThemeManager.java\nThemes & OS Dark Mode"]
    Frame --> Utils["UiUtils.java\nButtons & Icon"]
    Icon["src/icon.png\nApp Icon"] --> Utils

    style Main fill:#E76F00,stroke:#F5F5F0,stroke-width:2px,color:#F5F5F0
    style Frame fill:#0074BD,stroke:#F5F5F0,stroke-width:2px,color:#F5F5F0
    style Engine fill:#0074BD,stroke:#F5F5F0,stroke-width:2px,color:#F5F5F0
    style Themes fill:#0074BD,stroke:#F5F5F0,stroke-width:2px,color:#F5F5F0
    style Utils fill:#0074BD,stroke:#F5F5F0,stroke-width:2px,color:#F5F5F0
    style Icon fill:#0074BD,stroke:#F5F5F0,stroke-width:2px,color:#F5F5F0
```

*"Project Composition"*

<br />
<br />

<h2 id="future">{🌌} Future</h2>

</div>

<br />

> ---
>
> **Beyond Basic Arithmetic: Towards a Full-Featured Desktop Calculator**
>
> The current version of **Golden Calculator** provides a modular Java Swing implementation with multi-theme support and core arithmetic operations. The next evolution aims to expand both usability and mathematical capabilities while keeping the interface intuitive.
>
> Planned improvements include:
>
> * **Decimal & Keyboard Input Support:** Add a dedicated decimal point (`.`) button, sign toggle (`+/-`), and full `KeyListener` / key-binding support for seamless typing from a physical keyboard.
> <br />
>
> * **Expression Preview & Calculation History:** Introduce a secondary display line showing the active equation alongside a collapsible history drawer to review or reuse past results.
> <br />
>
> * **Scientific Mode Toggle:** Expand the keypad optionally with trigonometric functions (`sin`, `cos`, `tan`), logarithms (`log`, `ln`), constants (`π`, `e`), and parentheses support.
> <br />
>
> * **Native Platform Installers:** Add automated packaging scripts for one-click `.msi`, `.dmg`, and `.deb` / `.rpm` distribution via `jpackage`.
> <br />
>
> **The ultimate goal is to transform this lightweight Swing utility into a versatile, cross-platform desktop calculator suite.**
>
> ---

<br />
<br />

<div align="center">

<h2 id="credits">{📌} Credits</h2>

</div>

<br />

<p align="center">

<a href="https://github.com/EliasFCS" target="_blank" rel="noopener">
  <img src="./Readme_assets/CreditBadge.svg" alt="EliasFCS Badge" width="450" height="54" />
</a>

</p>