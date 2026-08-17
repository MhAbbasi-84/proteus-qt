#include "ComponentLibraryPanel.h"

#include <QVBoxLayout>
#include <QListWidget>
#include <QLabel>
#include <QLineEdit>

namespace UI {

ComponentLibraryPanel::ComponentLibraryPanel(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
}

void ComponentLibraryPanel::setupUi()
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(6, 6, 6, 6);

    auto *title = new QLabel(tr("کتابخانه قطعات"), this);
    title->setStyleSheet("font-weight: bold;");
    layout->addWidget(title);

    auto *searchEdit = new QLineEdit(this);
    searchEdit->setPlaceholderText(tr("جستجوی قطعه..."));
    layout->addWidget(searchEdit);

    m_listWidget = new QListWidget(this);
    m_listWidget->addItems({
        tr("مقاومت (Resistor)"),
        tr("خازن (Capacitor)"),
        tr("سلف (Inductor)"),
        tr("دیود (Diode)"),
        tr("ترانزیستور (Transistor)"),
        tr("منبع تغذیه DC"),
        tr("زمین (Ground)"),
        tr("سوییچ (Switch)"),
    });
    layout->addWidget(m_listWidget);

    auto *hint = new QLabel(tr("برای افزودن به بوم، دابل‌کلیک کنید"), this);
    hint->setStyleSheet("color: gray; font-size: 11px;");
    hint->setWordWrap(true);
    layout->addWidget(hint);

    connect(searchEdit, &QLineEdit::textChanged, this, [this](const QString &text) {
        for (int i = 0; i < m_listWidget->count(); ++i) {
            QListWidgetItem *item = m_listWidget->item(i);
            item->setHidden(!text.isEmpty() &&
                             !item->text().contains(text, Qt::CaseInsensitive));
        }
    });

    connect(m_listWidget, &QListWidget::itemDoubleClicked,
            this, &ComponentLibraryPanel::onItemDoubleClicked);
}

void ComponentLibraryPanel::onItemDoubleClicked(QListWidgetItem *item)
{
    if (item)
        emit componentAddRequested(item->text());
}

} // namespace UI
