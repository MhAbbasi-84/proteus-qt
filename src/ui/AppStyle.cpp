#include "AppStyle.h"

namespace UI {

QString appStyleSheet()
{
    // پالت رنگی روشن و کلاسیک، به‌سبک محیط‌های CAD ویندوزی مثل Proteus:
    // نوار ابزار/منو خاکستری روشن، انتخاب‌ها آبی، بدون تم تیره.
    return QStringLiteral(R"(
QWidget {
    font-family: "Segoe UI", "Tahoma", sans-serif;
    font-size: 9.5pt;
    color: #1f1f1f;
}

QMainWindow, QDialog {
    background: #ece9d8;
}

/* --- منوبار --- */
QMenuBar {
    background: #f4f3ee;
    border-bottom: 1px solid #c9c6ba;
    padding: 2px;
}
QMenuBar::item {
    background: transparent;
    padding: 4px 10px;
    border-radius: 3px;
}
QMenuBar::item:selected {
    background: #cfe4fb;
    border: 1px solid #90c8f7;
}
QMenu {
    background: #fdfdfb;
    border: 1px solid #b9b6a8;
}
QMenu::item {
    padding: 5px 24px 5px 12px;
}
QMenu::item:selected {
    background: #cfe4fb;
}

/* --- نوارهای ابزار --- */
QToolBar {
    background: #ece9d8;
    border: none;
    padding: 3px;
    spacing: 2px;
}
QToolBar[orientation="2"] {
    /* نوار ابزار عمودی سمت چپ (ابزارهای ترسیم) */
    background: #dfdbc7;
}
QToolBar QToolButton {
    background: transparent;
    border: 1px solid transparent;
    border-radius: 3px;
    padding: 4px;
    min-width: 22px;
}
QToolBar QToolButton:hover {
    background: #e3f0fd;
    border: 1px solid #8fc0ee;
}
QToolBar QToolButton:pressed, QToolBar QToolButton:checked {
    background: #bcdcf7;
    border: 1px solid #4a90d9;
}
QToolBar::separator {
    background: #bdb9a8;
    width: 1px;
    margin: 3px 5px;
}
QToolBar QComboBox {
    background: white;
    border: 1px solid #b9b6a8;
    border-radius: 2px;
    padding: 2px 6px;
    min-width: 110px;
}

/* --- تب برگه شماتیک --- */
QTabBar::tab {
    background: #ded9c4;
    border: 1px solid #b9b6a8;
    border-bottom: none;
    padding: 5px 14px;
    margin-right: 2px;
}
QTabBar::tab:selected {
    background: #f6f4ec;
    border-bottom: 2px solid #2255cc;
}

/* --- دکمه‌ها --- */
QPushButton {
    background: #f6f4ec;
    border: 1px solid #b9b6a8;
    border-radius: 4px;
    padding: 6px 14px;
}
QPushButton:hover {
    border-color: #4a90d9;
}
QPushButton:pressed {
    background: #dbe9fb;
}
QPushButton:disabled {
    color: #a9a690;
    background: #ece9dc;
}
QPushButton#primaryButton {
    background: #2f6fd6;
    color: white;
    border: 1px solid #1e4fa0;
    font-weight: bold;
}
QPushButton#primaryButton:hover {
    background: #2a5fc0;
}
QPushButton#primaryButton:disabled {
    background: #a9c2ec;
    color: #eef3fc;
    border-color: #a9c2ec;
}

QToolButton#modeButton {
    background: #f6f4ec;
    border: 1px solid #b9b6a8;
    border-radius: 3px;
    font-weight: bold;
    padding: 3px 8px;
}
QToolButton#modeButton:checked {
    background: #2f6fd6;
    color: white;
    border-color: #1e4fa0;
}

/* --- رادیو باتن و چک‌باکس (بدون این استایل صریح، indicator آن‌ها
   بعد از اعمال QSS سراسری روی برنامه عملاً نامرئی/غیرقابل تشخیص
   می‌شود؛ به همین دلیل این بخش حیاتی است) --- */
