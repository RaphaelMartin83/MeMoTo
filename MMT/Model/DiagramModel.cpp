#include <QJsonArray>

#include <Model/ChoiceModel.h>
#include <Model/CircleStateModel.h>
#include <Model/ClassModel.h>
#include <Model/ConnectorModel.h>
#include <Model/EntryStateModel.h>
#include <Model/ExternalClassModel.h>
#include <Model/GeneralizationModel.h>
#include <Model/ItemTypes.h>
#include <Model/OwnershipModel.h>
#include <Model/StateModel.h>
#include <Model/TransitionModel.h>

#include "DiagramModel.h"

void DiagramModel::add(const QString& p_Type, const Item& p_Item)
{
    m_Items[p_Type].append(p_Item);
}

QStringList DiagramModel::getTypes() const
{
    return m_Items.keys();
}
QList<DiagramModel::Item> DiagramModel::getItems(const QString& p_Type) const
{
    return m_Items.value(p_Type);
}
bool DiagramModel::isEmpty() const
{
    return m_Items.isEmpty();
}

void DiagramModel::translate(const QPoint& p_Offset)
{
    for( const QList<Item>& i_items: m_Items )
    {
        for( const Item& i_item: i_items )
        {
            i_item->m_Position += p_Offset;

            ContainerModel* l_Container = dynamic_cast<ContainerModel*>(i_item.get());
            if( nullptr != l_Container )
            {
                l_Container->m_Contained.translate(p_Offset);
            }

            ConnectorModel* l_Connector = dynamic_cast<ConnectorModel*>(i_item.get());
            if( nullptr != l_Connector )
            {
                for( QPoint& i_point: l_Connector->m_ForcedPath )
                {
                    i_point += p_Offset;
                }
            }
        }
    }
}

QJsonObject DiagramModel::toJson() const
{
    QJsonObject l_Ret;

    for( const QString& i_type: m_Items.keys() )
    {
        QJsonArray l_Array;
        for( const Item& i_item: m_Items[i_type] )
        {
            l_Array.append(i_item->toJson());
        }
        l_Ret.insert(i_type, l_Array);
    }

    return l_Ret;
}
void DiagramModel::fromJson(const QJsonObject& p_Json)
{
    m_Items.clear();

    for( const QString& i_type: p_Json.keys() )
    {
        for( const QJsonValue& i_json: p_Json[i_type].toArray() )
        {
            const Item l_Item = DiagramModel::createItem(i_type);
            if( nullptr != l_Item )
            {
                l_Item->fromJson(i_json.toObject());
                this->add(i_type, l_Item);
            }
        }
    }
}

template <class MODEL> static DiagramModel::Item create()
{
    return std::make_shared<MODEL>();
}

DiagramModel::Item DiagramModel::createItem(const QString& p_Type)
{
    static const QMap<QString, Item(*)()> s_Creators{
        {ItemTypes::STATE, create<StateModel>},
        {ItemTypes::CLASS, create<ClassModel>},
        {ItemTypes::EXTERNAL_CLASS, create<ExternalClassModel>},
        {ItemTypes::CHOICE, create<ChoiceModel>},
        {ItemTypes::INITIAL_STATE, create<CircleStateModel>},
        {ItemTypes::ENTRY_STATE, create<EntryStateModel>},
        {ItemTypes::TRANSITION, create<TransitionModel>},
        {ItemTypes::GENERALIZATION, create<GeneralizationModel>},
        {ItemTypes::IMPLEMENTATION, create<ConnectorModel>},
        {ItemTypes::AGGREGATION, create<OwnershipModel>},
        {ItemTypes::COMPOSITION, create<OwnershipModel>}};

    const auto l_Creator = s_Creators.value(p_Type, nullptr);

    return (nullptr != l_Creator) ? l_Creator() : nullptr;
}
