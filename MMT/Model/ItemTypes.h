#ifndef ITEMTYPES_H
#define ITEMTYPES_H

// The names of the types of items, as written in the files

// Types of the items of a diagram
namespace ItemTypes
{
    static constexpr const char* STATE = "States";
    static constexpr const char* CLASS = "Classes";
    static constexpr const char* EXTERNAL_CLASS = "ExternalClass";
    static constexpr const char* CHOICE = "Choices";
    static constexpr const char* INITIAL_STATE = "InitialStates";
    static constexpr const char* ENTRY_STATE = "EntryStates";
    static constexpr const char* FINAL_STATE = "FinalStates";
    static constexpr const char* FORK = "Forks";
    static constexpr const char* JOIN = "Joins";
    static constexpr const char* REGION = "Regions";
    static constexpr const char* NAMESPACE = "Namespaces";
    static constexpr const char* NOTE = "Notes";
    static constexpr const char* NOTE_LINK = "NoteLinks";
    static constexpr const char* TRANSITION = "Transitions";
    static constexpr const char* GENERALIZATION = "Generalizations";
    static constexpr const char* IMPLEMENTATION = "Implementations";
    static constexpr const char* AGGREGATION = "Aggregations";
    static constexpr const char* COMPOSITION = "Compositions";
    static constexpr const char* ASSOCIATION = "Associations";
}

// Types of the items at the ends of a connector
namespace ConnectableTypes
{
    static constexpr const char* STATE = "State";
    static constexpr const char* CLASS = "Class";
    static constexpr const char* EXTERNAL_CLASS = "ExternalClass";
    static constexpr const char* CHOICE = "Choice";
    static constexpr const char* INITIAL_STATE = "InitialState";
    static constexpr const char* ENTRY_STATE = "EntryState";
    static constexpr const char* FINAL_STATE = "FinalState";
    static constexpr const char* FORK = "Fork";
    static constexpr const char* JOIN = "Join";
    static constexpr const char* REGION = "Region";
    static constexpr const char* NAMESPACE = "Namespace";
    static constexpr const char* NOTE = "Note";
}

#endif // ITEMTYPES_H
