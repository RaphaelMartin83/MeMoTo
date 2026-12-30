#ifndef I_CONFIGURATIONDISPLAYER_H
#define I_CONFIGURATIONDISPLAYER_H

class I_ConfigurationContent;

// Displays the configurations to the user, one at a time
class I_ConfigurationDisplayer
{
public:
    virtual ~I_ConfigurationDisplayer() {}

    virtual void openContent(I_ConfigurationContent* p_Content) = 0;
    // Closes the last content opened
    virtual void closeContent() = 0;

    // Without any displayer (nullptr), nothing is displayed: there may be no window
    static void registerDisplayer(I_ConfigurationDisplayer* p_Displayer)
    {
        s_Displayer = p_Displayer;
    }
    static void open(I_ConfigurationContent* p_Content)
    {
        if( nullptr != s_Displayer )
        {
            s_Displayer->openContent(p_Content);
        }
    }
    static void close()
    {
        if( nullptr != s_Displayer )
        {
            s_Displayer->closeContent();
        }
    }

private:
    inline static I_ConfigurationDisplayer* s_Displayer = nullptr;
};

#endif // I_CONFIGURATIONDISPLAYER_H
