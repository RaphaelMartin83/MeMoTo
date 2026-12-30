#ifndef STATEMERMAIDIMPORTER_H
#define STATEMERMAIDIMPORTER_H

#include <QList>
#include <QMap>
#include <QUuid>

#include "I_MermaidImporter.h"

class StateModel;

// MeMoTo has no final state: it becomes a state named "Final"
class StateMermaidImporter: public I_MermaidImporter
{
protected:
    // I_MermaidImporter
    QStringList getHeaders() const;
    void clear();
    bool readLine(const QString& p_Line);
    void build(DiagramModel& p_rModel);

private:
    enum class Kind
    {
        STATE,
        CHOICE,
        INITIAL
    };
    struct Node
    {
        Kind m_kind = Kind::STATE;
        QString m_Container;
        // As mermaid displays them
        QStringList m_Lines;
        QString m_Stereotype;
        QUuid m_ID;
        QString m_ItemType;
    };
    struct Transition
    {
        QString m_From;
        QString m_To;
        QString m_Label;
    };

    bool readState(const QString& p_Line);
    bool readTransition(const QString& p_Line);
    // Creates the node if it is not known, into the block being read
    void readIdentifier(const QString& p_Identifier);
    // For [*], which is another state in each block
    QString readEnd(bool p_isInitial);

    void buildContent(const QString& p_Container, DiagramModel& p_rModel);
    static void readDescription(const QString& p_Identifier, const Node& p_Node, StateModel& p_rState);

    QStringList m_Identifiers;
    QMap<QString, Node> m_Nodes;
    QList<Transition> m_Transitions;
    QStringList m_OpenedStates;
    bool m_isInNote = false;
};

#endif // STATEMERMAIDIMPORTER_H
