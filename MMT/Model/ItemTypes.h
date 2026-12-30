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
    static constexpr const char* TRANSITION = "Transitions";
    static constexpr const char* GENERALIZATION = "Generalizations";
    static constexpr const char* IMPLEMENTATION = "Implementations";
    static constexpr const char* AGGREGATION = "Aggregations";
    static constexpr const char* COMPOSITION = "Compositions";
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
}

#endif // ITEMTYPES_H
