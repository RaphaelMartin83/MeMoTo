#ifndef CLASSMERMAIDIMPORTER_H
#define CLASSMERMAIDIMPORTER_H

#include <QList>
#include <QMap>
#include <QRegularExpression>

#include <memory>

#include <Model/RelationStyle.h>

#include "I_MermaidImporter.h"

class BoxModel;
class ClassModel;

// The relations without tip which are named "contains" put a class into another one, as ClassMermaidExporter does.
class ClassMermaidImporter: public I_MermaidImporter
{
protected:
    // I_MermaidImporter
    QStringList getHeaders() const;
    void clear();
    bool readLine(const QString& p_Line);
    void build(DiagramModel& p_rModel);
    bool isDefaultCssClassUsed() const { return true; }

private:
    struct Relation
    {
        QString m_Type;
        QString m_From;
        QString m_To;
        QString m_Label;
        QString m_FromCardinality;
        QString m_ToCardinality;
        RelationStyle m_Style;
    };
    struct Note
    {
        QString m_Text;
        QString m_Target;
    };

    // A.B.C is three namespaces
    bool readNamespace(const QString& p_Line);
    bool readNote(const QString& p_Line);
    bool readStereotype(const QString& p_Line);
    void addStereotype(const QString& p_Class, const QString& p_Stereotype);
    bool readClass(const QString& p_Line);
    bool readRelation(const QString& p_Line);
    void readMember(const QString& p_Class, const QString& p_Member);
    // Creates the class if it is not known. Returns its identifier, without the parameters of the templates.
    QString readIdentifier(const QString& p_Text);
    // Returns false if it is not possible
    bool putInto(const QString& p_Container, const QString& p_Contained);

    QStringList m_Identifiers;
    QMap<QString, std::shared_ptr<ClassModel>> m_Classes;
    QMap<QString, QString> m_Containers;
    QList<Relation> m_Relations;
    QList<Note> m_Notes;
    // By path, for instance A.B
    QStringList m_NamespacePaths;
    QMap<QString, std::shared_ptr<BoxModel>> m_Namespaces;
    // The namespace of each class which is into one
    QMap<QString, QString> m_ClassNamespaces;
    // The class whose members are being read
    QString m_OpenedClass;
    QStringList m_OpenedNamespaces;
};

#endif // CLASSMERMAIDIMPORTER_H
