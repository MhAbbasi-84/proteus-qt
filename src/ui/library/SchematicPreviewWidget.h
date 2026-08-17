#pragma once

#include <QWidget>

#include "core/ComponentCatalog.h"

namespace UI {

// کادر کوچک پیش‌نمایش: نماد شماتیک قطعه‌ی انتخاب‌شده در کتابخانه را
// به همراه نام و بج رنگی دسته‌بندی نمایش می‌دهد.
class SchematicPreviewWidget : public QWidget
{
    Q_OBJECT
public:
    explicit SchematicPreviewWidget(QWidget *parent = nullptr);

    void showComponent(const Core::ComponentDefinition &definition);
    void clearPreview();

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    bool m_hasComponent = false;
    Core::ComponentDefinition m_currentDefinition;
};

} // namespace UI
