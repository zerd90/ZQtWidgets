#pragma once

#include <QPushButton>

class AppButton final : public QPushButton
{
    Q_OBJECT

public:
    explicit AppButton(QWidget *parent = nullptr);
    explicit AppButton(const QString &text, QWidget *parent = nullptr);

    void setNormalColors(const QColor &background, const QColor &border, const QColor &text);
    void setHoverColors(const QColor &background, const QColor &border, const QColor &text);
    void setPressedColors(const QColor &background, const QColor &border, const QColor &text);
    void setTextColor(const QColor &text);
    void setHorizontalPadding(int padding);
    void setHeightRange(int minimum, int maximum);
    void setTextAlignment(Qt::Alignment alignment);
    void setCircular(bool circular = true);

private:
    struct Colors
    {
        QColor background;
        QColor border;
        QColor text;
    };

    void           applyCustomStyle();
    static QString colorValue(const QColor &color, const QColor &fallback);
    static QString alignmentValue(Qt::Alignment alignment);

    Colors        m_normal;
    Colors        m_hover;
    Colors        m_pressed;
    int           m_horizontalPadding = -1;
    int           m_minimumHeight     = 32;
    int           m_maximumHeight     = 32;
    Qt::Alignment m_textAlignment     = Qt::AlignCenter;
    bool          m_circular          = false;
    bool          m_customStyle       = false;
};
