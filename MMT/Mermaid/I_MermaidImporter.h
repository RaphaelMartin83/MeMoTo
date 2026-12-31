#ifndef I_MERMAIDIMPORTER_H
#define I_MERMAIDIMPORTER_H

#include <QJsonObject>
#include <QMap>
#include <QSet>
#include <QString>
#include <QStringList>

class BoxModel;
class DiagramModel;
class ItemModel;

// Base of the classes which read a diagram from the mermaid language (https://mermaid.js.org).
//
// Mermaid files have no positions: DiagramLayout places the items.
// What MeMoTo does not display is kept in the models to be written back, see MermaidData.
class I_MermaidImporter
{
public:
    virtual ~I_MermaidImporter() {}

    // Returns false, without changing anything, if the text is not a diagram of the right type.
    // p_rRemarks tells what has not been understood, line by line.
    bool fromMermaid(const QString& p_Text, DiagramModel& p_rModel, QStringList& p_rRemarks);

    // The text as it is displayed by mermaid. Its lines are separated by \n.
    static QString unescape(const QString& p_Text);

protected:
    // The words which can be on the first line for this type of diagram
    virtual QStringList getHeaders() const = 0;
    virtual void clear() = 0;
    // Returns false if the line has not been understood
    virtual bool readLine(const QString& p_Line) = 0;
    // Called once every line has been read
    virtual void build(DiagramModel& p_rModel) = 0;
    // The item whose block is being read, empty if there is none
    virtual QString getOpenedBlock() const { return ""; }
    // Whether the class named "default" is applied to every item
    virtual bool isDefaultCssClassUsed() const { return false; }

    // Adds a remark about the line being read
    void addRemark(const QString& p_Remark);

    void addCssClass(const QString& p_Identifiers, const QString& p_CssClass);
    // Gives the comments which are just above the line being read to an item.
    // p_Key is its identifier, or anything else which is unique if it has none.
    void takeComments(const QString& p_Key);

    // To be called when building an item: gives it what has been read about its identifier.
    // p_Expected is the identifier the exporter would give to it, the real one is kept if it is another one.
    void fillItem(const QString& p_Identifier, const QString& p_Expected, ItemModel& p_rItem);
    void fillItem(const QString& p_Identifier, const QString& p_Expected, BoxModel& p_rItem);
    void fillComments(const QString& p_Key, ItemModel& p_rItem);

    // Creates a note into p_rContainer. Its link goes to the diagram, it has none if p_Target is null.
    static void addNote(const QString& p_Text, const ItemModel* p_Target, const QString& p_TargetType,
                        DiagramModel& p_rContainer, DiagramModel& p_rDiagram, ItemModel*& p_rNote);

private:
    struct Line
    {
        int m_number;
        QString m_Text;
        bool m_isComment = false;
    };
    // What is written the same way in every diagram
    bool readStyle(const QString& p_Line);
    bool readAction(const QString& p_Line);
    bool readOption(const QString& p_Line);
    void keepComments();

    // Without the empty lines, and what is before the diagram. Blocks written on one line are cut.
    QList<Line> cutLines(const QString& p_Text);

    Line m_CurrentLine;
    QStringList m_Remarks;
    // About the diagram
    QJsonObject m_Mermaid;
    QStringList m_PendingComments;
    // By identifier
    QMap<QString, QString> m_Styles;
    QMap<QString, QStringList> m_CssClasses;
    QMap<QString, QStringList> m_Actions;
    QMap<QString, QStringList> m_Comments;
    QMap<QString, QString> m_Directions;
    QSet<QString> m_Built;
};

#endif // I_MERMAIDIMPORTER_H
