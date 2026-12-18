import java.awt.*;
import java.awt.event.*;
import java.io.*;
import java.net.URL;
import java.util.*;
import java.util.List;
import java.util.concurrent.TimeUnit;
import javax.imageio.ImageIO;
import javax.swing.*;

public class Calculator extends JFrame implements ActionListener {

  private static final String ERASE_LABEL = "\u232B", SQRT_LABEL = "\u221A", POWER_LABEL = "^", ERROR_TEXT = "Error";
  private static final int[] ICON_SIZES = {16, 32, 64, 128, 256, 512, 1024};
  private static final int SYSTEM_THEME_INDEX = 1;

  private record Theme(String name, Color background, Color displayBackground, Color displayText, Color displayBorder,
      Color digitBackground, Color digitText, Color utilityBackground, Color utilityText,
      Color clearBackground, Color operatorBackground, Color equalsBackground, Color accentText) {
    static Theme fromHex(String name, int... hex) {
      Color[] colors = Arrays.stream(hex).mapToObj(Color::new).toArray(Color[]::new);
      return new Theme(name, colors[0], colors[1], colors[2], colors[3], colors[4], colors[5],
          colors[6], colors[7], colors[8], colors[9], colors[10], colors[11]);
    }
  }

  private static final Theme DARK_THEME = Theme.fromHex("Dark", 0x181A20, 0x22252E, 0xF5F7FA, 0x373C4A, 0x303440, 0xF5F7FA, 0x484E60, 0xF5F7FA, 0xB04141, 0xE68A24, 0x2E9E6B, 0xF5F7FA);
  private static final Theme LIGHT_THEME = Theme.fromHex("Light", 0xEEF1F6, 0xFFFFFF, 0x1E222A, 0xCDD4E0, 0xFFFFFF, 0x1E222A, 0xD6DCE8, 0x1E222A, 0xD9534F, 0x4285F4, 0x2E9E6B, 0xFFFFFF);
  private static final Theme[] THEMES = {
      Theme.fromHex("Golden (Default)", 0x16130E, 0x221D15, 0xFFE082, 0xB88A2E, 0x2E281E, 0xFAF0D7, 0x4A3E28, 0xFFE082, 0xA83E34, 0xB07C16, 0xCC941E, 0xFFFAEB),
      null,
      LIGHT_THEME,
      DARK_THEME,
      Theme.fromHex("Ocean", 0x0D1B2A, 0x1B263B, 0xE0E1DD, 0x415A77, 0x1B324F, 0xE0F0FF, 0x415A77, 0xE0F0FF, 0xC14953, 0x0096C7, 0x2A9D8F, 0xFFFFFF),
      Theme.fromHex("Emerald", 0x0C1C16, 0x142C23, 0xD8F3DC, 0x40916C, 0x1B4332, 0xE8F8EC, 0x2D6A4F, 0xD8F3DC, 0xB54448, 0x40916C, 0x52B788, 0xFFFFFF),
      Theme.fromHex("Lavender", 0x181226, 0x261D3A, 0xEDE6FF, 0x9469bc, 0x252b6c, 0xF3EEFF, 0xe59ded, 0xEDE6FF, 0x7b7e38, 0x583a9d, 0xf2ade5, 0xFFFFFF),
      Theme.fromHex("Neon", 0x0C0C16, 0x141424, 0x00F5D4, 0x7209B7, 0x1C1C32, 0xEBF8FF, 0x342658, 0x00F5D4, 0xF72585, 0x7209B7, 0x00BBF9, 0xFFFFFF)
  };
  private static final String[] BUTTON_LABELS = {
      "C", ERASE_LABEL, SQRT_LABEL, POWER_LABEL,
      "7", "8", "9", "/",
      "4", "5", "6", "*",
      "1", "2", "3", "-",
      "0", "%", "=", "+"
  };

  private JPanel contentPanel, topPanel, headerPanel, buttonsPanel;
  private JLabel creditLabel;
  private JButton themeButton;
  private JPopupMenu themeMenu;
  private JTextField display;
  private final List<JRadioButtonMenuItem> themeMenuItems = new ArrayList<>();
  private final List<JButton> calcButtons = new ArrayList<>();
  private int currentThemeIndex = 0;
  private boolean systemDarkMode = isSystemDarkMode();
  private double storedValue = 0;
  private String pendingOperator = "";
  private boolean startNewNumber = true;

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

  private void applyAppIcons() {
    List<Image> icons = new ArrayList<>();
    for (int size : ICON_SIZES) {
      Image image = loadIconImage("icons/icon-" + size + ".png");
      if (image != null) icons.add(image);
    }
    if (icons.isEmpty()) return;
    setIconImages(icons);
    if (Taskbar.isTaskbarSupported()) {
      Taskbar taskbar = Taskbar.getTaskbar();
      if (taskbar.isSupported(Taskbar.Feature.ICON_IMAGE)) taskbar.setIconImage(icons.get(icons.size() - 1));
    }
  }

