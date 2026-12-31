#include <TestContainerModel.h>

#include <QJsonArray>

#include <Model/ChoiceModel.h>
#include <Model/ContainerModel.h>
#include <Model/ItemTypes.h>

QTEST_APPLESS_MAIN(TestContainerModel)

void TestContainerModel::json()
{
    ContainerModel l_Model;
    QVERIFY(l_Model.toJson()["Contained"].toObject().isEmpty());

    std::shared_ptr<ChoiceModel> l_Choice = std::make_shared<ChoiceModel>();
    l_Choice->m_Name = "Inside";
    l_Model.m_Contained.add(ItemTypes::CHOICE, l_Choice);
    const QJsonObject l_Json = l_Model.toJson();
    QCOMPARE(l_Json["Contained"].toObject()["Choices"].toArray()[0].toObject()["Name"].toString(), QString("Inside"));

    ContainerModel l_Read;
    l_Read.fromJson(l_Json);
    QCOMPARE(l_Read.m_ID, l_Model.m_ID);
    QCOMPARE(int(l_Read.m_Contained.getItems(ItemTypes::CHOICE).count()), 1);
    QCOMPARE(l_Read.toJson(), l_Json);
}
