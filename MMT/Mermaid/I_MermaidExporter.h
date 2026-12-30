#ifndef I_MERMAIDEXPORTER_H
#define I_MERMAIDEXPORTER_H

#include <QMap>
#include <QSet>
#include <QString>
#include <QStringList>
#include <QUuid>

class DiagramModel;

// Base of the classes which write a diagram in the mermaid language (https://mermaid.js.org).
//
// Positions, sizes and paths are lost: mermaid computes its own layout.
class I_MermaidExporter
{
public:
    virtual ~I_MermaidExporter() {}

    QString toMermaid(const DiagramModel& p_Model);

protected:
    // The first line, which tells the type of the diagram
    virtual QString getHeader() const = 0;
    virtual void write(const DiagramModel& p_Model) = 0;

    void addLine(const QString& p_Line);
    void beginBlock(const QString& p_Line);
    void endBlock();
    // p_Color is ignored if mermaid may not understand it
    void addStyle(const QString& p_Identifier, const QString& p_Color);

    // Gives a name which mermaid accepts to an item, as close as possible to its real name.
    // p_DefaultName is the type of the item, used when its name can't be.
    QString createIdentifier(const QUuid& p_ID, const QString& p_Name, const QString& p_DefaultName);
    // Empty if the item has no identifier
    QString getIdentifier(const QUuid& p_ID) const;

    // Replaces what has a meaning in mermaid, or in the markdown it accepts, so that the text is displayed as it is
    static QString escape(const QString& p_Text);
    // Several lines, between quotes. The empty ones are ignored.
    static QString quote(const QStringList& p_Lines);

private:
    QString m_Text;
    unsigned int m_depth = 0U;
    QStringList m_Styles;
    QMap<QUuid, QString> m_Identifiers;
    QSet<QString> m_UsedIdentifiers;
};

#endif // I_MERMAIDEXPORTER_H
