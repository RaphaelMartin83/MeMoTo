#ifndef I_MERMAIDIMPORTER_H
#define I_MERMAIDIMPORTER_H

#include <QMap>
#include <QString>
#include <QStringList>

class DiagramModel;

// Base of the classes which read a diagram from the mermaid language (https://mermaid.js.org).
//
// Mermaid files have no positions: DiagramLayout places the items.
class I_MermaidImporter
{
public:
    virtual ~I_MermaidImporter() {}

    // Returns false, without changing anything, if the text is not a diagram of the right type.
    // p_rRemarks tells what does not exist in MeMoTo, or has not been understood, line by line.
    bool fromMermaid(const QString& p_Text, DiagramModel& p_rModel, QStringList& p_rRemarks);

protected:
    // The words which can be on the first line for this type of diagram
    virtual QStringList getHeaders() const = 0;
    virtual void clear() = 0;
    // Returns false if the line has not been understood
    virtual bool readLine(const QString& p_Line) = 0;
    // Called once every line has been read
    virtual void build(DiagramModel& p_rModel) = 0;

    // Adds a remark about the line being read
    void addRemark(const QString& p_Remark);

    // The colors, which are written the same way in every diagram
    bool readStyle(const QString& p_Line);
    void addCssClass(const QString& p_Identifiers, const QString& p_CssClass);
    // Empty if there is none
    QString getColor(const QString& p_Identifier) const;

    // The text as it is displayed by mermaid. Its lines are separated by \n.
    static QString unescape(const QString& p_Text);

private:
    struct Line
    {
        int m_number;
        QString m_Text;
    };
    // Without comments, options and empty lines. Blocks written on one line are cut.
    static QList<Line> cutLines(const QString& p_Text);
    static QString readColor(const QString& p_Style);

    Line m_CurrentLine;
    QStringList m_Remarks;
    QMap<QString, QString> m_Colors;
    QMap<QString, QString> m_CssColors;
    QMap<QString, QString> m_CssClasses;
};

#endif // I_MERMAIDIMPORTER_H
