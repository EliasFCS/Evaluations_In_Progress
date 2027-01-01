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

# My Calculator

<br />

<img src="./Readme_assets/ReadmeRessource.png" alt="My Calculator — Golden Theme Interface" width="250" align="center" />

<br />
<br />

*"My Calculator — Golden Theme Interface"*
*(Java Swing Desktop Application)*

</div>

<br />
<br />

<div align="center">

## {🗂️}\ Summary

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

> **Clickable Buttons** !

</div>

<br />
<br />

<div align="center">

<h2 id="context">{📚}\ Context</h2>

</div>

<br />

> ---
>
> A clean, responsive desktop utility built to perform everyday arithmetic and scientific operations without relying on external libraries or frameworks.
>
> Designed as a lightweight standalone application, it combines a custom-painted rounded interface, multi-resolution desktop icons, and an adaptive theme switcher capable of matching the host operating system's appearance.
>
> **Consequently, I developed `My Calculator` in Java using Swing and AWT to deliver a polished, self-contained graphical calculator.**
>
> ---

<br />

<div align="center">

<img src="./Readme_assets/ReadmeRessource1.png" alt="Java Logo" width="160" align="center" />

<br />

*"Java™ Logo"*

<br />
<br />

<h2 id="guide">{📖}\ Guide</h2>

</div>

<br />

> <a href="https://dev.java/" target="_blank" rel="noopener">
>   <img src="./Readme_assets/JavaBadge.svg" alt="Java Badge" width="142" height="50" />
> </a>
>
> <br />
> <br />
>
> The application is written in **Java** using standard **Swing (`javax.swing`)** and **AWT (`java.awt`)** libraries.
> The main class **`Calculator`** extends **`JFrame`** and implements **`ActionListener`** to handle user interactions directly on the Event Dispatch Thread (**EDT**).
> Core symbolic labels (**`⌫`**, **`√`**, **`^`**), icon sizes (`16px` to `1024px`), and error states are centralized as class constants.

```java
public class Calculator extends JFrame implements ActionListener {

  private static final String ERASE_LABEL = "\u232B", SQRT_LABEL = "\u221A", POWER_LABEL = "^", ERROR_TEXT = "Error";
  private static final int[] ICON_SIZES = {16, 32, 64, 128, 256, 512, 1024};
  private static final int SYSTEM_THEME_INDEX = 1;
```

<br />
<br />
<br />

> **Theme Architecture:**
>
> * Each visual preset is modeled using a Java **`record Theme(...)`** encapsulating **12 distinct color roles** (window background, display, borders, digits, operators, utilities, clear, and equals).
> * The **`THEMES`** array defines **7 built-in color palettes** (`Golden (Default)`, `Light`, `Dark`, `Ocean`, `Emerald`, `Lavender`, `Neon`) alongside a **`System`** entry (`null` slot at index `1`) that automatically resolves to Dark or Light mode based on the operating system.

```java
  private record Theme(String name, Color background, Color displayBackground, Color displayText, Color displayBorder,
      Color digitBackground, Color digitText, Color utilityBackground, Color utilityText,
      Color clearBackground, Color operatorBackground, Color equalsBackground, Color accentText) {
    static Theme fromHex(String name, int... hex) {
      Color[] colors = Arrays.stream(hex).mapToObj(Color::new).toArray(Color[]::new);
      return new Theme(name, colors[0], colors[1], colors[2], colors[3], colors[4], colors[5],
          colors[6], colors[7], colors[8], colors[9], colors[10], colors[11]);
    }
  }
```

<br />
<br />
<br />

> **Window Initialization & Multi-Resolution Icons:**
>
> * **`main()`** schedules the GUI startup safely via **`SwingUtilities.invokeLater(Calculator::new)`**.
> * **`buildWindow()`** configures a fixed **`345 x 500`** centered frame titled **`"Golden Calculator"`**, applies the active theme, loads icons across all **7 resolutions** (`16` to `1024`), and listens for window focus events to refresh **`System`** theme detection.
> * **`applyAppIcons()`** sets both the window icon list and the OS taskbar/dock icon via **`Taskbar.getTaskbar()`** when supported.

