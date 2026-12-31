#include <Engine/MeMoToThemeDefinition.h>

#include <Engine/StackingDefinitions.h>
#include <Engine/I_DiagramContainer.h>

#include <GraphicsItems/StateGraphicsItem.h>
#include <CommonGraphics/ConfigWidget.h>

#include <Model/ItemTypes.h>

static const unsigned short STATE_TEXT_LABELS_HEIGHT = 15U;
const char* StateGraphicsItem::SERIALIZABLE_NAME = ItemTypes::STATE;

StateGraphicsItem::StateGraphicsItem(const QPoint& p_Pos,
                                     unsigned short p_Width,
                                     unsigned short p_Height):
    I_SquarishGraphicsItem(p_Pos, QString("State"), p_Width, p_Height, new StateModel())
  , m_Model(this->getModelAs<StateModel>())
{
    m_EntryActionGraphicsItem = new QGraphicsTextItem(m_Model->m_EntryAction);
    this->addToGroup(m_EntryActionGraphicsItem);

    m_ExitActionGraphicsItem = new QGraphicsTextItem(m_Model->m_ExitAction);
    this->addToGroup(m_ExitActionGraphicsItem);

    m_StereotypeGraphicsItem = new QGraphicsTextItem(m_Model->m_Stereotype);
    this->addToGroup(m_StereotypeGraphicsItem);

    m_DescriptionGraphicsItem = new QGraphicsTextItem(m_Model->m_Description.join('\n'));
    this->addToGroup(m_DescriptionGraphicsItem);

    StateGraphicsItem::refreshDisplay();
}

StateGraphicsItem::StateGraphicsItem(const QJsonObject& p_JSonObject):
    I_SquarishGraphicsItem(p_JSonObject, new StateModel())
  , m_Model(this->getModelAs<StateModel>())
{
    m_EntryActionGraphicsItem = new QGraphicsTextItem(m_Model->m_EntryAction);
    this->addToGroup(m_EntryActionGraphicsItem);

    m_ExitActionGraphicsItem = new QGraphicsTextItem(m_Model->m_ExitAction);
    this->addToGroup(m_ExitActionGraphicsItem);

    m_StereotypeGraphicsItem = new QGraphicsTextItem(m_Model->m_Stereotype);
    this->addToGroup(m_StereotypeGraphicsItem);

    m_DescriptionGraphicsItem = new QGraphicsTextItem(m_Model->m_Description.join('\n'));
    this->addToGroup(m_DescriptionGraphicsItem);

    // Content
    this->setEntryAction(m_Model->m_EntryAction);
    this->setExitAction(m_Model->m_ExitAction);
    this->setStereotype(m_Model->m_Stereotype);
    m_DescriptionGraphicsItem->setPlainText(m_Model->m_Description.join('\n'));

    StateGraphicsItem::refreshDisplay();
}

StateGraphicsItem::~StateGraphicsItem()
{
    this->removeFromGroup(m_EntryActionGraphicsItem);
    delete m_EntryActionGraphicsItem;

    this->removeFromGroup(m_ExitActionGraphicsItem);
    delete m_ExitActionGraphicsItem;

    this->removeFromGroup(m_StereotypeGraphicsItem);
    delete m_StereotypeGraphicsItem;

    this->removeFromGroup(m_DescriptionGraphicsItem);
    delete m_DescriptionGraphicsItem;
}

void StateGraphicsItem::setEntryAction(const QString& p_EntryAction)
{
    m_Model->m_EntryAction = p_EntryAction;
    if("" != m_Model->m_EntryAction)
    {
        m_EntryActionGraphicsItem->setPlainText("-> " + m_Model->m_EntryAction);
    }
    else
    {
        m_EntryActionGraphicsItem->setPlainText(m_Model->m_EntryAction);
    }
}
const QString& StateGraphicsItem::getEntryAction() const
{
    return m_Model->m_EntryAction;
}

void StateGraphicsItem::setExitAction(const QString& p_ExitAction)
{
    m_Model->m_ExitAction = p_ExitAction;
    if("" != m_Model->m_ExitAction)
    {
        m_ExitActionGraphicsItem->setPlainText("<- " + m_Model->m_ExitAction);
    }
    else
    {
        m_ExitActionGraphicsItem->setPlainText(m_Model->m_ExitAction);
    }
}
const QString& StateGraphicsItem::getExitAction() const
{
    return m_Model->m_ExitAction;
}

void StateGraphicsItem::setStereotype(const QString& p_Stereotype)
{
    m_Model->m_Stereotype = p_Stereotype;
    m_StereotypeGraphicsItem->setPlainText(m_Model->m_Stereotype);
}
const QString& StateGraphicsItem::getStereotype() const
{
    return m_Model->m_Stereotype;
}

void StateGraphicsItem::setDescription(const QStringList& p_Description)
{
    m_Model->m_Description = p_Description;
    m_DescriptionGraphicsItem->setPlainText(m_Model->m_Description.join('\n'));
}
const QStringList& StateGraphicsItem::getDescription() const
{
    return m_Model->m_Description;
}

