import java.awt.*;
import java.awt.event.*;
import java.util.concurrent.atomic.AtomicBoolean;
import javax.swing.*;

public final class CalculatorFrame extends JFrame implements ActionListener {
  private static final long serialVersionUID = 1L;
  private static final String[] KEYS = {
      "C", CalculatorEngine.ERASE, CalculatorEngine.SQRT, CalculatorEngine.POW,
      "7", "8", "9", "/",
      "4", "5", "6", "*",
      "1", "2", "3", "-",
      "0", "%", "=", "+"
  };

  private final CalculatorEngine engine = new CalculatorEngine();
  private final ThemeManager themes = new ThemeManager();
  private final AtomicBoolean themeCheckBusy = new AtomicBoolean();

  private final JPanel[] panels = {
      new JPanel(new BorderLayout(10, 10)),
      new JPanel(new BorderLayout(0, 8)),
      new JPanel(new BorderLayout(8, 0)),
      new JPanel(new GridLayout(5, 4, 8, 8))
  };
  private final JLabel credit = new JLabel("By: EliasFCS");
  private final JButton themeBtn = UiUtils.roundedBtn("", UiUtils.BASE_FONT.deriveFont(12f));
  private final JPopupMenu themeMenu = new JPopupMenu();
  private final JTextField display = new JTextField("0");
  private final JButton[] buttons = new JButton[KEYS.length];

  public CalculatorFrame() {
    setTitle("Golden Calculator");
    setSize(345, 500);
    setLocationRelativeTo(null);
    setResizable(false);
    setDefaultCloseOperation(EXIT_ON_CLOSE);

    themeBtn.setBorder(BorderFactory.createEmptyBorder(5, 10, 5, 10));
    themeBtn.addActionListener(e -> themeMenu.show(
        themeBtn,
        Math.min(0, themeBtn.getWidth() - themeMenu.getPreferredSize().width),
        themeBtn.getHeight() + 4
    ));

    var group = new ButtonGroup();
    var menuFont = UiUtils.BASE_FONT.deriveFont(Font.PLAIN, 13f);
    for (int i = 0; i < ThemeManager.THEMES.length; i++) {
      int idx = i;
      String label = i == ThemeManager.SYS_IDX ? "System" : ThemeManager.THEMES[i].name();
      var item = new JRadioButtonMenuItem(label, i == themes.getThemeIdx());
      item.setFont(menuFont);
      item.setOpaque(true);
      item.setBorder(BorderFactory.createEmptyBorder(6, 10, 6, 14));
      item.addActionListener(e -> {
        themes.setThemeIdx(idx);
        applyTheme();
        if (idx == ThemeManager.SYS_IDX) refreshSystemThemeAsync();
      });
      group.add(item);
      themeMenu.add(item);
    }

    credit.setFont(UiUtils.BASE_FONT.deriveFont(Font.ITALIC, 12f));
    credit.setBorder(BorderFactory.createEmptyBorder(0, 0, 0, 4));
    display.setEditable(false);
    display.setHorizontalAlignment(JTextField.RIGHT);
    display.setFont(UiUtils.BASE_FONT.deriveFont(28f));

    for (int i = 0; i < KEYS.length; i++) {
      var b = UiUtils.roundedBtn(KEYS[i], UiUtils.BASE_FONT);
      b.addActionListener(this);
      buttons[i] = b;
      panels[3].add(b);
    }

    panels[2].add(credit, BorderLayout.WEST);
    panels[2].add(themeBtn, BorderLayout.EAST);
    panels[1].add(panels[2], BorderLayout.NORTH);
    panels[1].add(display, BorderLayout.CENTER);
    panels[0].setBorder(BorderFactory.createEmptyBorder(12, 12, 12, 12));
    panels[0].add(panels[1], BorderLayout.NORTH);
    panels[0].add(panels[3], BorderLayout.CENTER);
    setContentPane(panels[0]);

    UiUtils.applyAppIcons(this);
    addNotify();
    applyTheme();
    addWindowFocusListener(new WindowAdapter() {
      @Override public void windowGainedFocus(WindowEvent e) {
        if (themes.getThemeIdx() == ThemeManager.SYS_IDX) refreshSystemThemeAsync();
      }
    });
    setVisible(true);
    refreshSystemThemeAsync();
  }

  private void refreshSystemThemeAsync() {
    if (!themeCheckBusy.compareAndSet(false, true)) return;
    var t = new Thread(() -> {
      try {
        boolean dark = ThemeManager.isSystemDarkMode();
        SwingUtilities.invokeLater(() -> {
          if (themes.setSysDark(dark) && themes.getThemeIdx() == ThemeManager.SYS_IDX) {
            applyTheme();
          }
        });
      } finally {
        themeCheckBusy.set(false);
      }
    }, "system-theme-check");
    t.setDaemon(true);
    t.start();
  }

  private void applyTheme() {
    ThemeManager.Theme t = themes.currentTheme();
    for (var p : panels) p.setBackground(t.c()[0]);
    display.setBackground(t.c()[1]);
    display.setForeground(t.c()[2]);
    display.setCaretColor(t.c()[2]);
    display.setBorder(BorderFactory.createCompoundBorder(BorderFactory.createLineBorder(t.c()[3], 1, true), UiUtils.DISPLAY_PAD));
    themeBtn.setText("Theme: " + themes.currentLabel() + " \u25BC");
    themeBtn.setBackground(t.c()[6]);
    themeBtn.setForeground(t.c()[7]);
    credit.setForeground(t.c()[2]);
    themeMenu.setBackground(t.c()[1]);
    themeMenu.setBorder(BorderFactory.createLineBorder(t.c()[3], 1));
    for (var c : themeMenu.getComponents()) {
      c.setBackground(t.c()[1]);
      c.setForeground(t.c()[2]);
    }
    for (var b : buttons) {
      int i = switch (b.getActionCommand()) {
        case "C", CalculatorEngine.ERASE -> 8;
        case "=" -> 10;
        case "+", "-", "*", "/" -> 9;
        case CalculatorEngine.SQRT, CalculatorEngine.POW, "%" -> 6;
        default -> 4;
      };
      b.setBackground(t.c()[i]);
      b.setForeground(t.c()[i < 8 ? i + 1 : 11]);
    }
    UiUtils.applyTitleBarTheme(this, t.c()[0], t.c()[2], t.c()[3]);
    repaint();
  }

  @Override
  public void actionPerformed(ActionEvent e) {
    display.setText(engine.handleInput(e.getActionCommand(), display.getText()));
  }
}