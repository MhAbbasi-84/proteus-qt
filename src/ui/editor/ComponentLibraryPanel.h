#pragma once

#include <QWidget>

class QListWidget;
class QListWidgetItem;

namespace UI {

// پنل کتابخانه‌ی قطعات (فیچر امتیازی بخش ۲).
// در این مرحله فقط لیستی نمایشی از قطعات رایج را نشان می‌دهد؛
// مدل‌سازی الکتریکی واقعی قطعات در بخش‌های بعدی اضافه می‌شود.
// با دابل‌کلیک روی یک قطعه، درخواست افزودن آن به بوم ارسال می‌شود.
class ComponentLibraryPanel : public QWidget
{
    Q_OBJECT
public:
    explicit ComponentLibraryPanel(QWidget *parent = nullptr);

signals:
    void componentAddRequested(const QString &componentName);

private slots:
    void onItemDoubleClicked(QListWidgetItem *item);

private:
    void setupUi();

    QListWidget *m_listWidget = nullptr;
};

} // namespace UI