void StateGraphicsItem::refreshDisplay()
{
    I_SquarishGraphicsItem::refreshDisplay();

    m_EntryActionGraphicsItem->setPos(this->getPos().x() - this->getWidth()/2,
                                      this->getPos().y() - this->getHeight()/2 + STATE_TEXT_LABELS_HEIGHT*2);
    m_EntryActionGraphicsItem->setDefaultTextColor(TEXT_GRAPHICS_COLOR);
    m_ExitActionGraphicsItem->setPos(this->getPos().x() - this->getWidth()/2,
                                     this->getPos().y() - this->getHeight()/2 + (STATE_TEXT_LABELS_HEIGHT*3));
    m_ExitActionGraphicsItem->setDefaultTextColor(TEXT_GRAPHICS_COLOR);
    m_StereotypeGraphicsItem->setPos(this->getPos().x() - this->getWidth()/2,
                                     this->getPos().y() - this->getHeight()/2 + (STATE_TEXT_LABELS_HEIGHT*4));
    m_StereotypeGraphicsItem->setDefaultTextColor(TEXT_GRAPHICS_COLOR);
    m_DescriptionGraphicsItem->setPos(this->getPos().x() - this->getWidth()/2,
                                      this->getPos().y() - this->getHeight()/2 + (STATE_TEXT_LABELS_HEIGHT*5));
    m_DescriptionGraphicsItem->setDefaultTextColor(TEXT_GRAPHICS_COLOR);

    this->setZValue(getDepthFromPlan(this->getPlan()));
}

QString StateGraphicsItem::getConnectableType() const
{
    return ConnectableTypes::STATE;
}

void StateGraphicsItem::select()
{
    I_SquarishGraphicsItem::select();

    if( this->isFullySelected() )
    {
        this->openConfiguration();
    }
}
void StateGraphicsItem::select(QPoint p_Pos)
{
    I_SquarishGraphicsItem::select(p_Pos);

    if( this->isFullySelected() )
    {
        this->openConfiguration();
    }
}

void StateGraphicsItem::unselect()
{
    I_SquarishGraphicsItem::unselect();

    this->closeConfiguration();
}

QString StateGraphicsItem::getSelectableType() const
{
    return SERIALIZABLE_NAME;
}
QStringList StateGraphicsItem::getSearchFields() const
{
    QStringList l_Ret;

    l_Ret.append("Name");
    l_Ret.append("EntryAction");
    l_Ret.append("ExitAction");
    l_Ret.append("Stereotype");
    l_Ret.append("Description");

    return l_Ret;
}
QString StateGraphicsItem::getDataFromField(const QString& p_FieldName) const
{
    QString l_Ret;

    if( "Name" == p_FieldName )
    {
        l_Ret = this->getName();
    }
    else if( "EntryAction" == p_FieldName )
    {
        l_Ret = this->getEntryAction();
    }
    else if( "ExitAction" == p_FieldName )
    {
        l_Ret = this->getExitAction();
    }
    else if( "Stereotype" == p_FieldName )
    {
        l_Ret = this->getStereotype();
    }
    else if( "Description" == p_FieldName )
    {
        l_Ret = this->getDescription().join('\n');
    }

    return l_Ret;
}

void StateGraphicsItem::openConfiguration()
{
    this->getConfig<StateConfiguration>().registerDiagram(this->getDiagramContainer());
    this->getConfig<StateConfiguration>().setListener(this->getSelectableType(), this->getID());

    // initializes module with parameters
    this->getConfig<StateConfiguration>().setName(this->getName());
    this->getConfig<StateConfiguration>().setEntryAction(m_Model->m_EntryAction);
    this->getConfig<StateConfiguration>().setExitAction(m_Model->m_ExitAction);
    this->getConfig<StateConfiguration>().setStereotype(m_Model->m_Stereotype);
    this->getConfig<StateConfiguration>().setDescription(m_Model->m_Description);
    this->getConfig<StateConfiguration>().setColor(this->getColorName());

    // Let's rock
    ConfigWidget::open(&this->getConfig<StateConfiguration>());
}
void StateGraphicsItem::applyConfiguration()
{
    this->setName(this->getConfig<StateConfiguration>().getName());
    this->setEntryAction(this->getConfig<StateConfiguration>().getEntryAction());
    this->setExitAction(this->getConfig<StateConfiguration>().getExitAction());
    this->setStereotype(this->getConfig<StateConfiguration>().getStereotype());
    this->setDescription(this->getConfig<StateConfiguration>().getDescription());
    this->setColor(this->getConfig<StateConfiguration>().getColor());

    this->getDiagramContainer()->changed(this);

    this->closeConfiguration();
}

void StateGraphicsItem::fromJson(const QJsonObject& p_Json)
{
    I_SquarishGraphicsItem::fromJson(p_Json);

    this->setEntryAction(m_Model->m_EntryAction);
    this->setExitAction(m_Model->m_ExitAction);
    this->setStereotype(m_Model->m_Stereotype);
    m_DescriptionGraphicsItem->setPlainText(m_Model->m_Description.join('\n'));

    this->refreshDisplay();
}

QString StateGraphicsItem::getSerializableName() const
{
    return SERIALIZABLE_NAME;
}
