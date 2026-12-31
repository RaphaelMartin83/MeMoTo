#ifndef I_DIAGRAMLISTENER_H
#define I_DIAGRAMLISTENER_H

class I_DiagramListener
{
public:
    // The user modified the diagram
    virtual void diagramChanged() = 0;
    // A previous or next state of the diagram came back, with undo or redo
    virtual void diagramRestored() = 0;
};

#endif // I_DIAGRAMLISTENER_H
