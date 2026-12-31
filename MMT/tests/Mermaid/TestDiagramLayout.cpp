#include <TestDiagramLayout.h>

#include <QRandomGenerator>

#include <Mermaid/DiagramLayout.h>
#include <Model/ChoiceModel.h>
#include <Model/CircleStateModel.h>
#include <Model/ClassModel.h>
#include <Model/GeneralizationModel.h>
#include <Model/ItemTypes.h>
#include <Model/NoteModel.h>
#include <Model/RectangleModel.h>
#include <Model/StateModel.h>
#include <Model/TransitionModel.h>

QTEST_APPLESS_MAIN(TestDiagramLayout)

static const int s_Grid = 20;
static const int s_ContainerMargin = 100;

static std::shared_ptr<StateModel> addState(DiagramModel& p_rModel, const QString& p_Name = "State")
{
    std::shared_ptr<StateModel> l_Ret = std::make_shared<StateModel>();
    l_Ret->m_Name = p_Name;
    p_rModel.add(ItemTypes::STATE, l_Ret);
    return l_Ret;
}
static std::shared_ptr<TransitionModel> addTransition(DiagramModel& p_rModel, const DiagramModel::Item& p_From, const DiagramModel::Item& p_To)
{
    std::shared_ptr<TransitionModel> l_Ret = std::make_shared<TransitionModel>();
    l_Ret->m_From.m_ItemID = p_From->m_ID;
    l_Ret->m_To.m_ItemID = p_To->m_ID;
    p_rModel.add(ItemTypes::TRANSITION, l_Ret);
    return l_Ret;
}

static QRect getArea(const ItemModel& p_Item)
{
    QSize l_Size;
    if( const BoxModel* l_Box = dynamic_cast<const BoxModel*>(&p_Item) )
    {
        l_Size = QSize(l_Box->m_Width, l_Box->m_Height);
    }
    else if( const ChoiceModel* l_Choice = dynamic_cast<const ChoiceModel*>(&p_Item) )
    {
        l_Size = QSize(l_Choice->m_Width, l_Choice->m_Height);
    }
    else if( const CircleStateModel* l_Circle = dynamic_cast<const CircleStateModel*>(&p_Item) )
    {
        l_Size = QSize(l_Circle->m_Diameter, l_Circle->m_Diameter);
    }
    else if( const RectangleModel* l_Rectangle = dynamic_cast<const RectangleModel*>(&p_Item) )
    {
        l_Size = QSize(l_Rectangle->m_Width, l_Rectangle->m_Height);
    }
    return QRect(p_Item.m_Position - QPoint(l_Size.width() / 2, l_Size.height() / 2), l_Size);
}

// Where the end of the connector is. Null if there is no such handle.
static QPoint getPoint(const ConnectorModel::End& p_End, const ItemModel& p_Item)
{
    const QRect l_Area = getArea(p_Item);
    // Those with a handle every 5 pixels
    const bool l_isBox = (nullptr != dynamic_cast<const BoxModel*>(&p_Item)) || (nullptr != dynamic_cast<const RectangleModel*>(&p_Item));
    const bool l_isHorizontal = (eConnectionDirection_Top == p_End.m_Direction) || (eConnectionDirection_Bottom == p_End.m_Direction);
    const int l_length = l_isHorizontal ? l_Area.width() : l_Area.height();
    const int l_distance = l_isBox ? (5 * (p_End.m_HandleNumber + 1)) : (l_length / 2);
    if( (l_distance >= l_length) || (!l_isBox && (0U != p_End.m_HandleNumber)) )
    {
        return QPoint();
    }
    switch( p_End.m_Direction )
    {
    case eConnectionDirection_Top:
        return l_Area.topLeft() + QPoint(l_distance, 0);
    case eConnectionDirection_Bottom:
        return l_Area.topLeft() + QPoint(l_distance, l_Area.height());
    case eConnectionDirection_Left:
        return l_Area.topLeft() + QPoint(0, l_distance);
    case eConnectionDirection_Right:
        return l_Area.topLeft() + QPoint(l_Area.width(), l_distance);
    default:
        return QPoint();
    }
}

