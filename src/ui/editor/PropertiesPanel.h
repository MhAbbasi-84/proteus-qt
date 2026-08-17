#pragma once

#include <QWidget>

class QLabel;
class QDoubleSpinBox;
class QGraphicsItem;
class QStackedWidget;

namespace UI {

class DesignScene;

// پنل ویژگی‌ها (فیچر امتیازی بخش ۲): موقعیت X/Y آیتم انتخاب‌شده
// روی بوم را نمایش و قابل ویرایش می‌کند. با انتخاب/عدم‌انتخاب آیتم
// در صحنه به‌صورت خودکار به‌روزرسانی می‌شود.
class PropertiesPanel : public QWidget
{
    Q_OBJECT
public:
    explicit PropertiesPanel(DesignScene *scene, QWidget *parent = nullptr);

    // پس از تغییر برچسب/مقدار از پنجره‌ی ویژگی‌ها (دبل‌کلیک)، این پنل
    // را هم به‌روزرسانی می‌کند تا با آن هماهنگ بماند
    void refresh();

    // باید بلافاصله بعد از هر عملیاتی که کل صحنه را پاک می‌کند (مثل
    // Undo/Redo یا بارگذاری پروژه‌ی جدید) فراخوانی شود، تا اشاره‌گر
    // آیتم فعلی به یک شیء از‌بین‌رفته اشاره نکند (برخلاف refresh که
    // فرض می‌کند m_currentItem هنوز معتبر است، این متد قطعاً آن را خالی می‌کند)
    void clearSelection();

private slots:
    void onSelectionChanged();
    void onPositionEdited();

private:
    void setupUi();
    void showItem(QGraphicsItem *item);
    void showEmptyState();

    DesignScene    *m_scene       = nullptr;
    QGraphicsItem  *m_currentItem = nullptr;

    QStackedWidget *m_stack       = nullptr;
    QLabel         *m_nameLabel   = nullptr;
    QLabel         *m_categoryLabel = nullptr;
    QLabel         *m_designatorLabel = nullptr;
    QLabel         *m_valueLabel      = nullptr;
    QDoubleSpinBox *m_xSpin       = nullptr;
    QDoubleSpinBox *m_ySpin       = nullptr;
};

} // namespace UI
