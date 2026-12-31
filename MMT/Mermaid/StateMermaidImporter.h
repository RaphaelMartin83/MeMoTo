#ifndef STATEMERMAIDIMPORTER_H
#define STATEMERMAIDIMPORTER_H

#include <QList>
#include <QMap>

#include <Model/DiagramModel.h>

#include "I_MermaidImporter.h"

class StateModel;

class StateMermaidImporter: public I_MermaidImporter
{
protected:
    // I_MermaidImporter
    QStringList getHeaders() const;
    void clear();
    bool readLine(const QString& p_Line);
    void build(DiagramModel& p_rModel);
    QString getOpenedBlock() const;

private:
    enum class Kind
    {
        STATE,
        CHOICE,
        INITIAL,
        FINAL,
        FORK,
        JOIN,
        REGION
    };
    struct Node
    {
        Kind m_kind = Kind::STATE;
        QString m_Container;
        // What is between quotes, and then what is after a colon
        QStringList m_Quoted;
        QStringList m_Lines;
        QString m_Stereotype;
        // Once it has been built
        DiagramModel::Item m_Item;
        QString m_ItemType;
    };
    struct Transition
    {
        QString m_From;
        QString m_To;
        QString m_Label;
    };
    struct Note
    {
        QString m_Text;
        QString m_Target;
        QString m_Side;
        // Only used by the ones without target
        QString m_Container;
        QString m_Identifier;
    };

    bool readNote(const QString& p_Line);
    // Begins another region of the state being read
    bool readSeparator();
    QString createRegion(const QString& p_State);
    // A state, or one of its regions
    QString getCurrentContainer() const;
    void removeEmptyRegions();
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
    // The region being read of each state which has some
    QMap<QString, QString> m_CurrentRegions;
    QList<Note> m_Notes;
    bool m_isInNote = false;
};

#endif // STATEMERMAIDIMPORTER_H