typedef QMap<QUuid, const ItemModel*> Items;

// Returns what is wrong with the items
static QString checkItems(const DiagramModel& p_Model, const QRect& p_Container, Items& p_rItems)
{
    QList<QRect> l_Areas;
    for( const QString& i_type: p_Model.getTypes() )
    {
        for( const DiagramModel::Item& i_item: p_Model.getItems(i_type) )
        {
            if( nullptr != dynamic_cast<const ConnectorModel*>(i_item.get()) )
            {
                continue;
            }
            p_rItems.insert(i_item->m_ID, i_item.get());

            const QRect l_Area = getArea(*i_item);
            for( int i_value: {l_Area.x(), l_Area.y(), i_item->m_Position.x(), i_item->m_Position.y(), l_Area.width(), l_Area.height()} )
            {
                if( 0 != (i_value % s_Grid) )
                {
                    return "not on the grid";
                }
            }
            if( l_Area.isEmpty() || (l_Area.x() < 0) || (l_Area.y() < 0) )
            {
                return "out of the diagram";
            }
            if( !p_Container.isNull() &&
                !p_Container.adjusted(s_ContainerMargin, s_ContainerMargin, -s_ContainerMargin, -s_ContainerMargin).contains(l_Area) )
            {
                return "too close to the sides of its container";
            }
            for( const QRect& i_other: l_Areas )
            {
                if( l_Area.adjusted(-s_Grid, -s_Grid, s_Grid, s_Grid).intersects(i_other) )
                {
                    return "too close to another item";
                }
            }
            l_Areas.append(l_Area);

            const ContainerModel* l_Container = dynamic_cast<const ContainerModel*>(i_item.get());
            if( nullptr != l_Container )
            {
                const QString l_Ret = checkItems(l_Container->m_Contained, l_Area, p_rItems);
                if( !l_Ret.isEmpty() )
                {
                    return l_Ret;
                }
            }
        }
    }
    return "";
}
// As Connector does it for the paths which are not forced
static QList<QPoint> getCorners(const ConnectorModel& p_Connector, const QPoint& p_From, const QPoint& p_To)
{
    if( p_Connector.m_isPathForced )
    {
        return p_Connector.m_ForcedPath;
    }
    const auto isVertical = [](const ConnectorModel::End& p_End)
    {
        return (eConnectionDirection_Top == p_End.m_Direction) || (eConnectionDirection_Bottom == p_End.m_Direction);
    };
    const QPoint l_Middle = (p_From + p_To) / 2;
    if( isVertical(p_Connector.m_From) != isVertical(p_Connector.m_To) )
    {
        return {isVertical(p_Connector.m_From) ? QPoint(p_From.x(), p_To.y()) : QPoint(p_To.x(), p_From.y())};
    }
    return isVertical(p_Connector.m_From) ? QList<QPoint>{QPoint(p_From.x(), l_Middle.y()), QPoint(p_To.x(), l_Middle.y())} :
                                            QList<QPoint>{QPoint(l_Middle.x(), p_From.y()), QPoint(l_Middle.x(), p_To.y())};
}
// Returns what is wrong with the diagram
static QString check(const DiagramModel& p_Model)
{
    Items l_Items;
    const QString l_Ret = checkItems(p_Model, QRect(), l_Items);
    if( !l_Ret.isEmpty() )
    {
        return l_Ret;
    }

    QStringList l_Ends;
    for( const QString& i_type: p_Model.getTypes() )
    {
        for( const DiagramModel::Item& i_item: p_Model.getItems(i_type) )
        {
            const ConnectorModel* l_Connector = dynamic_cast<const ConnectorModel*>(i_item.get());
            if( nullptr == l_Connector )
            {
                continue;
            }
            const ItemModel& l_FromItem = *l_Items[l_Connector->m_From.m_ItemID];
            const ItemModel& l_ToItem = *l_Items[l_Connector->m_To.m_ItemID];
            const QPoint l_From = getPoint(l_Connector->m_From, l_FromItem);
            const QPoint l_To = getPoint(l_Connector->m_To, l_ToItem);
            if( l_From.isNull() || l_To.isNull() )
            {
                return "no such handle";
            }
            if( l_Connector->m_isPathForced == l_Connector->m_ForcedPath.isEmpty() )
            {
                return "path forced without points, or the opposite";
            }
            if( l_Connector->m_From.m_ItemID == l_Connector->m_To.m_ItemID )
            {
                continue;
            }

            const QList<QPoint> l_Path = QList<QPoint>() << l_From << getCorners(*l_Connector, l_From, l_To) << l_To;
            for( int i_point = 1; i_point < l_Path.count(); i_point++ )
            {
                const QPoint l_First = l_Path[i_point - 1];
                const QPoint l_Second = l_Path[i_point];
                if( (l_First.x() != l_Second.x()) && (l_First.y() != l_Second.y()) )
                {
                    return "oblique path";
                }
                const QRect l_Line = QRect(QPoint(qMin(l_First.x(), l_Second.x()), qMin(l_First.y(), l_Second.y())),
                                           QPoint(qMax(l_First.x(), l_Second.x()), qMax(l_First.y(), l_Second.y())));
                for( const ItemModel* i_crossed: l_Items )
                {
                    // A container is only crossed to go to what is inside
                    const auto isContaining = [i_crossed](const ItemModel& p_End)
                    {
                        return (i_crossed != &p_End) && getArea(*i_crossed).contains(getArea(p_End));
                    };
                    const bool l_isContainer = isContaining(l_FromItem) || isContaining(l_ToItem);
                    if( !l_isContainer && getArea(*i_crossed).adjusted(1, 1, -1, -1).intersects(l_Line) )
                    {
                        return "path through an item";
                    }
                }
            }
        }
    }
    return "";
}
static QString arrange(DiagramModel& p_rModel)
{
    DiagramLayout().arrange(p_rModel);
    return check(p_rModel);
}

