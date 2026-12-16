#include "Application/GUI.h"

EncapGUI *EncapGUI::mGUIinstance{nullptr};

EncapGUI *EncapGUI::getGUIinstance()
{
    if(mGUIinstance == nullptr)
        mGUIinstance = new EncapGUI();
    return mGUIinstance;
}

EncapGUI::EncapGUI() {};

EncapGUI::~EncapGUI() {};