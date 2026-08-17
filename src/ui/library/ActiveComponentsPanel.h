#pragma once

#include <QWidget>
#include <QStringList>

#include "core/ComponentCatalog.h"

class QListWidget;
class QListWidgetItem;
class QLabel;
class QPoint;

namespace UI {

// پنل «قطعات فعال»: کاربر قطعات پرکاربردش را از کتابخانه‌ی اصلی به
// این‌جا اضافه می‌کند. با کلیک روی هر آیتم، آن قطعه برای قرارگیری
// روی بوم آماده (armed) می‌شود؛ کلیک بعدی روی بوم آن را قرار می‌دهد.
class ActiveComponentsPanel : public QWidget
{
    Q_OBJECT
public:
    explicit ActiveComponentsPanel(QWidget *parent = nullptr);

    // افزودن یک قطعه به لیست؛ اگر قبلاً اضافه شده باشد، دوباره اضافه نمی‌شود
    void addComponent(const Core::ComponentDefinition &definition);

    // شناسه‌ی همه‌ی قطعات فعلی این لیست، به همان ترتیب نمایش (برای
    // ذخیره‌سازی در فایل پروژه)
    QStringList componentIds() const;

    // پاک کردن لیست فعلی و بازسازی آن از یک فهرست شناسه (هنگام باز
    // کردن پروژه)؛ شناسه‌های ناشناخته (مثلاً از کتابخانه‌ی قدیمی‌تر) نادیده گرفته می‌شوند
    void setComponentIds(const QStringList &ids);

signals:
    void componentArmed(const Core::ComponentDefinition &definition);

private slots:
    void onItemClicked(QListWidgetItem *item);
    void showContextMenu(const QPoint &pos);

private:
    void setupUi();
    void refreshEmptyState();

    QListWidget *m_listWidget = nullptr;
    QLabel      *m_emptyLabel = nullptr;
};

} // namespace UI
