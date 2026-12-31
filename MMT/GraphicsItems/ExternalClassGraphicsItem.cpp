#include <QProcessEnvironment>
#include <QJsonObject>
#include <QJsonArray>
#include <QDir>

#include <Engine/MeMoToLoader.h>

#include <DiagramScenes/ClassDiagramScene.h>
#include <GraphicsItems/ExternalClassGraphicsItem.h>
#include <CommonGraphics/ConfigWidget.h>
#include <ConfigurationContexts/ExternalClassConfiguration.h>

#include <Model/ItemTypes.h>

const char* ExternalClassGraphicsItem::SERIALIZABLE_NAME = ItemTypes::EXTERNAL_CLASS;
static const QColor DEFAULT_EXTERNAL_CLASS_COLOR = Qt::yellow;

ExternalClassGraphicsItem::ExternalClassGraphicsItem(
                            const QPoint& p_Pos,
                            unsigned short p_Width,
                            unsigned short p_Height):
    I_ClassGraphicsItem(p_Pos, QString("ExtClass"), p_Width, p_Height, new ExternalClassModel())
  , m_Model(this->getModelAs<ExternalClassModel>())
{
    this->setColor(DEFAULT_EXTERNAL_CLASS_COLOR);
}
ExternalClassGraphicsItem::ExternalClassGraphicsItem(
        const QJsonObject& p_Json):
    I_ClassGraphicsItem(p_Json, new ExternalClassModel())
  , m_Model(this->getModelAs<ExternalClassModel>())
{
    ExternalClassGraphicsItem::refreshDisplay();
}

ExternalClassGraphicsItem::~ExternalClassGraphicsItem()
{

}

void ExternalClassGraphicsItem::refreshDisplay()
{
    QFile l_File;
    QString l_FileString = this->getResolvedFullPath();
    l_File.setFileName(l_FileString);
    QJsonObject l_JsonObject;
    if( l_File.exists() && MeMoToLoader::loadFromFile(l_File, l_JsonObject) )
    {
        // Finds myself into the json file
        // Breaks encapsulation, todo: improve
        QJsonObject::iterator l_tmpObjectFound = l_JsonObject.find("ClassDiagram");
        if( l_JsonObject.end() != l_tmpObjectFound )
        {
            l_JsonObject = l_tmpObjectFound->toObject();

            QJsonArray l_JsonArray = l_JsonObject.find(ClassGraphicsItem::SERIALIZABLE_NAME)->toArray();

            for(QJsonArray::Iterator l_ClassesIterator = l_JsonArray.begin();
                l_ClassesIterator < l_JsonArray.end(); l_ClassesIterator++)
            {
                if( this->getName() == l_ClassesIterator->toObject().find("Name")->toString() )
                {
                    this->fromExternalJson(l_ClassesIterator->toObject());
                }
            }
        }
    }
    I_ClassGraphicsItem::refreshDisplay();
}

QString ExternalClassGraphicsItem::getResolvedFullPath()
{
    return this->getConfig<ExternalClassConfiguration>().getResolvedPath(
        this->getRoot(), this->getPath(), this->getName());
}

const QString& ExternalClassGraphicsItem::getRoot() const
{
    return m_Model->m_Root;
}
const QString& ExternalClassGraphicsItem::getPath() const
{
    return m_Model->m_Path;
}
void ExternalClassGraphicsItem::setRootAndPath(const QString& p_Root,
                                                const QString& p_Path)
{
    m_Model->m_Root = p_Root;
    m_Model->m_Path = p_Path;
}

void ExternalClassGraphicsItem::select()
{
    I_SquarishGraphicsItem::select();

    if( this->isFullySelected() )
    {
        this->openConfiguration();
    }
}
void ExternalClassGraphicsItem::select(QPoint p_Pos)
{
    I_SquarishGraphicsItem::select(p_Pos);

    if( this->isFullySelected() )
    {
        this->openConfiguration();
    }
}

void ExternalClassGraphicsItem::unselect()
{
    I_SquarishGraphicsItem::unselect();

    this->closeConfiguration();
}

QString ExternalClassGraphicsItem::getSelectableType() const
{
    return SERIALIZABLE_NAME;
}

void ExternalClassGraphicsItem::openConfiguration()
{
    this->getConfig<ExternalClassConfiguration>().registerDiagram(this->getDiagramContainer());
    this->getConfig<ExternalClassConfiguration>().setListener(this->getSelectableType(), this->getID());

    // initializes module with parameters
    this->getConfig<ExternalClassConfiguration>().setContentToHide(this->isContentToHide());
    this->getConfig<ExternalClassConfiguration>().setName(this->getName());
    this->getConfig<ExternalClassConfiguration>().setRoot(this->getRoot());
    this->getConfig<ExternalClassConfiguration>().setPath(this->getPath());
    this->getConfig<ExternalClassConfiguration>().setColor(this->getColorName());

    // Let's rock
    ConfigWidget::open(&this->getConfig<ExternalClassConfiguration>());
}
void ExternalClassGraphicsItem::applyConfiguration()
{
    this->setContentToHide(this->getConfig<ExternalClassConfiguration>().isContentToHide());
    this->setName(this->getConfig<ExternalClassConfiguration>().getName());
    this->setRootAndPath(this->getConfig<ExternalClassConfiguration>().getRoot(),
                         this->getConfig<ExternalClassConfiguration>().getPath());
    this->setColor(this->getConfig<ExternalClassConfiguration>().getColor());

    this->refreshDisplay();

    this->getDiagramContainer()->changed(this);

    this->closeConfiguration();
}

QString ExternalClassGraphicsItem::getConnectableType() const
{
    return ConnectableTypes::EXTERNAL_CLASS;
}

QString ExternalClassGraphicsItem::getSerializableName() const
{
    return SERIALIZABLE_NAME;
}

void ExternalClassGraphicsItem::fromExternalJson(QJsonObject p_Json)
{
    // Retrieves class capabilities from external json
    QJsonArray l_MethodsJson = p_Json.find("Methods")->toArray();

    QList<QString> l_NewMethods;

    for(QJsonArray::Iterator l_MethodsIterator = l_MethodsJson.begin();
        l_MethodsIterator < l_MethodsJson.end(); l_MethodsIterator++)
    {
        l_NewMethods.append(l_MethodsIterator->toString());
    }

    QJsonArray l_AttributesJson = p_Json.find("Attributes")->toArray();

    QList<QString> l_NewAttributes;

    for(QJsonArray::Iterator l_AttributesIterator = l_AttributesJson.begin();
        l_AttributesIterator < l_AttributesJson.end(); l_AttributesIterator++)
    {
        l_NewAttributes.append(l_AttributesIterator->toString());
    }

    this->setStereotype(p_Json["Stereotype"].toString());
    this->setMethodsList(l_NewMethods);
    this->setAttributesList(l_NewAttributes);
}