void TestDiagramLayout::empty()
{
    DiagramModel l_Model;
    QCOMPARE(arrange(l_Model), QString());
    QVERIFY(l_Model.isEmpty());
}

void TestDiagramLayout::alone()
{
    DiagramModel l_Model;
    const std::shared_ptr<StateModel> l_State = addState(l_Model);
    QCOMPARE(arrange(l_Model), QString());
    QCOMPARE(getArea(*l_State).topLeft(), QPoint(0, 0));
}

void TestDiagramLayout::goesDown()
{
    DiagramModel l_Model;
    const std::shared_ptr<StateModel> l_Last = addState(l_Model);
    const std::shared_ptr<StateModel> l_Second = addState(l_Model);
    const std::shared_ptr<CircleStateModel> l_Initial = std::make_shared<CircleStateModel>();
    l_Model.add(ItemTypes::INITIAL_STATE, l_Initial);
    addTransition(l_Model, l_Initial, l_Second);
    const std::shared_ptr<TransitionModel> l_Transition = addTransition(l_Model, l_Second, l_Last);

    QCOMPARE(arrange(l_Model), QString());
    QVERIFY(l_Initial->m_Position.y() < l_Second->m_Position.y());
    QVERIFY(l_Second->m_Position.y() < l_Last->m_Position.y());
    // Aligned, so nothing has to be forced
    QCOMPARE(l_Initial->m_Position.x(), l_Second->m_Position.x());
    QCOMPARE(l_Second->m_Position.x(), l_Last->m_Position.x());
    QCOMPARE(l_Transition->m_From.m_Direction, eConnectionDirection_Bottom);
    QCOMPARE(l_Transition->m_To.m_Direction, eConnectionDirection_Top);
    QVERIFY(!l_Transition->m_isPathForced);
}

