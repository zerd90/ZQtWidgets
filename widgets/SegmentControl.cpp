#include "SegmentControl.h"
#include "WidgetColors.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>

SegmentControl::SegmentControl(QWidget *parent) : QWidget(parent)
{
    setMinimumHeight(32);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    setCursor(Qt::PointingHandCursor);
}

void SegmentControl::setItems(const QStringList &items)
{
    m_items     = items;
    m_itemData  = QList<QVariant>(m_items.size(), QVariant());
    m_checkedId = m_items.isEmpty() ? -1 : qBound(0, m_checkedId, m_items.size() - 1);
    updateGeometry();
    update();
}

void SegmentControl::clear()
{
    m_items.clear();
    m_itemData.clear();
    m_checkedId = -1;
    updateGeometry();
    update();
}

void SegmentControl::addItem(const QString &text, const QVariant &data)
{
    m_items.append(text);
    m_itemData.append(data);
    if (m_checkedId < 0)
        m_checkedId = 0;
    updateGeometry();
    update();
}

int SegmentControl::count() const
{
    return m_items.size();
}
int SegmentControl::currentIndex() const
{
    return m_checkedId;
}

void SegmentControl::setCurrentIndex(int index)
{
    const int previous = m_checkedId;
    setCheckedId(index);
    if (previous != m_checkedId)
        emit currentIndexChanged(m_checkedId);
}

int SegmentControl::findData(const QVariant &data) const
{
    return m_itemData.indexOf(data);
}
QVariant SegmentControl::currentData() const
{
    return itemData(m_checkedId);
}

QVariant SegmentControl::itemData(int index) const
{
    return index >= 0 && index < m_itemData.size() ? m_itemData.at(index) : QVariant();
}

void SegmentControl::setSelectedBackgroundColor(const QColor &color)
{
    if (color.isValid())
    {
        m_selectedBackgroundColor = color;
        update();
    }
}

void SegmentControl::setSelectedTextColor(const QColor &color)
{
    if (color.isValid())
    {
        m_selectedTextColor = color;
        update();
    }
}

void SegmentControl::setTextColor(const QColor &color)
{
    if (color.isValid())
    {
        m_textColor = color;
        update();
    }
}

int SegmentControl::checkedId() const
{
    return m_checkedId;
}

QSize SegmentControl::sizeHint() const
{
    if (m_items.isEmpty())
        return QSize(0, 32);

    QFontMetrics metrics(font());
    int          itemWidth = 0;
    for (const QString &item : m_items)
        itemWidth = qMax(itemWidth, metrics.horizontalAdvance(item) + 28);
    return QSize(itemWidth * m_items.size(), 32);
}

QSize SegmentControl::minimumSizeHint() const
{
    return sizeHint();
}

void SegmentControl::setCheckedId(int id)
{
    if (id < 0 || id >= m_items.size() || id == m_checkedId)
        return;
    m_checkedId = id;
    update();
}

void SegmentControl::paintEvent(QPaintEvent *)
{
    if (m_items.isEmpty())
        return;

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    const QRectF outer = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    const qreal  width = outer.width() / m_items.size();

    painter.setPen(Qt::NoPen);
    painter.setBrush(WidgetColors::color(WidgetColors::Role::Surface));
    painter.drawRoundedRect(outer, 6, 6);

    QPainterPath clipPath;
    clipPath.addRoundedRect(outer, 6, 6);
    painter.save();
    painter.setClipPath(clipPath);
    painter.setBrush(m_selectedBackgroundColor.isValid() ? m_selectedBackgroundColor
                                                         : WidgetColors::color(WidgetColors::Role::Accent));
    painter.drawRect(QRectF(outer.left() + width * m_checkedId, outer.top(), width, outer.height()));
    painter.restore();

    painter.setPen(QPen(WidgetColors::color(WidgetColors::Role::Border), 1));
    painter.setBrush(Qt::NoBrush);
    painter.drawRoundedRect(outer, 6, 6);
    for (int i = 1; i < m_items.size(); ++i)
        painter.drawLine(QPointF(outer.left() + width * i, outer.top()),
                         QPointF(outer.left() + width * i, outer.bottom()));

    const QColor selected =
        m_selectedTextColor.isValid() ? m_selectedTextColor : WidgetColors::color(WidgetColors::Role::Surface);
    const QColor text = m_textColor.isValid() ? m_textColor : WidgetColors::color(WidgetColors::Role::Text);
    painter.setFont(font());
    for (int i = 0; i < m_items.size(); ++i)
    {
        painter.setPen(i == m_checkedId ? selected : text);
        painter.drawText(QRectF(outer.left() + width * i, outer.top(), width, outer.height()), Qt::AlignCenter,
                         m_items.at(i));
    }
}

void SegmentControl::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton || width() <= 0 || m_items.isEmpty())
    {
        QWidget::mousePressEvent(event);
        return;
    }

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    const qreal x = event->position().x();
#else
    const qreal x = event->localPos().x();
#endif
    const int id = qBound(0, static_cast<int>(x * m_items.size() / width()), m_items.size() - 1);
    if (id != m_checkedId)
    {
        m_checkedId = id;
        update();
        emit idClicked(id);
        emit currentIndexChanged(id);
    }
}
