#include <CommonGraphics/ConfigWidget.h>
#include <ConfigurationContexts/OwnershipConfiguration.h>
#include <GraphicsItems/I_OwnershipGraphicsItem.h>

I_OwnershipGraphicsItem::I_OwnershipGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            OwnershipModel* p_Model,
            const RelationStyle& p_Style):
    I_RelationGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, p_Model, p_Style)
  , m_Model(p_Model)
{
}

I_OwnershipGraphicsItem::I_OwnershipGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath,
            OwnershipModel* p_Model,
            const RelationStyle& p_Style):
    I_RelationGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, p_ForcedPath, p_Model, p_Style)
  , m_Model(p_Model)
{
}

I_OwnershipGraphicsItem::I_OwnershipGraphicsItem(
            const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container,
            OwnershipModel* p_Model,
            const RelationStyle& p_Style):
    I_RelationGraphicsItem(p_JsonObject, p_Container, p_Model, p_Style)
  , m_Model(p_Model)
{
}

void I_OwnershipGraphicsItem::setAttributeNames(QList<QString> p_AttributeNames)
{
    m_Model->m_AttributeNames = p_AttributeNames;
    this->refreshDisplay();
}

const QList<QString>& I_OwnershipGraphicsItem::getAttributesNames() const
{
    return m_Model->m_AttributeNames;
}

// I_Selectable
QStringList I_OwnershipGraphicsItem::getSearchFields() const
{
    QStringList l_Ret;

    l_Ret.append("Attributes names");

    return l_Ret;
}
QString I_OwnershipGraphicsItem::getDataFromField(const QString& p_FieldName) const
{
    QString l_Ret;

    if( "Attributes names" == p_FieldName )
    {
        for( unsigned short i_attributes = 0U; i_attributes < m_Model->m_AttributeNames.count(); i_attributes++ )
        {
            l_Ret += m_Model->m_AttributeNames[i_attributes] + ';';
        }
    }

    return l_Ret;
}

// I_Configurable
void I_OwnershipGraphicsItem::openConfiguration()
{
    OwnershipConfiguration& l_Config = this->getConfig<OwnershipConfiguration>();
    this->fillConfiguration(l_Config);
    l_Config.setAttributes(m_Model->m_AttributeNames);

    ConfigWidget::open(&l_Config);
}
void I_OwnershipGraphicsItem::applyConfiguration()
{
    const OwnershipConfiguration& l_Config = this->getConfig<OwnershipConfiguration>();
    this->readConfiguration(l_Config);
    this->setAttributeNames(l_Config.getAttributes());

    this->configurationApplied();
}
