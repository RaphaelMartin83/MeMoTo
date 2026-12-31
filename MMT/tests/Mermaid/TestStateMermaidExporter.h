#include <QObject>
#include <QTest>

class TestStateMermaidExporter: public QObject
{
    Q_OBJECT
private slots:
    void empty();
    void states();
    void contained();
    void choicesAndEntries();
    void initialState();
    void initialStateWithoutEquivalent_data();
    void initialStateWithoutEquivalent();
    void transitionLabel_data();
    void transitionLabel();
    void transitionsBetweenContainers();
    void unknownEnds();
    void texts();
    void finalState_data();
    void finalState();
    void forksAndJoins();
    void regions();
    void notes();
};
