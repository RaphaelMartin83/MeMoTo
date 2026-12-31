#include <GraphicsItems/RegionGraphicsItem.h>

#include <Model/ItemTypes.h>

static const unsigned short DEFAULT_REGION_SIZE = 280U;

const char* RegionGraphicsItem::SERIALIZABLE_NAME = ItemTypes::REGION;

RegionGraphicsItem::RegionGraphicsItem(const QPoint& p_Pos):
    I_SquarishGraphicsItem(p_Pos, "", DEFAULT_REGION_SIZE, DEFAULT_REGION_SIZE)
{
    this->displayAsFrame();
}

RegionGraphicsItem::RegionGraphicsItem(const QJsonObject& p_Json):
    I_SquarishGraphicsItem(p_Json)
{
    this->displayAsFrame();
}

QString RegionGraphicsItem::getConnectableType() const
{
    return ConnectableTypes::REGION;
}
bool RegionGraphicsItem::wouldYouConnect(QPoint p_Pos) const
{
    return false;
}

QString RegionGraphicsItem::getSelectableType() const
{
    return SERIALIZABLE_NAME;
}
QStringList RegionGraphicsItem::getSearchFields() const
{
    return QStringList("ID");
}
QString RegionGraphicsItem::getDataFromField(const QString& p_FieldName) const
{
    return ("ID" == p_FieldName) ? this->getID().toString() : "";
}

QString RegionGraphicsItem::getSerializableName() const
{
    return SERIALIZABLE_NAME;
}
