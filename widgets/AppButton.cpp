#include "AppButton.h"
#include "WidgetColors.h"
#include "WidgetStyle.h"

#include <QColor>

AppButton::AppButton(QWidget *parent) : QPushButton(parent)
{
    m_customStyle = true;
    applyCustomStyle();
    connect(WidgetPaletteNotifier::instance(), &WidgetPaletteNotifier::changed, this, &AppButton::applyCustomStyle);
}

AppButton::AppButton(const QString &text, QWidget *parent) : AppButton(parent)
{
    setText(text);
}

void AppButton::setNormalColors(const QColor &background, const QColor &border, const QColor &text)
{
    m_normal      = {background, border, text};
    m_customStyle = true;
    applyCustomStyle();
}

void AppButton::setHoverColors(const QColor &background, const QColor &border, const QColor &text)
{
    m_hover       = {background, border, text};
    m_customStyle = true;
    applyCustomStyle();
}

void AppButton::setPressedColors(const QColor &background, const QColor &border, const QColor &text)
{
    m_pressed     = {background, border, text};
    m_customStyle = true;
    applyCustomStyle();
}

void AppButton::setTextColor(const QColor &text)
{
    m_normal.text  = text;
    m_hover.text   = text;
    m_pressed.text = text;
    m_customStyle  = true;
    applyCustomStyle();
}

void AppButton::setHorizontalPadding(int padding)
{
    m_horizontalPadding = padding;
    m_customStyle       = true;
    applyCustomStyle();
}

void AppButton::setHeightRange(int minimum, int maximum)
{
    m_minimumHeight = minimum;
    m_maximumHeight = maximum;
    m_customStyle   = true;
    applyCustomStyle();
}

void AppButton::setTextAlignment(Qt::Alignment alignment)
{
    m_textAlignment = alignment;
    m_customStyle   = true;
    applyCustomStyle();
}

void AppButton::setCircular(bool circular)
{
    m_circular    = circular;
    m_customStyle = true;
    applyCustomStyle();
}

QString AppButton::colorValue(const QColor &color, const QColor &fallback)
{
    return (color.isValid() ? color : fallback).name(QColor::HexArgb);
}

QString AppButton::alignmentValue(Qt::Alignment alignment)
{
    if (alignment.testFlag(Qt::AlignRight))
        return QStringLiteral("right");
    if (alignment.testFlag(Qt::AlignLeft))
        return QStringLiteral("left");
    return QStringLiteral("center");
}

void AppButton::applyCustomStyle()
{
    if (!m_customStyle)
        return;

    const QColor  defaultBackground        = WidgetColors::color(WidgetColors::Role::Surface);
    const QColor  defaultBorder            = WidgetColors::color(WidgetColors::Role::Border);
    const QColor  defaultText              = WidgetColors::color(WidgetColors::Role::Text);
    const QColor  defaultHoverBackground   = WidgetColors::color(WidgetColors::Role::SurfaceMuted);
    const QColor  defaultPressedBackground = WidgetColors::color(WidgetColors::Role::SurfaceMuted);
    const QColor  accent                   = WidgetColors::color(WidgetColors::Role::Accent);
    const QColor  disabledText             = WidgetColors::color(WidgetColors::Role::TextDisabled);
    const QString padding = m_horizontalPadding >= 0 ? QString::number(m_horizontalPadding) : QStringLiteral("12");
    const QString radius  = m_circular ? QStringLiteral("18px") : QStringLiteral("6px");
    const QString heightMin =
        m_circular ? QStringLiteral("36px") : QString::number(m_minimumHeight) + QStringLiteral("px");
    const QString heightMax =
        m_circular ? QStringLiteral("36px") : QString::number(m_maximumHeight) + QStringLiteral("px");
    const QString normalBackground  = colorValue(m_normal.background, defaultBackground);
    const QString normalBorder      = colorValue(m_normal.border, defaultBorder);
    const QString normalText        = colorValue(m_normal.text, defaultText);
    const QString hoverBackground   = colorValue(m_hover.background, defaultHoverBackground);
    const QString hoverBorder       = colorValue(m_hover.border, QColor(normalBorder));
    const QString hoverText         = colorValue(m_hover.text, QColor(normalText));
    const QString pressedBackground = colorValue(m_pressed.background, defaultPressedBackground);
    const QString pressedBorder     = colorValue(m_pressed.border, QColor(hoverBorder));
    const QString pressedText       = colorValue(m_pressed.text, QColor(hoverText));

    const QString normalRule = QStringLiteral("QPushButton { min-height:") + heightMin + QStringLiteral("; max-height:")
                             + heightMax + QStringLiteral("; outline:none; background:") + normalBackground
                             + QStringLiteral("; color:") + normalText + QStringLiteral("; border:1px solid ")
                             + normalBorder + QStringLiteral("; border-radius:") + radius
                             + QStringLiteral("; padding:0 ") + padding + QStringLiteral("px; text-align:")
                             + alignmentValue(m_textAlignment) + QStringLiteral("; }");
    const QString hoverRule  = QStringLiteral("QPushButton:hover { background:") + hoverBackground
                             + QStringLiteral("; color:") + hoverText + QStringLiteral("; border-color:") + hoverBorder
                             + QStringLiteral("; }");
    const QString pressedRule        = QStringLiteral("QPushButton:pressed { background:") + pressedBackground
                                     + QStringLiteral("; color:") + pressedText + QStringLiteral("; border-color:")
                                     + pressedBorder + QStringLiteral("; }");
    const QString checkedBackground  = WidgetColors::hex(accent);
    const QString checkedBorder      = WidgetColors::hex(accent);
    const QString checkedText        = WidgetColors::hex(defaultBackground);
    const QString disabledBackground = WidgetColors::hex(defaultHoverBackground);
    const QString disabledBorder     = WidgetColors::hex(defaultBorder);
    const QString disabledTextValue  = WidgetColors::hex(disabledText);
    setStyleSheet(normalRule + hoverRule + pressedRule
                  + QStringLiteral("QPushButton:checked, QPushButton:checked:hover { background:") + checkedBackground
                  + QStringLiteral("; color:") + checkedText + QStringLiteral("; border-color:") + checkedBorder
                  + QStringLiteral("; }") + QStringLiteral("QPushButton:disabled { background:") + disabledBackground
                  + QStringLiteral("; color:") + disabledTextValue + QStringLiteral("; border-color:") + disabledBorder
                  + QStringLiteral("; }"));
}
