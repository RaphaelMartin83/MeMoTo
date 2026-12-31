#ifndef CLASSMERMAIDEXPORTER_H
#define CLASSMERMAIDEXPORTER_H

#include <QList>

#include "I_MermaidExporter.h"

class BoxModel;
class ClassModel;

// Mermaid can't put a class into another one: they are linked by a line named "contains"
class ClassMermaidExporter: public I_MermaidExporter
{
protected:
    // I_MermaidExporter
    QString getHeader() const;
    void write(const DiagramModel& p_Model);
    bool isDefaultCssClassUsed() const { return true; }

private:
    void writeClasses(const DiagramModel& p_Model, const QString& p_Container);
    void writeClass(const ClassModel& p_Class, const QString& p_Container);
    void writeNamespaces(const DiagramModel& p_Model);
    void writeNamespace(const BoxModel& p_Namespace, const QString& p_Prefix);
    void writeNotes(const DiagramModel& p_Model);
    void writeRelations(const DiagramModel& p_Model, const QString& p_Type);

    // Mermaid refuses the namespaces without any class
    static bool hasClasses(const DiagramModel& p_Model);
    static QList<const BoxModel*> getNamespaces(const DiagramModel& p_Model);
    static QString cardinalityToMermaid(const QString& p_Cardinality);
    static QStringList stereotypeToMermaid(const QString& p_Stereotype);

    QStringList m_Contained;
};

#endif // CLASSMERMAIDEXPORTER_H
