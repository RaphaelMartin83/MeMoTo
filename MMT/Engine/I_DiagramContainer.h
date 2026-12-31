#ifndef I_DIAGRAMCONTAINER_H
#define I_DIAGRAMCONTAINER_H

#include <QGraphicsScene>
#include <QJsonObject>

#include <functional>

#include <Engine/DiagramGraphicsView.h>
#include <Engine/I_DiagramListener.h>
#include <Engine/I_FindConfigurationListener.h>

#include "I_ToolBox.h"
#include "I_ToolSwitcherListener.h"
#include "I_Connector.h"
#include "I_ContainerGraphicsItem.h"
#include "I_ContainersContainer.h"

class I_DiagramContainer:
        public QGraphicsScene,
        public I_ToolSwitcherListener,
        public I_FindConfigurationListener
{
public:
    I_DiagramContainer();

    virtual I_ToolBox* getToolBox() = 0;
    virtual QString getDiagramString() = 0;
    virtual unsigned int getDiagramMaxWidth() const = 0;
    virtual unsigned int getDiagramMaxHeight() const = 0;
    virtual QPoint getStartPosition() const = 0;
    // The diagram in the mermaid language, empty if mermaid does not have this type of diagram
    virtual QString toMermaid() const;
    // Reads a diagram of this type, placed from (0, 0). Returns false if the text is not one.
    // p_rRemarks tells what has been lost.
    virtual bool fromMermaid(const QString& p_Mermaid, DiagramModel& p_rModel, QStringList& p_rRemarks) const;
    QPoint getCurrentCursorPosition() const;

    void registerDiagramListener(I_DiagramListener* listener);

    // I_Undoable
    virtual void undo();
    virtual void redo();

    // Notification that something happened
    void changed(I_GraphicsItem* p_WhoChanged);

    // Access to Diagram content
    QList<I_Connector*> getAllConnectors() const;
    virtual QList<I_Selectable*> getAllSelectables(bool p_recursive=false) const;

    // User inputs and usability
    void deletePressed();
    void escapePressed();
    int printPressed(QString p_OutputFile);
    // Returns false if the diagram can't be exported, the user is then told why
    bool exportToMermaid(const QString& p_OutputFile) const;
    // Adds the diagram to the current one, below it. Returns false if the text is not a diagram of this type.
    bool importMermaid(const QString& p_Mermaid, QStringList& p_rRemarks);
    void copyPressed();
    void pastePressed();
    void selectToolByID(unsigned short p_ID);
    void selectNextTool();
    void selectPreviousTool();
    void mousePressEvent(QGraphicsSceneMouseEvent* p_Event);
    void mouseMoveEvent(QGraphicsSceneMouseEvent* p_Event);

    // View management
    void registerDiagramView(DiagramGraphicsView* p_View);
    DiagramGraphicsView* getView();
    void showDiagram();
    void setUnfocused();
    void setCurrentPosition(QPointF p_Position);

    // I_ToolSwitchListener
    void toolChanged();

    // I_ToolListener
    void addSelectable(I_Selectable* p_Selectable);
    void addConnectable(I_Connectable* p_Connectable);
    void addContainer(I_ContainersContainer* p_Container);
    void addConnector(I_Connector* p_Connector);
    void deleteConnectorAt(unsigned int p_ConnectableNumber);
    void deleteConnectableConnections(I_Connectable* p_Connectable);
    bool isConnectableContainerAtPos(QPoint p_Pos) const {return true;}

    // I_Serializable
    void fromJson(const QJsonObject& p_Json);

    // Creates the items of a model, in addition to the current ones.
    // They get their own data: the ones of p_Model are not shared with the diagram.
    // Returns the names of what this diagram already has for mermaid, for which the one of p_Model is ignored.
    QStringList addContent(const DiagramModel& p_Model);

    /**
     * Find into diagram feature
    **/
    QStringList getDiagramTypes();

    // FindCongigurationListener
    QStringList getFieldsOfType(QString p_Type);
    QStringList getAllDataOfTypeAndField(QString p_Type, QString p_Field);
    void focusOnItem(QString p_Type, QString p_Field,
                     QString p_Data, unsigned short p_findOffset,
                     bool p_Select = false, bool p_CaseSensitive = true);
    void findConfigurationValidated(QString p_Type,
                                    QString p_Field,
                                    QString p_Data,
                                    unsigned int p_selectionOffset);
    void findConfigurationCanceled();
    /**
     * End of find feature
    **/

    void clearAll();

protected:
    // I_ConnectableContainer
    void fillModel(DiagramModel& p_rModel) const;

private:
    void rerouteConnections();
    I_ContainerGraphicsItem* getContainerAtPos(QPoint p_Pos);
    // A connector cannot exist without both of the items it connects
    bool areConnectorEndsKnown(const ConnectorModel& p_Connector) const;
    // Calls p_Create for each item to create, with the tool which is able to do it.
    // Connectors come after the items they connect.
    void createItems(const DiagramModel& p_Model,
                     const std::function<void(I_Tool*, const ItemModel&)>& p_Create);
    void pasteContent(const DiagramModel& p_Model,
                      const QPoint& p_MiddlePointToPaste);

    // Data
    QList<I_Connector*> m_Connectors;
    // What the diagram has in mermaid and is not displayed
    QJsonObject m_Mermaid;

    // View control
    DiagramGraphicsView* m_View;
    bool m_isFocused;
    QPointF m_CurrentPosition;
    bool m_isFirstDisplay;
    QPointF m_CurrentCursorPosition;

    I_DiagramListener* m_Listener;
};

#endif // I_DIAGRAMCONTAINER_H