QRadioButton, QCheckBox {
    spacing: 6px;
    background: transparent;
}
QRadioButton::indicator, QCheckBox::indicator {
    width: 15px;
    height: 15px;
    border: 1.5px solid #8a8875;
    background: white;
}
QRadioButton::indicator {
    border-radius: 8px;
}
QCheckBox::indicator {
    border-radius: 3px;
}
QRadioButton::indicator:hover, QCheckBox::indicator:hover {
    border-color: #2f6fd6;
}
QRadioButton::indicator:checked {
    background: qradialgradient(cx:0.5, cy:0.5, radius:0.5,
                                 stop:0 #2f6fd6, stop:0.55 #2f6fd6, stop:0.65 white, stop:1 white);
    border-color: #1e4fa0;
}
QCheckBox::indicator:checked {
    background: #2f6fd6;
    border-color: #1e4fa0;
}
QRadioButton::indicator:disabled, QCheckBox::indicator:disabled {
    background: #ece9dc;
    border-color: #c9c6ba;
}

/* --- رادیو باتن و چک‌باکس --- */
QRadioButton, QCheckBox {
    spacing: 6px;
    background: transparent;
}
QRadioButton::indicator, QCheckBox::indicator {
    width: 15px;
    height: 15px;
}
QRadioButton::indicator {
    border-radius: 8px;
}
QRadioButton::indicator:unchecked, QCheckBox::indicator:unchecked {
    border: 1.5px solid #8f8b78;
    background: white;
}
QRadioButton::indicator:unchecked:hover, QCheckBox::indicator:unchecked:hover {
    border: 1.5px solid #4a90d9;
}
QRadioButton::indicator:checked {
    border: 1.5px solid #2f6fd6;
    background: qradialgradient(cx:0.5, cy:0.5, radius:0.5, fx:0.5, fy:0.5,
                                 stop:0 #2f6fd6, stop:0.45 #2f6fd6, stop:0.55 white, stop:1 white);
}
QCheckBox::indicator:checked {
    border: 1.5px solid #2f6fd6;
    background: #2f6fd6;
}

/* --- ورودی‌های متنی و عددی --- */
QLineEdit, QDoubleSpinBox, QComboBox {
    background: white;
    border: 1px solid #b9b6a8;
    border-radius: 3px;
    padding: 4px 6px;
}
QLineEdit:focus, QDoubleSpinBox:focus, QComboBox:focus {
    border: 1.5px solid #2f6fd6;
}

/* --- درخت و لیست --- */
QTreeWidget, QListWidget {
    background: white;
    border: 1px solid #c9c6ba;
    outline: none;
}
QTreeWidget::item, QListWidget::item {
    padding: 4px 3px;
}
QTreeWidget::item:hover, QListWidget::item:hover {
    background: #eaf3fd;
}
QTreeWidget::item:selected, QListWidget::item:selected {
    background: #2f6fd6;
    color: white;
}

/* --- Dock widgets --- */
QDockWidget {
    titlebar-close-icon: none;
    color: #1f1f1f;
}
QDockWidget::title {
    background: #ded9c4;
    padding: 5px 8px;
    font-weight: bold;
    border-bottom: 1px solid #b9b6a8;
}

/* --- Group box --- */
QGroupBox {
    border: 1px solid #c9c6ba;
    border-radius: 6px;
    margin-top: 10px;
    padding-top: 12px;
    font-weight: bold;
    background: #f6f4ec;
}
QGroupBox::title {
    subcontrol-origin: margin;
    left: 10px;
    padding: 0 4px;
}

/* --- رادیو باتن و چک‌باکس ---
   بدون استایل صریح indicator، استایل‌شیت سراسری باعث می‌شد Qt این
   دو ساب‌کنترل را با اندازه/رنگ نامشخص رندر کند و عملاً کلیک روی
   آن‌ها اثر قابل مشاهده‌ای نداشته باشد. */
QRadioButton, QCheckBox {
    spacing: 6px;
    background: transparent;
}
QRadioButton::indicator, QCheckBox::indicator {
    width: 15px;
    height: 15px;
}
QRadioButton::indicator {
    border-radius: 8px;
    border: 1.5px solid #8a8a78;
    background: white;
}
QRadioButton::indicator:hover {
    border-color: #4a90d9;
}
QRadioButton::indicator:checked {
    border: 1.5px solid #2f6fd6;
    background: qradialgradient(cx:0.5, cy:0.5, radius:0.5,
                                 stop:0 #2f6fd6, stop:0.45 #2f6fd6,
                                 stop:0.55 white, stop:1 white);
}
QCheckBox::indicator {
    border-radius: 3px;
    border: 1.5px solid #8a8a78;
    background: white;
}
QCheckBox::indicator:hover {
    border-color: #4a90d9;
}
QCheckBox::indicator:checked {
    border: 1.5px solid #2f6fd6;
    background: #2f6fd6;
}

/* --- نوار وضعیت --- */
QStatusBar {
    background: #ece9d8;
    border-top: 1px solid #c9c6ba;
    color: #1f1f1f;
}
QStatusBar QLabel {
    color: #1f1f1f;
    padding: 0 6px;
}
QStatusBar QToolButton {
    border: none;
    padding: 2px 5px;
    border-radius: 3px;
}
QStatusBar QToolButton:hover {
    background: #dbe9fb;
}

/* --- اسکرول‌بار --- */
QScrollBar:vertical {
    background: #f0efe7;
    width: 14px;
    margin: 0;
}
QScrollBar::handle:vertical {
    background: #c9c6ba;
    border-radius: 3px;
    min-height: 24px;
}
QScrollBar::handle:vertical:hover {
    background: #a9a690;
}
QScrollBar:horizontal {
    background: #f0efe7;
    height: 14px;
}
QScrollBar::handle:horizontal {
    background: #c9c6ba;
    border-radius: 3px;
    min-width: 24px;
}
QScrollBar::add-line, QScrollBar::sub-line {
    width: 0; height: 0; border: none;
}
)");
}

} // namespace UI
