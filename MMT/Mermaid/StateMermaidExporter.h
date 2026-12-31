#ifndef STATEMERMAIDEXPORTER_H
#define STATEMERMAIDEXPORTER_H

#include <QList>

#include "I_MermaidExporter.h"

class NoteModel;
class StateModel;
class TransitionModel;

class StateMermaidExporter: public I_MermaidExporter
{
protected:
    // I_MermaidExporter
    QString getHeader() const;
    void write(const DiagramModel& p_Model);
    QString getCssClassLine(const QStringList& p_Identifiers, const QString& p_CssClass) const;

private:
    // Tells where every item is, before writing anything
    void readContainers(const DiagramModel& p_Model, const QUuid& p_Container);
    // p_Container is null for the diagram itself
    void writeContent(const DiagramModel& p_Model, const QUuid& p_Container);
    void writeState(const StateModel& p_State);
    // The regions of a state are separated by a line
    void writeRegions(const DiagramModel& p_Model, bool p_isAfterContent);
    void writeNotes(const QUuid& p_Container);
    void writeTransitions(const QUuid& p_Container);

    // Initial and final states have no name in mermaid, so they can only be at the beginning (or at the end) of
    // transitions which stay in their container. The other ones are written as states.
    bool isEndWritable(const QUuid& p_ID, bool p_isInitial) const;
    // In which container the transition has to be written.
    // Naming an item into a container moves it there, so it is the diagram unless both ends are in the same one.
    QUuid getContainer(const TransitionModel& p_Transition) const;

    QMap<QUuid, QUuid> m_Containers;
    // The initial and final states which are written without a name
    QSet<QUuid> m_Ends;
    QList<const NoteModel*> m_Notes;
    QList<const TransitionModel*> m_Transitions;
};

#endif // STATEMERMAIDEXPORTER_H