```java
  public static void main(String[] args) { SwingUtilities.invokeLater(Calculator::new); }
  public Calculator() { buildWindow(); }

  private void buildWindow() {
    setTitle("Golden Calculator");
    setSize(345, 500);
    setLocationRelativeTo(null);
    setResizable(false);
    setDefaultCloseOperation(EXIT_ON_CLOSE);
    setContentPane(buildContentPanel());
    applyTheme();
    applyAppIcons();
    addWindowFocusListener(new WindowAdapter() {
      @Override public void windowGainedFocus(WindowEvent event) {
        if (currentThemeIndex == SYSTEM_THEME_INDEX) refreshSystemThemeAsync();
      }
    });
    setVisible(true);
  }
```

<br />
<br />
<br />

> **Custom Rounded Keypad & Layout:**
>
> * The top bar displays the **`"By: EliasFCS"`** credit label alongside a **`Theme`** dropdown button connected to a **`JPopupMenu`**.
> * The keypad arranges **20 custom-painted buttons** in a **`5 x 4`** grid (`C`, `⌫`, `√`, `^`, digits `0–9`, `/`, `*`, `-`, `+`, `%`, `=`).
> * **`createRoundedButton()`** overrides **`paintComponent()`** with anti-aliased **`Graphics2D`** rendering to draw rounded buttons (`14px` corner radius) with live hover (**`brighter()`**) and press (**`darker()`**) feedback.

```java
  private JButton createRoundedButton(String label, int fontSize) {
    JButton button = new JButton(label) {
      @Override protected void paintComponent(Graphics graphics) {
        Graphics2D g2 = (Graphics2D) graphics.create();
        g2.setRenderingHint(RenderingHints.KEY_ANTIALIASING, RenderingHints.VALUE_ANTIALIAS_ON);
        Color base = getBackground();
        g2.setColor(getModel().isPressed() ? base.darker() : getModel().isRollover() ? base.brighter() : base);
        g2.fillRoundRect(0, 0, getWidth(), getHeight(), 14, 14);
        g2.dispose();
        super.paintComponent(graphics);
      }
    };
    button.setFont(new Font("SansSerif", Font.BOLD, fontSize));
    button.setContentAreaFilled(false);
    button.setBorderPainted(false);
    button.setFocusPainted(false);
    button.setOpaque(false);
    return button;
  }
```

<br />
<br />
<br />

> **Arithmetic Engine & Error Handling:**
>
> * **`actionPerformed()`** dispatches button commands to clear (`C`), backspace (`⌫`), immediate unary square root (`√`), digit entry, binary operators (`+`, `-`, `*`, `/`, `%`, `^`), and evaluation (`=`).
> * **`calculate()`** safely guards against **division by zero**, **modulo by zero**, **negative square roots**, and **`NaN` / `Infinite`** exponentiation results, displaying **`"Error"`** and resetting state cleanly.
> * **`formatNumber()`** removes redundant trailing `.0` decimals for exact integers within `|value| < 9e18`.

```java
  private Double calculate(double left, double right, String operator) {
    return switch (operator) {
      case "+" -> left + right;
      case "-" -> left - right;
      case "*" -> left * right;
      case "/" -> right == 0 ? null : left / right;
      case "%" -> right == 0 ? null : left % right;
      case POWER_LABEL -> { double power = Math.pow(left, right); yield (Double.isNaN(power) || Double.isInfinite(power)) ? null : power; }
      default -> right;
    };
  }
```

<br />
<br />
<br />
<br />

<div align="center">

<h2 id="more-information">{🗞️}\ More Information</h2>

<em>Technical overview of core methods, OS integration, and theme presets.</em>

<br />

</div>

> ---
>
> **`SwingUtilities.invokeLater()`:** Schedules GUI creation and theme updates asynchronously onto Java's Event Dispatch Thread (**EDT**) to guarantee thread safety.
>
> **`JFrame` & `JPanel`:** Top-level desktop window and layout containers structured using `BorderLayout` (window regions) and `GridLayout(5, 4, 8, 8)` (keypad matrix).
>
> **`Graphics2D` & `RenderingHints`:** Used inside `createRoundedButton()` to paint smooth anti-aliased rounded corners and dynamic rollover/press states.
>
> **`JPopupMenu` & `JRadioButtonMenuItem`:** Implements the interactive **`Theme`** selector menu grouped via **`ButtonGroup`** so only one theme is active at a time.
>
> **`isSystemDarkMode()`:** Detects OS dark-mode preferences by querying **`AppsUseLightTheme`** in the Windows Registry (`reg query`) or **`AppleInterfaceStyle`** on macOS (`defaults read`), executed asynchronously on a background daemon thread (`system-theme-check`).
>
> **`Taskbar.getTaskbar()`:** Registers the high-resolution application icon (`icon-1024.png`) with the desktop environment's taskbar or dock when supported by the OS.
>
> **`ImageIO.read()`:** Loads PNG icon assets from either the classpath resource root (`/...`) or the local `icons/` directory.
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
> <br />
> <br />
>
> Compile the source file into bytecode:
> ```bash
> javac Calculator.java
> ```
>
> Launch the compiled application:
> ```bash
> java Calculator
> ```
>
> Or launch directly from source (JDK 16+):
> ```bash
> java Calculator.java
> ```

