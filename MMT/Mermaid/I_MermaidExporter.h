#ifndef I_MERMAIDEXPORTER_H
#define I_MERMAIDEXPORTER_H

#include <QJsonObject>
#include <QList>
#include <QMap>
#include <QSet>
#include <QString>
#include <QStringList>
#include <QUuid>

class DiagramModel;
class ItemModel;

// Base of the classes which write a diagram in the mermaid language (https://mermaid.js.org).
//
// Positions, sizes and paths are lost: mermaid computes its own layout.
// What MeMoTo has kept from the mermaid file the diagram comes from is written back, see MermaidData.
class I_MermaidExporter
{
public:
    virtual ~I_MermaidExporter() {}

    QString toMermaid(const DiagramModel& p_Model);

    // Replaces what has a meaning in mermaid, or in the markdown it accepts, so that the text is displayed as it is
    static QString escape(const QString& p_Text);
    // Several lines, between quotes. The empty ones are ignored.
    static QString quote(const QStringList& p_Lines);

protected:
    // The first line, which tells the type of the diagram
    virtual QString getHeader() const = 0;
    virtual void write(const DiagramModel& p_Model) = 0;
    // The line which gives a CSS class to items
    virtual QString getCssClassLine(const QStringList& p_Identifiers, const QString& p_CssClass) const;
    // Whether the class named "default" is applied to every item
    virtual bool isDefaultCssClassUsed() const { return false; }

    void addLine(const QString& p_Line);
    void beginBlock(const QString& p_Line);
    void endBlock();
    void addComments(const ItemModel& p_Item);
    // The line which gives the direction of a block, if there is one
    void addDirection(const ItemModel& p_Item);
    // Background, style, CSS classes and links, which are written at the end.
    // p_Color is ignored if mermaid may not understand it, or if it is already the one of the CSS classes.
    void addStyle(const QString& p_Identifier, const ItemModel& p_Item, const QString& p_Color = "");

    // Gives a name which mermaid accepts to an item: the one it had, or as close as possible to its real name.
    // p_DefaultName is the type of the item, used when its name can't be.
    QString createIdentifier(const QUuid& p_ID, const QString& p_Name, const QString& p_DefaultName);
    // Empty if the item has no identifier
    QString getIdentifier(const QUuid& p_ID) const;

    // The items a note is linked to
    QList<QUuid> getNoteTargets(const QUuid& p_Note) const;
    // Whether there is a note about an item
    bool hasNote(const QUuid& p_Item) const;

private:
    void readKeptIdentifiers(const DiagramModel& p_Model);
    void readNoteLinks(const DiagramModel& p_Model);

    QString m_Text;
    unsigned int m_depth = 0U;
    QJsonObject m_CssStyles;
    QStringList m_Styles;
    QStringList m_Actions;
    // In the order they are used
    QStringList m_CssClasses;
    QMap<QString, QStringList> m_CssClassUsers;
    QMap<QUuid, QString> m_Identifiers;
    QSet<QString> m_UsedIdentifiers;
    // The ones the items had in mermaid
    QMap<QUuid, QString> m_KeptIdentifiers;
    QSet<QUuid> m_Notes;
    QMap<QUuid, QList<QUuid>> m_NoteTargets;
};

#endif // I_MERMAIDEXPORTER_H
