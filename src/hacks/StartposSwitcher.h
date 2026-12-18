#pragma once

#include <vector>
#include <Geode/modify/StartPosObject.hpp>

namespace StartposSwitcher {
    inline std::vector<StartPosObject*> startposObjects;
    inline int selectedIndex = -1;

    void change(bool right);
    void loadStartPos();
    void showLabel();
}
