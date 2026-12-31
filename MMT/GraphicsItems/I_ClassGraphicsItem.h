#ifndef I_CLASSGRAPHICSITEM_H
#define I_CLASSGRAPHICSITEM_H

#include <QPointF>
#include <QJsonObject>

#include <CommonGraphics/I_SquarishGraphicsItem.h>

#include <Model/ClassModel.h>

static const unsigned short DEFAULT_CLASS_WIDTH = 250U;
static const unsigned short DEFAULT_CLASS_HEIGHT = 300U;

class I_ClassGraphicsItem:
        public I_SquarishGraphicsItem
{
public:
    I_ClassGraphicsItem(const QPoint& p_Pos, const QString& p_Name,
                            unsigned short p_Width = DEFAULT_CLASS_WIDTH,
                            unsigned short p_Height = DEFAULT_CLASS_HEIGHT,
                            ClassModel* p_Model = nullptr);
    I_ClassGraphicsItem(const QJsonObject& p_JSon, ClassModel* p_Model = nullptr);

    ~I_ClassGraphicsItem();

    virtual void refreshDisplay();

    void setMethodsList(const QList<QString>& p_Methods);
    const QList<QString>& getMethodsList();
    void setAttributesList(const QList<QString>& p_Attributes);
    const QList<QString>& getAttributesList();

    // Displayed even if the content is hidden
    void setStereotype(const QString& p_Stereotype);
    const QString& getStereotype() const;

    bool isContentToHide() const;
    void setContentToHide(bool p_isContentToHide);

    // I_Selectable
    QStringList getSearchFields() const;
    QString getDataFromField(const QString& p_FieldName) const;

    // I_Serializable overloads
    virtual void fromJson(const QJsonObject& p_Json);

private:
    void refreshText();

    // Belongs to I_GraphicsItem
    ClassModel* m_Model;

    QGraphicsTextItem* m_ClassContentToDisplay;
};

#endif // I_CLASSGRAPHICSITEM_H
