#ifndef MERMAIDTRANSITION_H
#define MERMAIDTRANSITION_H

#include <QString>

class TransitionModel;

// The labels of the transitions
class MermaidTransition
{
public:
    // Written as MeMoTo displays them: [guard]event/action. The label it comes from is written if it still means the same.
    static QString toMermaid(const TransitionModel& p_Transition);
    // Either as MeMoTo displays them, or as in UML: event [guard] / action
    static void fromMermaid(const QString& p_Label, TransitionModel& p_rTransition);
};

#endif // MERMAIDTRANSITION_H
