#pragma once

#include <QColor>
#include <QStringList>
#include <QWidget>

class SegmentControl final : public QWidget
{
    Q_OBJECT

public:
    explicit SegmentControl(QWidget *parent = nullptr);

    void setItems(const QStringList &items);
    void setSelectedBackgroundColor(const QColor &color);
    void setSelectedTextColor(const QColor &color);
    void setTextColor(const QColor &color);

    int  checkedId() const;
    void setCheckedId(int id);

signals:
    void idClicked(int id);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    QStringList m_items;
    QColor      m_selectedBackgroundColor;
    QColor      m_selectedTextColor;
    QColor      m_textColor;
    int         m_checkedId = -1;
};
