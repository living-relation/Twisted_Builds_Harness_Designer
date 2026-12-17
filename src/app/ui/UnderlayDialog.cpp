// SPDX-License-Identifier: GPL-3.0-or-later
#include "ui/UnderlayDialog.h"

#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFile>
#include <QFileDialog>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QImage>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

namespace tbh::app {

namespace {

constexpr double kCanvasLimit = 100000; // canvas units, either way

QDoubleSpinBox *coordinateBox(QWidget *parent, double min)
{
    auto *box = new QDoubleSpinBox(parent);
    box->setRange(min, kCanvasLimit);
    box->setDecimals(1);
    box->setSingleStep(10);
    return box;
}

} // namespace

UnderlayDialog::UnderlayDialog(const std::optional<LayoutUnderlay> &current, const QRectF &layoutBounds,
                               QWidget *parent)
    : QDialog(parent)
    , m_layoutBounds(layoutBounds)
{
    setWindowTitle(tr("Layout Underlay"));
    auto *layout = new QVBoxLayout(this);
    auto *intro = new QLabel(tr("A picture drawn faded under the layout, such as a top view of the vehicle body, "
                                "to lay the harness out against. It is not part of the harness."),
                             this);
    intro->setWordWrap(true);
    layout->addWidget(intro);

    auto *pictureRow = new QHBoxLayout;
    m_summary = new QLabel(this);
    auto *browse = new QPushButton(tr("&Choose Picture..."), this);
    pictureRow->addWidget(m_summary, 1);
    pictureRow->addWidget(browse);
    layout->addLayout(pictureRow);

    auto *form = new QFormLayout;
    m_x = coordinateBox(this, -kCanvasLimit);
    m_y = coordinateBox(this, -kCanvasLimit);
    m_width = coordinateBox(this, 1);
    m_opacity = new QSpinBox(this);
    m_opacity->setRange(5, 100);
    m_opacity->setSuffix(QStringLiteral(" %"));
    form->addRow(tr("&Left:"), m_x);
    form->addRow(tr("&Top:"), m_y);
    form->addRow(tr("&Width:"), m_width);
    form->addRow(tr("&Opacity:"), m_opacity);
    layout->addLayout(form);

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    QPushButton *remove = buttons->addButton(tr("&Remove Underlay"), QDialogButtonBox::DestructiveRole);
    layout->addWidget(buttons);
    connect(browse, &QPushButton::clicked, this, &UnderlayDialog::browse);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(remove, &QPushButton::clicked, this, [this] {
        m_removed = true;
        accept();
    });

    if (current) {
        m_image = current->image;
        m_imageSize = QImage::fromData(m_image).size();
        m_x->setValue(current->position.x());
        m_y->setValue(current->position.y());
        m_width->setValue(current->width);
        m_opacity->setValue(qRound(current->opacity * 100));
    } else {
        m_opacity->setValue(35);
    }
    remove->setEnabled(current.has_value());
    updateSummary();
}

std::optional<LayoutUnderlay> UnderlayDialog::underlay() const
{
    if (m_removed || m_image.isEmpty())
        return std::nullopt;
    LayoutUnderlay u;
    u.image = m_image;
    u.position = QPointF(m_x->value(), m_y->value());
    u.width = m_width->value();
    u.opacity = m_opacity->value() / 100.0;
    return u;
}

bool UnderlayDialog::loadPicture(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return false;
    const QByteArray data = file.readAll();
    const QImage image = QImage::fromData(data);
    const bool pngOrJpeg = data.startsWith("\x89PNG") || data.startsWith("\xFF\xD8");
    if (image.isNull() || !pngOrJpeg)
        return false;
    const bool first = m_image.isEmpty();
    m_image = data;
    m_imageSize = image.size();
    if (first) {
        // Fit to the layout as drawn, keeping the picture's shape, centred on it.
        const QRectF bounds = m_layoutBounds.isEmpty() ? QRectF(0, 0, 1000, 1000) : m_layoutBounds;
        const double aspect = double(image.height()) / image.width();
        double width = bounds.width();
        if (width * aspect < bounds.height())
            width = bounds.height() / aspect;
        m_width->setValue(width);
        m_x->setValue(bounds.center().x() - width / 2);
        m_y->setValue(bounds.center().y() - width * aspect / 2);
    }
    updateSummary();
    return true;
}

void UnderlayDialog::browse()
{
    const QString path = QFileDialog::getOpenFileName(this, tr("Choose Underlay Picture"), QString(),
                                                      tr("Pictures (*.png *.jpg *.jpeg)"));
    if (path.isEmpty())
        return;
    if (!loadPicture(path))
        QMessageBox::warning(this, tr("Layout Underlay"), tr("That file is not a PNG or JPEG picture."));
}

void UnderlayDialog::updateSummary()
{
    m_summary->setText(m_image.isEmpty() ? tr("No picture chosen.")
                                         : tr("Picture: %1 x %2 pixels").arg(m_imageSize.width()).arg(m_imageSize.height()));
    for (QWidget *w : {static_cast<QWidget *>(m_x), static_cast<QWidget *>(m_y), static_cast<QWidget *>(m_width),
                       static_cast<QWidget *>(m_opacity)})
        w->setEnabled(!m_image.isEmpty());
}

} // namespace tbh::app
