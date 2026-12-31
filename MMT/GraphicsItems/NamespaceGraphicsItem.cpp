#include <CommonGraphics/ConfigWidget.h>
#include <ConfigurationContexts/NamespaceConfiguration.h>
#include <Engine/I_DiagramContainer.h>
#include <GraphicsItems/NamespaceGraphicsItem.h>

#include <Model/ItemTypes.h>

static const unsigned short DEFAULT_NAMESPACE_SIZE = 480U;
static const QColor DEFAULT_NAMESPACE_COLOR("lavender");

const char* NamespaceGraphicsItem::SERIALIZABLE_NAME = ItemTypes::NAMESPACE;

NamespaceGraphicsItem::NamespaceGraphicsItem(const QPoint& p_Pos):
    I_SquarishGraphicsItem(p_Pos, "Namespace", DEFAULT_NAMESPACE_SIZE, DEFAULT_NAMESPACE_SIZE)
{
    this->setDefaultColor(DEFAULT_NAMESPACE_COLOR);
    this->setColor(DEFAULT_NAMESPACE_COLOR);
}

NamespaceGraphicsItem::NamespaceGraphicsItem(const QJsonObject& p_Json):
    I_SquarishGraphicsItem(p_Json)
{
    this->setDefaultColor(DEFAULT_NAMESPACE_COLOR);
}

QString NamespaceGraphicsItem::getConnectableType() const
{
    return ConnectableTypes::NAMESPACE;
}
bool NamespaceGraphicsItem::wouldYouConnect(QPoint p_Pos) const
{
    return false;
}

void NamespaceGraphicsItem::select()
{
    I_SquarishGraphicsItem::select();

    this->openConfiguration();
}
void NamespaceGraphicsItem::select(QPoint p_Pos)
{
    I_SquarishGraphicsItem::select(p_Pos);

    if( this->isFullySelected() )
    {
        this->openConfiguration();
    }
}
void NamespaceGraphicsItem::unselect()
{
    I_SquarishGraphicsItem::unselect();

    this->closeConfiguration();
}
QString NamespaceGraphicsItem::getSelectableType() const
{
    return SERIALIZABLE_NAME;
}
QStringList NamespaceGraphicsItem::getSearchFields() const
{
    return QStringList("Name");
}
QString NamespaceGraphicsItem::getDataFromField(const QString& p_FieldName) const
{
    return ("Name" == p_FieldName) ? this->getName() : "";
}

void NamespaceGraphicsItem::openConfiguration()
{
    NamespaceConfiguration& l_Config = this->getConfig<NamespaceConfiguration>();
    l_Config.registerDiagram(this->getDiagramContainer());
    l_Config.setListener(this->getSelectableType(), this->getID());
    l_Config.setName(this->getName());
    l_Config.setColor(this->getColorName());

    ConfigWidget::open(&l_Config);
}
void NamespaceGraphicsItem::applyConfiguration()
{
    this->setName(this->getConfig<NamespaceConfiguration>().getName());
    this->setColor(this->getConfig<NamespaceConfiguration>().getColor());

    this->getDiagramContainer()->changed(this);

    this->closeConfiguration();
}

QString NamespaceGraphicsItem::getSerializableName() const
{
    return SERIALIZABLE_NAME;
}
