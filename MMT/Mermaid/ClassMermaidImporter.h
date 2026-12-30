#ifndef CLASSMERMAIDIMPORTER_H
#define CLASSMERMAIDIMPORTER_H

#include <QList>
#include <QMap>
#include <QRegularExpression>

#include <memory>

#include "I_MermaidImporter.h"

class ClassModel;

// Mermaid has relations which do not exist in MeMoTo: they become aggregations, with a remark.
// The relations without tip which are named "contains" put a class into another one, as ClassMermaidExporter does.
class ClassMermaidImporter: public I_MermaidImporter
{
protected:
    // I_MermaidImporter
    QStringList getHeaders() const;
    void clear();
    bool readLine(const QString& p_Line);
    void build(DiagramModel& p_rModel);

private:
    struct Relation
    {
        QString m_Type;
        QString m_From;
        QString m_To;
        QString m_Label;
    };

    bool readClass(const QString& p_Line);
    bool readRelation(const QString& p_Line);
    void readMember(const QString& p_Class, const QString& p_Member);
    // Creates the class if it is not known. Returns its identifier, without the parameters of the templates.
    QString readIdentifier(const QString& p_Text);
    // Returns false if it is not possible
    bool putInto(const QString& p_Container, const QString& p_Contained);

    // List~int~ is List<int>
    static QString readTemplate(const QString& p_Text);

    QStringList m_Identifiers;
    QMap<QString, std::shared_ptr<ClassModel>> m_Classes;
    QMap<QString, QString> m_Containers;
    QList<Relation> m_Relations;
    // The class whose members are being read
    QString m_OpenedClass;
    unsigned int m_openedNamespaces = 0U;
};

#endif // CLASSMERMAIDIMPORTER_H
