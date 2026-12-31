#ifndef FAKEDIAGRAM_H
#define FAKEDIAGRAM_H

// A diagram for the tests linked with the product, using the tools of the given toolbox

#include <CommonGraphics/ConfigWidget.h>
#include <Engine/I_DiagramContainer.h>

template <class TOOLBOX> class FakeDiagram: public I_DiagramContainer, public I_DiagramListener
{
public:
    FakeDiagram()
    {
        m_ToolBox.registerToolBoxListener(this);
        this->registerDiagramListener(this);
        this->setSceneRect(0, 0, 10000, 10000);
        // Configurations are opened into this widget
        ConfigWidget::getInstance();
    }

    // I_DiagramListener
    virtual void diagramChanged() { m_changedCount++; }
    virtual void diagramRestored() { m_restoredCount++; }

    // I_DiagramContainer
    virtual I_ToolBox* getToolBox() { return &m_ToolBox; }
    virtual QString getDiagramString() { return "FakeDiagram"; }
    virtual unsigned int getDiagramMaxWidth() const { return 10000U; }
    virtual unsigned int getDiagramMaxHeight() const { return 10000U; }
    virtual QPoint getStartPosition() const { return QPoint(5000, 5000); }
    virtual QString getSerializableName() const { return "FakeDiagram"; }
    virtual QString toMermaid() const { return m_Mermaid; }

    QString m_Mermaid; // Not supported by default
    unsigned int m_changedCount = 0U;
    unsigned int m_restoredCount = 0U;

private:
    TOOLBOX m_ToolBox;
};

#endif // FAKEDIAGRAM_H
