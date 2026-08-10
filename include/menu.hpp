#pragma once
#include <Geode/Geode.hpp>

class CustomUtilsMenu {
public:
    static void setup();
    static void toggleMenu();
    static void render();
    
private:
    static bool menuOpen;
    static int activeTab; // 0: Gameplay, 1: Physics, 2: Visual, 3: Repeat Clicks
};
