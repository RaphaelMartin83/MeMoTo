#include <QPainterPath>
#include <QtMath>

#include <CommonGraphics/ConfigWidget.h>
#include <ConfigurationContexts/NoteConfiguration.h>
#include <Engine/I_DiagramContainer.h>
#include <Engine/MeMoToThemeDefinition.h>
#include <GraphicsItems/NoteGraphicsItem.h>

#include <Model/ItemTypes.h>

static const QSize DEFAULT_NOTE_SIZE(160, 80);
static const QSize MIN_NOTE_SIZE(80, 40);
static const QColor NOTE_COLOR("lightyellow");
static const int FOLDED_CORNER_SIZE = 15;

const char* NoteGraphicsItem::SERIALIZABLE_NAME = ItemTypes::NOTE;

NoteGraphicsItem::NoteGraphicsItem(const QPoint& p_Pos):
    I_RectangleGraphicsItem(p_Pos, DEFAULT_NOTE_SIZE, NOTE_COLOR, new NoteModel())
  , m_Model(this->getModelAs<NoteModel>())
  , m_TextItem(new QGraphicsTextItem())
{
    m_Model->m_Text = "Note";
    this->addToGroup(m_TextItem);

    NoteGraphicsItem::refreshDisplay();
}

NoteGraphicsItem::NoteGraphicsItem(const QJsonObject& p_JsonObject):
    I_RectangleGraphicsItem(p_JsonObject, NOTE_COLOR, new NoteModel())
  , m_Model(this->getModelAs<NoteModel>())
  , m_TextItem(new QGraphicsTextItem())
{
    this->addToGroup(m_TextItem);

    NoteGraphicsItem::refreshDisplay();
}

void NoteGraphicsItem::setText(const QString& p_Text)
{
    m_Model->m_Text = p_Text;
    this->refreshDisplay();

    const int l_textHeight = qCeil(m_TextItem->boundingRect().height());
    if( l_textHeight > this->getSize().height() )
    {
        this->setSize(QSize(this->getSize().width(), l_textHeight));
    }
}
const QString& NoteGraphicsItem::getText() const
{
    return m_Model->m_Text;
}

void NoteGraphicsItem::updateShape()
{
    I_RectangleGraphicsItem::updateShape();

    m_TextItem->setDefaultTextColor(TEXT_GRAPHICS_COLOR);
    m_TextItem->setPlainText(m_Model->m_Text);
    m_TextItem->setTextWidth(this->getSize().width() - FOLDED_CORNER_SIZE);
    m_TextItem->setPos(this->getCollisionRectangle().topLeft());
}
QSize NoteGraphicsItem::getMinimumSize() const
{
    return MIN_NOTE_SIZE;
}
QPainterPath NoteGraphicsItem::getOutline(const QRect& p_Area) const
{
    const QPointF l_TopRight(p_Area.x() + p_Area.width(), p_Area.y());
    const QPointF l_Left = l_TopRight - QPointF(FOLDED_CORNER_SIZE, 0);
    const QPointF l_Bottom = l_TopRight + QPointF(0, FOLDED_CORNER_SIZE);

    QPainterPath l_Ret;
    l_Ret.setFillRule(Qt::WindingFill);
    l_Ret.addPolygon(QPolygonF() << p_Area.topLeft() << l_Left << l_Bottom
                                 << QPointF(l_TopRight.x(), p_Area.y() + p_Area.height())
                                 << QPointF(p_Area.x(), p_Area.y() + p_Area.height()) << p_Area.topLeft());
    l_Ret.addPolygon(QPolygonF() << l_Left << QPointF(l_Left.x(), l_Bottom.y()) << l_Bottom);
    return l_Ret;
}

void NoteGraphicsItem::select()
{
    I_RectangleGraphicsItem::select();

    this->openConfiguration();
}
void NoteGraphicsItem::select(QPoint p_Pos)
{
    I_RectangleGraphicsItem::select(p_Pos);

    if( this->isFullySelected() )
    {
        this->openConfiguration();
    }
}
void NoteGraphicsItem::unselect()
{
    I_RectangleGraphicsItem::unselect();

    this->closeConfiguration();
}
QStringList NoteGraphicsItem::getSearchFields() const
{
    return QStringList("Text");
}
QString NoteGraphicsItem::getDataFromField(const QString& p_FieldName) const
{
    return ("Text" == p_FieldName) ? this->getText() : "";
}

QString NoteGraphicsItem::getConnectableType() const
{
    return ConnectableTypes::NOTE;
}

void NoteGraphicsItem::openConfiguration()
{
    NoteConfiguration& l_Config = this->getConfig<NoteConfiguration>();
    l_Config.registerDiagram(this->getDiagramContainer());
    l_Config.setListener(this->getSelectableType(), this->getID());
    l_Config.setText(this->getText());

    ConfigWidget::open(&l_Config);
}
void NoteGraphicsItem::applyConfiguration()
{
    this->setText(this->getConfig<NoteConfiguration>().getText());

    this->getDiagramContainer()->changed(this);

    this->closeConfiguration();
}

QString NoteGraphicsItem::getSerializableName() const
{
    return SERIALIZABLE_NAME;
}