<br />

> [!WARNING]
> **Working Directory:** Always execute the `java` command from the **project root directory** (`A1-My_Calculator/`), so `loadIconImage()` can locate `icons/icon-*.png` on the relative filesystem path when running unpackaged.

<br />
<br />
<br />

<div align="center">

<h2 id="download">{📥}\ Download</h2>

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
> &nbsp;&nbsp;(**JDK 16 or higher** — required for `record`, `switch` expressions with `yield`, `var`, and `Taskbar` API)
>
> <br />
> <br />
>
> **Verify your Java installation in the terminal:**
> ```bash
> java -version
> javac -version
> ```
>
> **Clone the repository and run the application locally:**
> ```bash
> javac Calculator.java
> java Calculator
> ```
>
> ---

<br />
<br />
<br />

| File / Folder | Definition |
|:---:|:---|
| **`Calculator.java`** | The **core of the application** containing the Swing UI, theme engine, icon loader, and calculation logic. |
| **`icons/`** | Multi-resolution PNG application icons (`16px`, `32px`, `64px`, `128px`, `256px`, `512px`, `1024px`) for window and taskbar integration. |
| **`Readme_assets/`** | Visual assets (`Banner.svg`, badges, and screenshots) used inside `README.md`. |

<br />
<br />

```text
{🗂️}: A1-My_Calculator/
|
├── [📁]icons/
│   ├── icon-16.png
│   ├── icon-32.png
│   ├── icon-64.png
│   ├── icon-128.png
│   ├── icon-256.png
│   ├── icon-512.png
│   └── icon-1024.png
|
├── [📁]Readme_assets/
│   └── *All the assets of the "[📖]/README.md"*
|
├── [📄]/Calculator.java
└── [📖]/README.md
```

<br />
<br />

<div align="center">

```mermaid
flowchart TB
    Root((Calculator.java
    'Main Application'))
    B1_1(Java Swing & AWT 'Standard Library') --> Root
    B1_2(icons/ 'Multi-Resolution PNGs') --> Root

    style B1_1 fill:#232323,stroke:#F5F5F0,stroke-width:2px,color:#83F06A
    style B1_2 fill:#232323,stroke:#F5F5F0,stroke-width:2px,color:#83F06A
    style Root fill:#FFD700,stroke:#F5F5F0,stroke-width:2px,color:#232323
```

*"Project Composition"*

<br />
<br />

<h2 id="future">{🌌}\ Future</h2>

</div>

<br />

> ---
>
> **Beyond Basic Arithmetic: Towards a Full-Featured Desktop Calculator**
>
> The current version of **My Calculator** provides a clean, single-file Java Swing implementation with multi-theme support and core arithmetic operations. The next evolution aims to expand both usability and mathematical capabilities while keeping the interface intuitive.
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
> * **Linux Desktop Theme Detection:** Extend `isSystemDarkMode()` to inspect GNOME/GTK color-scheme settings (`gsettings`) for complete cross-platform System theme synchronization.
> <br />
>
> * **Packaged Executables & Native Installers:** Bundle `Calculator.java` and `icons/` into a runnable `.jar` and native installers (`.exe`, `.dmg`, `.deb`) using `jpackage` for one-click distribution.
> <br />
>
> **The ultimate goal is to transform this lightweight Swing utility into a versatile, cross-platform desktop calculator suite.**
>
> ---

<br />
<br />

<div align="center">

<h2 id="credits">{📌}\ Credits</h2>

</div>

<br />

<p align="center">

<a href="https://github.com/EliasFCS" target="_blank" rel="noopener">
  <img src="./Readme_assets/CreditBadge.svg" alt="EliasFCS Badge" width="450" height="54" />
</a>

</p>
