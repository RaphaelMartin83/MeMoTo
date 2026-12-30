#include <QObject>
#include <QTest>

#include <Engine/I_ConfigurationContent.h>

class TestConfigWidget: public I_ConfigurationContent
{
    Q_OBJECT
private slots:
    void init();

    void open();
    void openStacksContents();
    void openResizesToContent();
    void openTwice();
    void closeWithoutContent();
    void reuseAfterDelete();
    void displaysForEngine();

public:
    virtual void setFocusOnFirstZone()
    {
        m_isFocusOnFirstZoneCalled = true;
    }
    virtual void OKPressed()
    {
        m_isOKPressedCalled = true;
    }

private:
    bool m_isFocusOnFirstZoneCalled = false;
    bool m_isOKPressedCalled = false;
};

class FakeContent: public I_ConfigurationContent
{
public:
    virtual void setFocusOnFirstZone() { m_focusCount++; }
    virtual void OKPressed() {}

    unsigned int m_focusCount = 0U;
};
