#ifndef I_GRAPHICSITEM_H
#define I_GRAPHICSITEM_H

#include <QPoint>
#include <QGraphicsItem>
#include <QVector2D>
#include <QUuid>

#include <memory>

#include <Model/ItemModel.h>

#include "StackingDefinitions.h"
#include "GridReferential.h"

#include "I_Serializable.h"

class I_DiagramContainer;

class I_GraphicsItem:
        public QGraphicsItemGroup,
        public I_Serializable
{
public:
    // p_Model holds the data of the item, which becomes responsible for its memory.
    // Items which have nothing more than an ID and a position do not have to give one.
    I_GraphicsItem(const QPoint& p_Pos, bool p_byPassGrid=false, ItemModel* p_Model=nullptr):
        m_Plan(MAX_PLAN)
      , m_Model((nullptr != p_Model) ? p_Model : new ItemModel())
    {
        m_Model->m_Position = p_byPassGrid?p_Pos:GridReferential::getPointOnGrid(p_Pos);
    }
    I_GraphicsItem(const QJsonObject& p_JSon, ItemModel* p_Model=nullptr):
        m_Plan(MAX_PLAN)
      , m_Model((nullptr != p_Model) ? p_Model : new ItemModel())
    {
        I_GraphicsItem::fromJson(p_JSon);
    }

    virtual const ItemModel& getModel() const
    {
        return *m_Model;
    }
    // To make the model part of the one of a diagram
    std::shared_ptr<ItemModel> shareModel() const
    {
        // Some items only update their model at this moment
        this->getModel();

        return m_Model;
    }

    // I_Serializable
    virtual QJsonObject toJson() const
    {
        return this->getModel().toJson();
    }
    virtual void fromJson(const QJsonObject& p_Json)
    {
        m_Model->fromJson(p_Json);
    }

    virtual QPoint getPos() const
    {
        return m_Model->m_Position;
    }
    virtual void setPos(const QPoint& p_Pos, bool p_byPassGrid = false)
    {
        QPoint l_Before = this->getPos();
        if( !p_byPassGrid )
        {
            m_Model->m_Position = GridReferential::getPointOnGrid(p_Pos);
        }
        else
        {
            m_Model->m_Position = p_Pos;
        }
        QPoint l_After = this->getPos();

        this->moveChildren(l_Before, l_After);

        this->refreshDisplay();
    }
    // Moves the item only: its children stay where they are, and display is not refreshed
    void setPosWithoutChildren(const QPoint& p_Pos)
    {
        m_Model->m_Position = p_Pos;
    }
    virtual void moveChildren(const QPoint& p_Before,
                              const QPoint& p_After) {}

    virtual unsigned int getPlan() const
    {
        return m_Plan;
    }
    virtual void setPlan(unsigned int p_Plan)
    {
        m_Plan = p_Plan;
        this->refreshDisplay();
    }

    virtual void refreshDisplay() = 0;

    virtual void translate(int p_dx, int p_dy)
    {
        QPoint l_Pos = this->getPos();

        l_Pos.setX(l_Pos.x() + p_dx);
        l_Pos.setY(l_Pos.y() + p_dy);

        this->setPos(l_Pos);
    }

    void registerDiagramContainer(I_DiagramContainer* p_Container)
    {
        m_Container = p_Container;
    }
    I_DiagramContainer* getDiagramContainer() const
    {
        return m_Container;
    }

    QUuid getID() const
    {
        return m_Model->m_ID;
    }
    void setID(const QString& p_StringID)
    {
        m_Model->m_ID = QUuid::fromString(p_StringID);
    }
    void rerollID()
    {
        m_Model->m_ID = QUuid::createUuid();
    }

protected:
    // Gives its model to an item, with the type it has been built with
    template <class MODEL> MODEL* getModelAs() const
    {
        MODEL* l_Model = dynamic_cast<MODEL*>(m_Model.get());
        Q_ASSERT(nullptr != l_Model);

        return l_Model;
    }

private:
    unsigned int m_Plan;
    std::shared_ptr<ItemModel> m_Model;

    I_DiagramContainer* m_Container = nullptr;
};

#endif // I_GRAPHICSITEM_H
