#ifndef WIDGETFINDER_H
#define WIDGETFINDER_H

#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QWidget>

// Widgets of the configurations are private, find them the way a user would
static inline QPushButton* findButton(const QWidget& p_Parent, const QString& p_Text, int p_Occurence = 0)
{
    for( QPushButton* i_button: p_Parent.findChildren<QPushButton*>() )
    {
        if( (p_Text == i_button->text()) && (0 == p_Occurence--) )
        {
            return i_button;
        }
    }
    return nullptr;
}

// Returns the widget which takes the focus when pressing tab
static inline QWidget* nextWithTab(const QWidget* p_Widget)
{
    QWidget* l_Next = p_Widget->nextInFocusChain();
    while( (l_Next != p_Widget) && (0 == (l_Next->focusPolicy() & Qt::TabFocus)) )
    {
        l_Next = l_Next->nextInFocusChain();
    }
    return l_Next;
}

// Returns the editor placed at the given distance of a label
template <typename WIDGET> WIDGET* findFromLabel(const QWidget& p_Parent, const QString& p_Label, int p_rows, int p_columns)
{
    QGridLayout* l_Layout = static_cast<QGridLayout*>(p_Parent.layout());
    for( QLabel* i_label: p_Parent.findChildren<QLabel*>() )
    {
        if( p_Label == i_label->text() )
        {
            int l_row, l_column, l_rowSpan, l_columnSpan;
            l_Layout->getItemPosition(l_Layout->indexOf(i_label), &l_row, &l_column, &l_rowSpan, &l_columnSpan);
            return dynamic_cast<WIDGET*>(l_Layout->itemAtPosition(l_row + p_rows, l_column + p_columns)->widget());
        }
    }
    return nullptr;
}

template <typename WIDGET> WIDGET* findUnderLabel(const QWidget& p_Parent, const QString& p_Label)
{
    return findFromLabel<WIDGET>(p_Parent, p_Label, 1, 0);
}
template <typename WIDGET> WIDGET* findNextToLabel(const QWidget& p_Parent, const QString& p_Label)
{
    return findFromLabel<WIDGET>(p_Parent, p_Label, 0, 1);
}

#endif // WIDGETFINDER_H
