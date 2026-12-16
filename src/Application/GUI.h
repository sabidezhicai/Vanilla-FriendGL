#pragma once

class EncapGUI
{
public:
    ~EncapGUI();
    static EncapGUI *getGUIinstance();
private:
    EncapGUI();
    static EncapGUI *mGUIinstance;
};