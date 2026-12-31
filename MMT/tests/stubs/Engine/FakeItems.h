#ifndef FAKEITEMS_H
#define FAKEITEMS_H

// Minimal implementations of the Engine interfaces, for the tests linked with the product

#include <CommonGraphics/HandleGraphicsItem.h>
#include <Engine/I_Connectable.h>
#include <Engine/I_Connector.h>
#include <Engine/I_ContainerGraphicsItem.h>
#include <Engine/I_ToolSwitcherListener.h>

// A rectangle with one handle in the middle of each side and one on each corner
template <class INTERFACE> class FakeItem: public INTERFACE
{
public:
    FakeItem(const QPoint& p_Pos, int p_Size = 200, const QString& p_Type = "Fake"):
        INTERFACE(p_Pos)
      , m_Size(p_Size)
      , m_Type(p_Type)
    {
        this->buildHandles();
    }
    ~FakeItem()
    {
        qDeleteAll(m_Handles);
        if( nullptr != m_DeleteCount )
        {
            (*m_DeleteCount)++;
        }
    }

    QPoint handlePos(eConnectDirection p_Direction) const
    {
        const int l_Half = m_Size/2;
        QPoint l_Ret = this->getPos();
        switch(p_Direction)
        {
        case eConnectionDirection_Left:     return l_Ret + QPoint(-l_Half, 0);
        case eConnectionDirection_Right:    return l_Ret + QPoint(l_Half, 0);
        case eConnectionDirection_Top:      return l_Ret + QPoint(0, -l_Half);
        case eConnectionDirection_Bottom:   return l_Ret + QPoint(0, l_Half);
        case eConnectionDirection_TopLeft:  return l_Ret + QPoint(-l_Half, -l_Half);
        case eConnectionDirection_TopRight: return l_Ret + QPoint(l_Half, -l_Half);
        case eConnectionDirection_BotLeft:  return l_Ret + QPoint(-l_Half, l_Half);
        case eConnectionDirection_BotRight: return l_Ret + QPoint(l_Half, l_Half);
        default:                            return l_Ret;
        }
    }

    // I_GraphicsItem
    virtual void refreshDisplay()
    {
        m_refreshCount++;
        this->buildHandles();
    }

    // I_Selectable
    virtual void select() { m_isFullySelected = true; }
    virtual void select(QPoint p_Pos)
    {
        m_SelectedAt.append(p_Pos);
        m_isFullySelected = true;
    }
    virtual void unselect()
    {
        m_unselectCount++;
        m_isFullySelected = false;
        m_isPartlySelected = false;
    }
    virtual void move(QPoint p_Pos)
    {
        m_MovedTo.append(p_Pos);
        this->setPos(p_Pos);
    }
    virtual bool isItYou(QPoint p_Pos) const { return this->getCollisionRectangle().contains(p_Pos); }
    virtual bool isSelected() const { return m_isFullySelected || m_isPartlySelected; }
    virtual bool isFullySelected() const { return m_isFullySelected; }
    virtual QPoint getFocusPosition() const { return this->getPos(); }
    virtual QString getSelectableType() const { return m_Type; }
    virtual QStringList getSearchFields() const { return QStringList("Name"); }
    virtual QString getDataFromField(const QString& p_FieldName) const
    {
        return ("Name" == p_FieldName) ? m_Name : QString();
    }
    virtual QRect getCollisionRectangle() const
    {
        return QRect(this->getPos() - QPoint(m_Size/2, m_Size/2), QSize(m_Size, m_Size));
    }

    // I_Connectable
    virtual QString getConnectableType() const { return m_Type; }
    virtual QList<I_ConnectionHandle*> getConnectableHandles() const
    {
        return QList<I_ConnectionHandle*>(m_Handles.begin(), m_Handles.end());
    }
    virtual QString getConnectableName() const { return m_Name; }

    // I_Serializable
    virtual void fromJson(const QJsonObject& p_Json) { INTERFACE::fromJson(p_Json); }
    virtual QString getSerializableName() const { return m_Type + "s"; }

    // What happened to the item
    QList<QPoint> m_SelectedAt;
    QList<QPoint> m_MovedTo;
    unsigned int m_unselectCount = 0U;
    unsigned int m_refreshCount = 0U;
    unsigned int* m_DeleteCount = nullptr;

    // Configures the item
    int m_Size;
    QString m_Type;
    QString m_Name;
    bool m_isFullySelected = false;
    bool m_isPartlySelected = false;

private:
    void buildHandles()
    {
        qDeleteAll(m_Handles);
        m_Handles.clear();
        for( int i_dir = eConnectionDirection_Left; i_dir < eConnectionDirection_Max; i_dir++ )
        {
            const eConnectDirection l_Direction = static_cast<eConnectDirection>(i_dir);
            m_Handles.append(new HandleGraphicsItem(this->handlePos(l_Direction), l_Direction));
        }
    }

    QList<HandleGraphicsItem*> m_Handles;
};

typedef FakeItem<I_Selectable> FakeSelectable;
typedef FakeItem<I_Connectable> FakeConnectable;

class FakeContainer: public FakeItem<I_ContainerGraphicsItem>
{
public:
    FakeContainer(const QPoint& p_Pos, int p_Size = 400):
        FakeItem<I_ContainerGraphicsItem>(p_Pos, p_Size, "FakeContainer")
    {
    }
    virtual void resizeToFitContent() { m_resizeCount++; }

    unsigned int m_resizeCount = 0U;
};

class FakeConnectorBase: public I_Connector
{
public:
    FakeConnectorBase(const QPoint& p_Pos) { Q_UNUSED(p_Pos); }

    virtual bool needReroute() const { return m_needReroute; }
    virtual void reroute() { m_rerouteCount++; }
    virtual const I_Connectable* const getConnectFrom() const { return nullptr; }
    virtual void setConnectFrom(const I_Connectable*) {}
    virtual const I_Connectable* const getConnectTo() const { return nullptr; }
    virtual void setConnectTo(const I_Connectable*) {}

    bool m_needReroute = false;
    unsigned int m_rerouteCount = 0U;
};
typedef FakeItem<FakeConnectorBase> FakeConnector;

// Target of the tools, not a diagram
class FakeToolListener: public I_ToolSwitcherListener
{
public:
    virtual void addConnector(I_Connector* p_Connector) { m_Added.append(p_Connector); }
    virtual void changed(I_GraphicsItem*) { m_changedCount++; }
    virtual void toolChanged() { m_toolChangedCount++; }
    virtual QList<I_Connector*> getAllConnectors() const { return m_Connectors; }
    virtual void fromJson(const QJsonObject& p_Json) { m_LastJson = p_Json; }
    virtual QString getSerializableName() const { return "FakeToolListener"; }

    QList<I_Connector*> m_Added;
    QList<I_Connector*> m_Connectors;
    QJsonObject m_LastJson;
    unsigned int m_changedCount = 0U;
    unsigned int m_toolChangedCount = 0U;
};

#endif // FAKEITEMS_H
