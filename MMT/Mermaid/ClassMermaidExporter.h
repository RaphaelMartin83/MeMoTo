#ifndef CLASSMERMAIDEXPORTER_H
#define CLASSMERMAIDEXPORTER_H

#include "I_MermaidExporter.h"

class ClassModel;

// Mermaid can't put a class into another one: they are linked by a line named "contains"
class ClassMermaidExporter: public I_MermaidExporter
{
protected:
    // I_MermaidExporter
    QString getHeader() const;
    void write(const DiagramModel& p_Model);

private:
    void writeClasses(const DiagramModel& p_Model, const QString& p_Container);
    void writeClass(const ClassModel& p_Class, const QString& p_Container);
    void writeConnectors(const DiagramModel& p_Model, const QString& p_Type, const QString& p_Arrow);

    static QString memberToMermaid(const QString& p_Member, bool p_isMethod);

    QStringList m_Contained;
};

#endif // CLASSMERMAIDEXPORTER_H