void TestDiagramLayout::baseClassesAreAbove()
{
    DiagramModel l_Model;
    const std::shared_ptr<ClassModel> l_Child = std::make_shared<ClassModel>();
    const std::shared_ptr<ClassModel> l_Base = std::make_shared<ClassModel>();
    l_Model.add(ItemTypes::CLASS, l_Child);
    l_Model.add(ItemTypes::CLASS, l_Base);
    const std::shared_ptr<GeneralizationModel> l_Generalization = std::make_shared<GeneralizationModel>();
    l_Generalization->m_From.m_ItemID = l_Child->m_ID;
    l_Generalization->m_To.m_ItemID = l_Base->m_ID;
    l_Model.add(ItemTypes::GENERALIZATION, l_Generalization);

    QCOMPARE(arrange(l_Model), QString());
    QVERIFY(l_Base->m_Position.y() < l_Child->m_Position.y());
    QCOMPARE(l_Generalization->m_From.m_Direction, eConnectionDirection_Top);
    QCOMPARE(l_Generalization->m_To.m_Direction, eConnectionDirection_Bottom);
}

void TestDiagramLayout::sizes()
{
    // Boxes are large enough for their texts
    DiagramModel l_Model;
    const std::shared_ptr<ClassModel> l_Small = std::make_shared<ClassModel>();
    const std::shared_ptr<ClassModel> l_Big = std::make_shared<ClassModel>();
    for( int i_method = 0; i_method < 20; i_method++ )
    {
        l_Big->m_Methods.append(QString(60, 'm'));
    }
    l_Model.add(ItemTypes::CLASS, l_Small);
    l_Model.add(ItemTypes::CLASS, l_Big);
    QCOMPARE(arrange(l_Model), QString());
    QVERIFY(l_Big->m_Width > l_Small->m_Width);
    QVERIFY(l_Big->m_Height > l_Small->m_Height);

    // Unless they are hidden
    l_Big->m_isContentToHide = true;
    QCOMPARE(arrange(l_Model), QString());
    QCOMPARE(l_Big->m_Width, l_Small->m_Width);
    QCOMPARE(l_Big->m_Height, l_Small->m_Height);
}

void TestDiagramLayout::cycle()
{
    DiagramModel l_Model;
    const std::shared_ptr<StateModel> l_First = addState(l_Model);
    const std::shared_ptr<StateModel> l_Second = addState(l_Model);
    const std::shared_ptr<StateModel> l_Third = addState(l_Model);
    addTransition(l_Model, l_First, l_Second);
    addTransition(l_Model, l_Second, l_Third);
    // Goes round the second one
    const std::shared_ptr<TransitionModel> l_Back = addTransition(l_Model, l_Third, l_First);

    QCOMPARE(arrange(l_Model), QString());
    QVERIFY(l_First->m_Position.y() < l_Third->m_Position.y());
    QVERIFY(l_Back->m_isPathForced);
}

void TestDiagramLayout::severalBetweenTheSameItems()
{
    DiagramModel l_Model;
    const std::shared_ptr<StateModel> l_First = addState(l_Model);
    const std::shared_ptr<StateModel> l_Second = addState(l_Model);
    QStringList l_Handles;
    QList<std::shared_ptr<TransitionModel>> l_Transitions;
    for( int i_transition = 0; i_transition < 4; i_transition++ )
    {
        const bool l_isBack = (1 == i_transition % 2);
        l_Transitions.append(addTransition(l_Model, l_isBack ? l_Second : l_First, l_isBack ? l_First : l_Second));
    }
    QCOMPARE(arrange(l_Model), QString());
    for( const std::shared_ptr<TransitionModel>& i_transition: l_Transitions )
    {
        const ConnectorModel::End& l_Upper = (l_First->m_ID == i_transition->m_From.m_ItemID) ? i_transition->m_From : i_transition->m_To;
        l_Handles.append(QString::number(l_Upper.m_HandleNumber));
    }
    QCOMPARE(int(l_Handles.removeDuplicates()), 0);
}

void TestDiagramLayout::toItself()
{
    DiagramModel l_Model;
    const std::shared_ptr<StateModel> l_State = addState(l_Model);
    const std::shared_ptr<TransitionModel> l_First = addTransition(l_Model, l_State, l_State);
    const std::shared_ptr<TransitionModel> l_Second = addTransition(l_Model, l_State, l_State);
    QCOMPARE(arrange(l_Model), QString());
    QSet<unsigned short> l_Handles;
    for( const std::shared_ptr<TransitionModel>& i_transition: {l_First, l_Second} )
    {
        for( const ConnectorModel::End& i_end: {i_transition->m_From, i_transition->m_To} )
        {
            QCOMPARE(i_end.m_Direction, eConnectionDirection_Right);
            l_Handles.insert(i_end.m_HandleNumber);
        }
    }
    QCOMPARE(int(l_Handles.count()), 4);
}

