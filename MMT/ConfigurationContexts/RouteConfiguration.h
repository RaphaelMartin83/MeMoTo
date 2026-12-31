#ifndef ROUTECONFIGURATION_H
#define ROUTECONFIGURATION_H

#include <QGridLayout>
#include <QLabel>
#include <QCheckBox>
#include <QPushButton>

#include <Engine/I_ConfigurationContent.h>
#include <Engine/I_Configurable.h>

// The form of a connector which has nothing but its route to configure.
// Is also the base of the forms which add something to it.
class RouteConfiguration:
        public I_ConfigurationContent
{
    Q_OBJECT

public:
    // p_isBottomFilled: an empty space takes the remaining height, under the buttons
    RouteConfiguration(bool p_isBottomFilled = true);

    bool getAutoRoute() const;
    void setAutoRoute(bool p_isAutoRoute);

    // I_ConfigurationContent
    void setFocusOnFirstZone();

public slots:
    void OKPressed();
    void CancelPressed();

protected:
    // Adds what is specific to a form, using the whole width above the auto route
    void addAboveRoute(QLabel* p_Label, QWidget* p_Field);
    // Adds what is specific to a form, on one line between the auto route and the buttons, under the previous ones
    void addUnderRoute(QLabel* p_Label, QWidget* p_Field);

private:
    QGridLayout* m_Layout;
    int m_underCount;
    QWidget* m_LastField;

    QLabel* m_AutoRouteLabel;
    QCheckBox* m_AutoRouteCheckBox;

    QPushButton* m_OKButton;
    QPushButton* m_CancelButton;
};

#endif // ROUTECONFIGURATION_H
