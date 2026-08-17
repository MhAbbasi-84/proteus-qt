#pragma once

#include <QWidget>

class QGraphicsScene;
class QGraphicsView;
class QLabel;

namespace UI {

// کادر کوچک «پیش‌نمایش کلی بوم» بالای پنل کتابخانه؛ دقیقاً مشابه
// ناوبر کوچک بالای پنجره‌ی DEVICES در Proteus. همان صحنه‌ی اصلی
// طراحی را در اندازه‌ی کوچک نمایش می‌دهد و یک نشانگر زاویه‌ی چرخش
// (فعلاً همیشه ۰ درجه، برای بخش‌های بعدی چرخش قطعات) دارد.
class OverviewPanel : public QWidget
{
    Q_OBJECT
public:
    explicit OverviewPanel(QGraphicsScene *canvasScene, QWidget *parent = nullptr);

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void refit();

private:
    void setupUi();

    QGraphicsScene *m_canvasScene = nullptr;
    QGraphicsView  *m_previewView = nullptr;
    QLabel         *m_rotationLabel = nullptr;
};

} // namespace UI