  private Image loadIconImage(String relativePath) {
    try {
      URL resource = Calculator.class.getResource("/" + relativePath);
      if (resource != null) return ImageIO.read(resource);
      File file = new File(relativePath);
      if (file.isFile()) return ImageIO.read(file);
    } catch (IOException ignored) {}
    return null;
  }

  private JPanel buildContentPanel() {
    contentPanel = new JPanel(new BorderLayout(10, 10));
    contentPanel.setBorder(BorderFactory.createEmptyBorder(12, 12, 12, 12));
    contentPanel.add(buildDisplayPanel(), BorderLayout.NORTH);
    contentPanel.add(buildButtonsPanel(), BorderLayout.CENTER);
    return contentPanel;
  }

  private JPanel buildDisplayPanel() {
    topPanel = new JPanel(new BorderLayout(0, 8));
    headerPanel = new JPanel(new BorderLayout(8, 0));

    themeButton = createRoundedButton(getThemeButtonText(), 12);
    themeButton.setBorder(BorderFactory.createEmptyBorder(5, 10, 5, 10));
    buildThemeMenu();
    themeButton.addActionListener(event -> themeMenu.show(themeButton, Math.min(0, themeButton.getWidth() - themeMenu.getPreferredSize().width), themeButton.getHeight() + 4));

    creditLabel = new JLabel("By: EliasFCS");
    creditLabel.setFont(new Font("SansSerif", Font.ITALIC, 12));
    creditLabel.setBorder(BorderFactory.createEmptyBorder(0, 0, 0, 4));
    headerPanel.add(creditLabel, BorderLayout.WEST);
    headerPanel.add(themeButton, BorderLayout.EAST);

    display = new JTextField("0");
    display.setEditable(false);
    display.setHorizontalAlignment(JTextField.RIGHT);
    display.setFont(new Font("SansSerif", Font.BOLD, 28));
    topPanel.add(headerPanel, BorderLayout.NORTH);
    topPanel.add(display, BorderLayout.CENTER);
    return topPanel;
  }

  private JPanel buildButtonsPanel() {
    buttonsPanel = new JPanel(new GridLayout(5, 4, 8, 8));
    for (String label : BUTTON_LABELS) {
      JButton button = createRoundedButton(label, 18);
      button.addActionListener(this);
      calcButtons.add(button);
      buttonsPanel.add(button);
    }
    return buttonsPanel;
  }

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

  private void buildThemeMenu() {
    themeMenu = new JPopupMenu();
    ButtonGroup themeGroup = new ButtonGroup();
    for (int index = 0; index < THEMES.length; index++) {
      int selectedIndex = index;
      var item = new JRadioButtonMenuItem(getThemeName(index), index == currentThemeIndex);
      item.setFont(new Font("SansSerif", Font.PLAIN, 13));
      item.setOpaque(true);
      item.setBorder(BorderFactory.createEmptyBorder(6, 10, 6, 14));
      item.addActionListener(event -> selectTheme(selectedIndex));
      themeGroup.add(item);
      themeMenu.add(item);
      themeMenuItems.add(item);
    }
  }

  private void selectTheme(int themeIndex) {
    currentThemeIndex = themeIndex;
    applyTheme();
    if (currentThemeIndex == SYSTEM_THEME_INDEX) refreshSystemThemeAsync();
  }

  private void refreshSystemThemeAsync() {
    Thread checkThread = new Thread(() -> {
      boolean detectedDark = isSystemDarkMode();
      SwingUtilities.invokeLater(() -> {
        if (currentThemeIndex == SYSTEM_THEME_INDEX && detectedDark != systemDarkMode) {
          systemDarkMode = detectedDark;
          applyTheme();
        }
      });
    }, "system-theme-check");
    checkThread.setDaemon(true);
    checkThread.start();
  }

  private String getThemeName(int themeIndex) {
    return themeIndex == SYSTEM_THEME_INDEX ? "System" : THEMES[themeIndex].name();
  }

  private Theme getActiveTheme() {
    return currentThemeIndex == SYSTEM_THEME_INDEX ? (systemDarkMode ? DARK_THEME : LIGHT_THEME) : THEMES[currentThemeIndex];
  }

  private String getThemeButtonText() {
    String label = currentThemeIndex == SYSTEM_THEME_INDEX ? "System (" + (systemDarkMode ? "Dark" : "Light") + ")" : getThemeName(currentThemeIndex);
    return "Theme: " + label + " \u25BC";
  }

  private static boolean isSystemDarkMode() {
    String osName = System.getProperty("os.name", "").toLowerCase();
    try {
      if (osName.contains("win")) {
        Process process = new ProcessBuilder("reg", "query", "HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", "/v", "AppsUseLightTheme").redirectErrorStream(true).start();
        try (var reader = new BufferedReader(new InputStreamReader(process.getInputStream()))) {
          String line;
          while ((line = reader.readLine()) != null) if (line.contains("AppsUseLightTheme")) return line.trim().endsWith("0x0");
        } finally { process.waitFor(2, TimeUnit.SECONDS); }
      } else if (osName.contains("mac")) {
        Process process = new ProcessBuilder("defaults", "read", "-g", "AppleInterfaceStyle").redirectErrorStream(true).start();
        return process.waitFor(2, TimeUnit.SECONDS) && process.exitValue() == 0;
      }
    } catch (Exception ignored) {}
    return false;
  }

