#ifndef STATEMERMAIDEXPORTER_H
#define STATEMERMAIDEXPORTER_H

#include <QList>

#include "I_MermaidExporter.h"

class StateModel;
class TransitionModel;

class StateMermaidExporter: public I_MermaidExporter
{
protected:
    // I_MermaidExporter
    QString getHeader() const;
    void write(const DiagramModel& p_Model);

private:
    // Tells where every item is, before writing anything
    void readContainers(const DiagramModel& p_Model, const QUuid& p_Container);
    // p_Container is null for the diagram itself
    void writeContent(const DiagramModel& p_Model, const QUuid& p_Container);
    void writeState(const StateModel& p_State);
    void writeTransitions(const QUuid& p_Container);

    // Initial states have no name in mermaid, so they can only be at the beginning of a transition which stays
    // in their container. The other ones are written as states.
    bool isInitialStateWritable(const QUuid& p_ID) const;
    // In which container the transition has to be written.
    // Naming an item into a container moves it there, so it is the diagram unless both ends are in the same one.
    QUuid getContainer(const TransitionModel& p_Transition) const;

    static QString getLabel(const TransitionModel& p_Transition);

    QMap<QUuid, QUuid> m_Containers;
    QSet<QUuid> m_InitialStates;
    QList<const TransitionModel*> m_Transitions;
};

#endif // STATEMERMAIDEXPORTER_H