void TestDiagramLayout::contained()
{
    DiagramModel l_Model;
    const std::shared_ptr<StateModel> l_On = addState(l_Model);
    const std::shared_ptr<StateModel> l_Off = addState(l_Model);
    const std::shared_ptr<StateModel> l_Slow = addState(l_On->m_Contained);
    const std::shared_ptr<StateModel> l_Fast = addState(l_On->m_Contained);
    const std::shared_ptr<StateModel> l_Deep = addState(l_Fast->m_Contained);
    addTransition(l_Model, l_Slow, l_Fast);
    addTransition(l_Model, l_On, l_Off);
    // Between levels
    addTransition(l_Model, l_Deep, l_Off);
    addTransition(l_Model, l_Off, l_Slow);
    addTransition(l_Model, l_Deep, l_On);
    addTransition(l_Model, l_On, l_Slow);

    QCOMPARE(arrange(l_Model), QString());
    QVERIFY(getArea(*l_On).contains(getArea(*l_Fast)));
    QVERIFY(getArea(*l_Fast).contains(getArea(*l_Deep)));
}

void TestDiagramLayout::outOfContainers()
{
    // As in doc/examples/order.mmd: the ones which go in and out would cross what is next to the border
    DiagramModel l_Model;
    const std::shared_ptr<StateModel> l_Checkout = addState(l_Model);
    const std::shared_ptr<StateModel> l_Payment = addState(l_Checkout->m_Contained);
    const std::shared_ptr<StateModel> l_Authorizing = addState(l_Checkout->m_Contained);
    const std::shared_ptr<ChoiceModel> l_Choice = std::make_shared<ChoiceModel>();
    l_Model.add(ItemTypes::CHOICE, l_Choice);
    const std::shared_ptr<StateModel> l_Cancelled = addState(l_Model);
    addTransition(l_Model, l_Payment, l_Authorizing);
    const std::shared_ptr<TransitionModel> l_Answered = addTransition(l_Model, l_Authorizing, l_Choice);
    const std::shared_ptr<TransitionModel> l_Refused = addTransition(l_Model, l_Choice, l_Payment);
    const std::shared_ptr<TransitionModel> l_Cancel = addTransition(l_Model, l_Payment, l_Cancelled);
    addTransition(l_Model, l_Choice, l_Cancelled);

    QCOMPARE(arrange(l_Model), QString());
    // Nothing in the way of this one
    QVERIFY(!l_Answered->m_isPathForced);
    QVERIFY(l_Refused->m_isPathForced);
    QVERIFY(l_Cancel->m_isPathForced);
    // Each one has its own place on the choice
    QVERIFY(l_Refused->m_From.m_Direction != l_Answered->m_To.m_Direction);
}

void TestDiagramLayout::unknownEnds()
{
    DiagramModel l_Model;
    const std::shared_ptr<StateModel> l_State = addState(l_Model);
    const std::shared_ptr<TransitionModel> l_Transition = std::make_shared<TransitionModel>();
    l_Transition->m_From.m_ItemID = l_State->m_ID;
    l_Transition->m_To.m_ItemID = QUuid::createUuid();
    l_Model.add(ItemTypes::TRANSITION, l_Transition);

    DiagramLayout().arrange(l_Model);
    QCOMPARE(getArea(*l_State).topLeft(), QPoint(0, 0));
    QVERIFY(!l_Transition->m_isPathForced);
}

