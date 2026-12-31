#ifndef NAMESPACEGRAPHICSITEM_H
#define NAMESPACEGRAPHICSITEM_H

#include <CommonGraphics/I_SquarishGraphicsItem.h>

#include <Engine/I_Configurable.h>

// Contains classes, and other namespaces
class NamespaceGraphicsItem:
        public I_SquarishGraphicsItem,
        public I_Configurable
{
public:
    NamespaceGraphicsItem(const QPoint& p_Pos);
    NamespaceGraphicsItem(const QJsonObject& p_Json);

    // I_Connectable: only its content can be connected
    QString getConnectableType() const;
    bool wouldYouConnect(QPoint p_Pos) const;

    // I_Selectable
    void select();
    void select(QPoint p_Pos);
    void unselect();
    QString getSelectableType() const;
    QStringList getSearchFields() const;
    QString getDataFromField(const QString& p_FieldName) const;

    // I_Configurable
    void openConfiguration();
    void applyConfiguration();

    // I_Serializable
    QString getSerializableName() const;

    static const char* SERIALIZABLE_NAME;
};

#endif // NAMESPACEGRAPHICSITEM_H
