#include "NoteModel.h"

QJsonObject NoteModel::toJson() const
{
    QJsonObject l_Ret = RectangleModel::toJson();

    l_Ret.insert("Text", m_Text);

    return l_Ret;
}
void NoteModel::fromJson(const QJsonObject& p_Json)
{
    RectangleModel::fromJson(p_Json);

    m_Text = p_Json["Text"].toString();
}
