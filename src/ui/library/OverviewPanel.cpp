#include "OverviewPanel.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QLabel>
#include <QToolButton>
#include <QResizeEvent>
#include <QPainter>
#include <QFrame>
#include <QSizePolicy>

namespace UI {

OverviewPanel::OverviewPanel(QGraphicsScene *canvasScene, QWidget *parent)
    : QWidget(parent)
    , m_canvasScene(canvasScene)
{
    // خودِ این ویجت هم باید بتواند عمودی رشد کند تا کادر پیش‌نمایش داخلش
    // بزرگ‌تر از یک ارتفاع ثابت و کوچک شود (نگاه کنید به stretch factor
    // که ComponentLibraryPanel هنگام افزودن این ویجت به آن می‌دهد)
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setMinimumHeight(160);

    setupUi();

    connect(m_canvasScene, &QGraphicsScene::changed, this, &OverviewPanel::refit);
}

void OverviewPanel::setupUi()
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(3);

    // ردیف کوچک آیکون‌های بازخوانی/بازگشت، درست مثل بالای Overview در Proteus
    auto *miniToolbarLayout = new QHBoxLayout();
    miniToolbarLayout->setSpacing(2);

    auto *refreshButton = new QToolButton(this);
    refreshButton->setText(QStringLiteral("\U0001F504")); // 🔄
    refreshButton->setToolTip(tr("Refresh Overview"));
    connect(refreshButton, &QToolButton::clicked, this, &OverviewPanel::refit);
    miniToolbarLayout->addWidget(refreshButton);

    auto *undoButton = new QToolButton(this);
    undoButton->setText(QStringLiteral("\u21B6")); // ↶
    undoButton->setToolTip(tr("Undo"));
    miniToolbarLayout->addWidget(undoButton);

    miniToolbarLayout->addStretch();
    layout->addLayout(miniToolbarLayout);

    // خود کادر پیش‌نمایش: به‌جای ارتفاع ثابت، کل فضای باقی‌مانده‌ی ناحیه‌ی
    // خودش را پر می‌کند (نگاه کنید به stretch factor پایین‌تر)
    m_previewView = new QGraphicsView(m_canvasScene, this);
    m_previewView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    m_previewView->setMinimumHeight(90);
    m_previewView->setRenderHint(QPainter::Antialiasing);
    m_previewView->setInteractive(false);
    m_previewView->setDragMode(QGraphicsView::NoDrag);
    m_previewView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_previewView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_previewView->setFrameShape(QFrame::Box);
    layout->addWidget(m_previewView, 1); // stretch=1: تمام فضای اضافی به این ویجت می‌رسد

    // ردیف نمایش زاویه‌ی چرخش
    auto *rotationLayout = new QHBoxLayout();
    m_rotationLabel = new QLabel(QStringLiteral("\u27F2 0\u00B0"), this); // ⟲ 0°
    m_rotationLabel->setStyleSheet("color: #555; font-size: 9pt;");
    rotationLayout->addWidget(m_rotationLabel);
    rotationLayout->addStretch();
    layout->addLayout(rotationLayout);
}

void OverviewPanel::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    refit();
}

void OverviewPanel::refit()
{
    if (m_canvasScene && m_previewView)
        m_previewView->fitInView(m_canvasScene->sceneRect(), Qt::KeepAspectRatio);
}

} // namespace UI
