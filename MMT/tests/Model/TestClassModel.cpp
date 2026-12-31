#include <TestClassModel.h>

#include <QJsonArray>

#include <Model/ClassModel.h>

QTEST_APPLESS_MAIN(TestClassModel)

void TestClassModel::json()
{
    const QJsonObject l_Json{
        {"ID", "{8f8a9d3c-6f0b-4c55-9d0e-0f1f5d3a2b11}"}, {"PositionX", 1003}, {"PositionY", -20},
        {"Name", "Box"}, {"Width", 210}, {"Height", 150}, {"Color", "yellow"}, {"Contained", QJsonObject()},
        {"Methods", QJsonArray{"run()", "stop()"}}, {"Attributes", QJsonArray{"m_Speed"}}, {"HideContent", "true"}};
    ClassModel l_Model;
    l_Model.fromJson(l_Json);

    QCOMPARE(l_Model.m_Position, QPoint(1003, -20));
    QCOMPARE(l_Model.m_Name, QString("Box"));
    QCOMPARE(l_Model.m_Methods, QList<QString>() << "run()" << "stop()");
    QCOMPARE(l_Model.m_Attributes, QList<QString>() << "m_Speed");
    QVERIFY(l_Model.m_isContentToHide);
    QCOMPARE(l_Model.toJson(), l_Json);

    // Replaces, does not append
    l_Model.fromJson(l_Json);
    QCOMPARE(l_Model.toJson(), l_Json);
}

void TestClassModel::missingValues()
{
    ClassModel l_Model;
    l_Model.m_Methods.append("old()");
    l_Model.m_Attributes.append("m_Old");
    l_Model.m_isContentToHide = true;
    l_Model.fromJson(QJsonObject());

    QVERIFY(l_Model.m_Methods.isEmpty());
    QVERIFY(l_Model.m_Attributes.isEmpty());
    QVERIFY(!l_Model.m_isContentToHide);
}

void TestClassModel::stereotype()
{
    // Only written if there is one
    ClassModel l_Model;
    QVERIFY(!l_Model.toJson().contains("Stereotype"));
    l_Model.m_Stereotype = "<<interface>>";

    ClassModel l_Read;
    l_Read.fromJson(l_Model.toJson());
    QCOMPARE(l_Read.m_Stereotype, QString("<<interface>>"));
    l_Read.fromJson(ClassModel().toJson());
    QCOMPARE(l_Read.m_Stereotype, QString());
}