void TestDiagramLayout::otherItems()
{
    DiagramModel l_Model;
    const std::shared_ptr<RectangleModel> l_Fork = std::make_shared<RectangleModel>();
    l_Model.add(ItemTypes::FORK, l_Fork);
    const std::shared_ptr<CircleStateModel> l_Final = std::make_shared<CircleStateModel>();
    l_Model.add(ItemTypes::FINAL_STATE, l_Final);
    const std::shared_ptr<NoteModel> l_Short = std::make_shared<NoteModel>();
    l_Short->m_Text = "text";
    l_Model.add(ItemTypes::NOTE, l_Short);
    const std::shared_ptr<NoteModel> l_Long = std::make_shared<NoteModel>();
    l_Long->m_Text = QString("a long line of a note\n").repeated(10);
    l_Model.add(ItemTypes::NOTE, l_Long);
    const std::shared_ptr<StateModel> l_On = addState(l_Model);
    QList<std::shared_ptr<BoxModel>> l_Regions;
    for( int i_region = 0; i_region < 2; i_region++ )
    {
        l_Regions.append(std::make_shared<BoxModel>());
        l_On->m_Contained.add(ItemTypes::REGION, l_Regions.last());
        addState(l_Regions.last()->m_Contained);
    }
    addTransition(l_Model, l_Fork, l_On);
    addTransition(l_Model, l_On, l_Final);

    QCOMPARE(arrange(l_Model), QString());
    QCOMPARE(getArea(*l_Fork).size(), QSize(160, 40));
    QCOMPARE(getArea(*l_Final).size(), QSize(80, 80));
    QCOMPARE(getArea(*l_Short).size(), QSize(160, 80));
    // Enough room for the text
    QVERIFY(l_Long->m_Height > 160);
    for( const std::shared_ptr<BoxModel>& i_region: l_Regions )
    {
        QVERIFY(getArea(*l_On).contains(getArea(*i_region)));
    }
}

void TestDiagramLayout::anyDiagram_data()
{
    // Always the same ones, so that failures can be reproduced
    QTest::addColumn<int>("seed");
    for( int i_seed = 0; i_seed < 200; i_seed++ )
    {
        QTest::addRow("%d", i_seed) << i_seed;
    }
}
void TestDiagramLayout::anyDiagram()
{
    QFETCH(int, seed);
    QRandomGenerator l_Random(seed);
    // Half of them only have states and choices
    const int l_kinds = (0 == seed % 2) ? 4 : 9;
    DiagramModel l_Model;
    QList<DiagramModel::Item> l_Items;
    QList<std::shared_ptr<ContainerModel>> l_Containers;
    const int l_count = 2 + l_Random.bounded(12);
    for( int i_item = 0; i_item < l_count; i_item++ )
    {
        const bool l_isContained = !l_Containers.isEmpty() && (0 == l_Random.bounded(4));
        DiagramModel& l_rModel = l_isContained ? l_Containers[l_Random.bounded(int(l_Containers.count()))]->m_Contained : l_Model;
        const int l_kind = l_Random.bounded(l_kinds);
        if( 0 == l_kind )
        {
            const std::shared_ptr<ChoiceModel> l_Choice = std::make_shared<ChoiceModel>();
            l_rModel.add(ItemTypes::CHOICE, l_Choice);
            l_Items.append(l_Choice);
        }
        else if( l_kind < 6 )
        {
            l_Containers.append(addState(l_rModel, QString(l_Random.bounded(40), 'n')));
            l_Items.append(l_Containers.last());
        }
        else
        {
            const QString l_Type = (6 == l_kind) ? ItemTypes::FORK : (7 == l_kind) ? ItemTypes::NOTE : ItemTypes::REGION;
            const DiagramModel::Item l_Item = DiagramModel::createItem(l_Type);
            l_rModel.add(l_Type, l_Item);
            // Nothing can be connected to a region
            const std::shared_ptr<ContainerModel> l_Region = std::dynamic_pointer_cast<ContainerModel>(l_Item);
            if( nullptr != l_Region )
            {
                l_Containers.append(l_Region);
            }
            else
            {
                l_Items.append(l_Item);
            }
        }
    }
    const int l_transitions = l_Random.bounded(2 * l_count);
    for( int i_transition = 0; i_transition < l_transitions; i_transition++ )
    {
        const int l_items = int(l_Items.count());
        if( 0 != l_items )
        {
            addTransition(l_Model, l_Items[l_Random.bounded(l_items)], l_Items[l_Random.bounded(l_items)]);
        }
    }

    QCOMPARE(arrange(l_Model), QString());
}