  private void applyTheme() {
    Theme theme = getActiveTheme();
    for (JPanel panel : new JPanel[]{contentPanel, topPanel, headerPanel, buttonsPanel}) panel.setBackground(theme.background());

    display.setBackground(theme.displayBackground());
    display.setForeground(theme.displayText());
    display.setCaretColor(theme.displayText());
    display.setBorder(BorderFactory.createCompoundBorder(BorderFactory.createLineBorder(theme.displayBorder(), 1, true), BorderFactory.createEmptyBorder(10, 12, 10, 12)));

    themeButton.setText(getThemeButtonText());
    themeButton.setBackground(theme.utilityBackground());
    themeButton.setForeground(theme.utilityText());
    creditLabel.setForeground(theme.displayText());

    themeMenu.setBackground(theme.displayBackground());
    themeMenu.setBorder(BorderFactory.createLineBorder(theme.displayBorder(), 1));
    for (int index = 0; index < themeMenuItems.size(); index++) {
      var item = themeMenuItems.get(index);
      item.setBackground(theme.displayBackground());
      item.setForeground(theme.displayText());
      item.setSelected(index == currentThemeIndex);
    }
    for (JButton button : calcButtons) applyButtonColors(button, theme);
    repaint();
  }

  private void applyButtonColors(JButton button, Theme theme) {
    Color[] colors = switch (button.getActionCommand()) {
      case "C", ERASE_LABEL -> new Color[]{theme.clearBackground(), theme.accentText()};
      case "=" -> new Color[]{theme.equalsBackground(), theme.accentText()};
      case "+", "-", "*", "/" -> new Color[]{theme.operatorBackground(), theme.accentText()};
      case SQRT_LABEL, POWER_LABEL, "%" -> new Color[]{theme.utilityBackground(), theme.utilityText()};
      default -> new Color[]{theme.digitBackground(), theme.digitText()};
    };
    button.setBackground(colors[0]);
    button.setForeground(colors[1]);
  }

  @Override
  public void actionPerformed(ActionEvent event) {
    String command = event.getActionCommand();
    switch (command) {
      case "C" -> resetCalculator("0");
      case ERASE_LABEL -> handleErase();
      case SQRT_LABEL -> handleSquareRoot();
      case "=" -> handleEquals();
      default -> { if (command.length() == 1 && Character.isDigit(command.charAt(0))) handleDigit(command); else handleOperator(command); }
    }
  }

  private void handleErase() {
    String currentText = display.getText();
    if (ERROR_TEXT.equals(currentText)) { resetCalculator("0"); return; }
    if (startNewNumber) return;
    if (currentText.length() <= 1 || (currentText.length() == 2 && currentText.startsWith("-"))) { display.setText("0"); startNewNumber = true; }
    else display.setText(currentText.substring(0, currentText.length() - 1));
  }

  private void handleSquareRoot() {
    if (ERROR_TEXT.equals(display.getText())) return;
    double value = Double.parseDouble(display.getText());
    if (value < 0) { resetCalculator(ERROR_TEXT); return; }
    double result = Math.sqrt(value);
    display.setText(formatNumber(result));
    if (pendingOperator.isEmpty()) storedValue = result;
    startNewNumber = true;
  }

  private void handleDigit(String digit) {
    display.setText(startNewNumber || ERROR_TEXT.equals(display.getText()) || "0".equals(display.getText()) ? digit : display.getText() + digit);
    startNewNumber = false;
  }

  private void handleOperator(String operator) {
    if (ERROR_TEXT.equals(display.getText())) return;
    if (!pendingOperator.isEmpty() && !startNewNumber) { if (!evaluatePending()) return; }
    else storedValue = Double.parseDouble(display.getText());
    pendingOperator = operator;
    startNewNumber = true;
  }

  private void handleEquals() {
    if (pendingOperator.isEmpty() || ERROR_TEXT.equals(display.getText()) || !evaluatePending()) return;
    pendingOperator = "";
    startNewNumber = true;
  }

  private boolean evaluatePending() {
    Double result = calculate(storedValue, Double.parseDouble(display.getText()), pendingOperator);
    if (result == null) { resetCalculator(ERROR_TEXT); return false; }
    storedValue = result;
    display.setText(formatNumber(result));
    return true;
  }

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

  private void resetCalculator(String displayText) {
    display.setText(displayText);
    storedValue = 0;
    pendingOperator = "";
    startNewNumber = true;
  }

  private String formatNumber(double value) {
    return (Math.abs(value) < 9e18 && value == (long) value) ? Long.toString((long) value) : Double.toString(value);
  }
}