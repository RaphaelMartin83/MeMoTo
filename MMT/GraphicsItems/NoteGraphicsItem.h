#ifndef NOTEGRAPHICSITEM_H
#define NOTEGRAPHICSITEM_H

#include <QGraphicsTextItem>

#include <Engine/I_Configurable.h>

#include <GraphicsItems/I_RectangleGraphicsItem.h>

#include <Model/NoteModel.h>

// A sheet of paper with a folded corner. Use NoteLinkGraphicsItem to tell what it is about.
class NoteGraphicsItem:
        public I_RectangleGraphicsItem,
        public I_Configurable
{
public:
    NoteGraphicsItem(const QPoint& p_Pos);
    NoteGraphicsItem(const QJsonObject& p_JsonObject);

    // Grows if the text does not fit
    void setText(const QString& p_Text);
    const QString& getText() const;

    // I_Selectable interface
    void select();
    void select(QPoint p_Pos);
    void unselect();
    QStringList getSearchFields() const;
    QString getDataFromField(const QString& p_FieldName) const;

    // I_Connectable interface
    QString getConnectableType() const;

    // I_Configurable
    void openConfiguration();
    void applyConfiguration();

    // I_Serializable
    QString getSerializableName() const;

    static const char* SERIALIZABLE_NAME;

protected:
    // I_RectangleGraphicsItem
    QSize getMinimumSize() const;
    QPainterPath getOutline(const QRect& p_Area) const;
    void updateShape();

private:
    // Belongs to I_GraphicsItem
    NoteModel* m_Model;

    QGraphicsTextItem* m_TextItem;
};

#endif // NOTEGRAPHICSITEM_H
