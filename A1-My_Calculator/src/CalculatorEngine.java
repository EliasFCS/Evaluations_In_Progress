public final class CalculatorEngine {
  public static final String ERASE = "\u232B";
  public static final String SQRT = "\u221A";
  public static final String POW = "^";
  public static final String ERROR = "Error";

  private double stored;
  private String op = "";
  private String displayText = "0";
  private boolean fresh = true;
  private boolean awaitingOperand;

  public String getDisplayText() {
    return displayText;
  }

  private String setDisplay(String text) {
    displayText = text;
    return text;
  }

  public String reset(String text) {
    stored = 0;
    op = "";
    fresh = true;
    awaitingOperand = false;
    return setDisplay(text);
  }

  public String handleInput(String cmd, String currentText) {
    if (currentText == null) currentText = displayText;
    if (cmd == null) return setDisplay(currentText);

    if ("C".equals(cmd)) {
      return reset("0");
    }

    if (ERASE.equals(cmd)) {
      if (ERROR.equals(currentText)) return reset("0");
      if (!fresh) {
        if (currentText.length() <= 1 || (currentText.length() == 2 && currentText.startsWith("-"))) {
          fresh = true;
          awaitingOperand = !op.isEmpty();
          return setDisplay("0");
        }
        return setDisplay(currentText.substring(0, currentText.length() - 1));
      }
      return setDisplay(currentText);
    }

    if (cmd.length() == 1 && Character.isDigit(cmd.charAt(0))) {
      boolean replace = fresh || ERROR.equals(currentText) || "0".equals(currentText);
      fresh = false;
      awaitingOperand = false;
      return setDisplay(replace ? cmd : currentText + cmd);
    }

    if (ERROR.equals(currentText)) return setDisplay(currentText);

    try {
      double val = Double.parseDouble(currentText);
      if (SQRT.equals(cmd)) {
        double r = val < 0 ? Double.NaN : Math.sqrt(val);
        if (!Double.isFinite(r)) return reset(ERROR);
        if (r == 0.0) r = 0.0;
        if (op.isEmpty()) stored = r;
        fresh = true;
        awaitingOperand = false;
        return setDisplay(format(r));
      }
      if ("=".equals(cmd)) {
        if (!op.isEmpty()) {
          String res = eval(val);
          if (!ERROR.equals(res)) {
            op = "";
            fresh = true;
            awaitingOperand = false;
          }
          return res;
        }
        return setDisplay(currentText);
      }
      boolean isBinaryOp = switch (cmd) {
        case "+", "-", "*", "/", "%", POW -> true;
        default -> false;
      };
      if (!isBinaryOp) return setDisplay(currentText);

      String nextText = currentText;
      if (!op.isEmpty()) {
        if (!awaitingOperand) {
          nextText = eval(val);
          if (ERROR.equals(nextText)) return nextText;
        }
      } else {
        stored = val;
      }
      op = cmd;
      fresh = true;
      awaitingOperand = true;
      return setDisplay(nextText);
    } catch (NumberFormatException ex) {
      return reset(ERROR);
    }
  }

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

  public static String format(double v) {
    return Math.abs(v) < 9e18 && v == (long) v ? Long.toString((long) v) : Double.toString(v);
  }
}