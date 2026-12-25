#pragma once

#include <QColor>
#include <QStringList>
#include <QVariant>
#include <QWidget>

class SegmentControl final : public QWidget
{
    Q_OBJECT

public:
    explicit SegmentControl(QWidget *parent = nullptr);

    void     setItems(const QStringList &items);
    void     clear();
    void     addItem(const QString &text, const QVariant &data = QVariant());
    int      count() const;
    int      currentIndex() const;
    void     setCurrentIndex(int index);
    int      findData(const QVariant &data) const;
    QVariant currentData() const;
    QVariant itemData(int index) const;
    void     setSelectedBackgroundColor(const QColor &color);
    void     setSelectedTextColor(const QColor &color);
    void     setTextColor(const QColor &color);

    int  checkedId() const;
    void setCheckedId(int id);

signals:
    void idClicked(int id);
    void currentIndexChanged(int index);

protected:
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;
    void  paintEvent(QPaintEvent *event) override;
    void  mousePressEvent(QMouseEvent *event) override;

private:
    QStringList     m_items;
    QList<QVariant> m_itemData;
    QColor          m_selectedBackgroundColor;
    QColor          m_selectedTextColor;
    QColor          m_textColor;
    int             m_checkedId = -1;
};
