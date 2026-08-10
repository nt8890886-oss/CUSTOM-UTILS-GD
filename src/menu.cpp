#include "menu.hpp"
#include <Geode/ui/MenuLayer.hpp>

bool CustomUtilsMenu::menuOpen = false;
int CustomUtilsMenu::activeTab = 0;

void CustomUtilsMenu::setup() {
    // Register keybind for opening menu (F key)
    Keybinds::get()->registerBindable("open-utils-menu"_spr, "Open Custom Utils Menu", "F", [](bool pressed) {
        if (pressed) {
            toggleMenu();
        }
    });
}

void CustomUtilsMenu::toggleMenu() {
    menuOpen = !menuOpen;
}

void CustomUtilsMenu::render() {
    if (!menuOpen) return;
    
    // Draw semi-transparent background panel
    DrawNode* node = DrawNode::create();
    node->drawRect({50, 50}, {400, 600}, ccc4f(0, 0, 0, 0.7f));
    
    // Draw tabs at top
    std::vector<std::string> tabs = {"Gameplay", "Physics", "Visual", "Repeat Clicks"};
    
    // Draw tab buttons and content based on activeTab
    // This would be expanded with actual UI elements
}
