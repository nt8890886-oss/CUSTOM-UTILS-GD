#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include "menu.hpp"
#include "features/gameplay.hpp"
#include "features/physics.hpp"
#include "features/visual.hpp"
#include "features/repeat_clicks.hpp"

using namespace geode::prelude;

class $modify(PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects))
            return false;
        
        // Initialize mod features
        GameplayFeatures::init();
        PhysicsFeatures::init();
        VisualFeatures::init();
        RepeatClicksFeatures::init();
        
        return true;
    }
    
    void update(float dt) {
        PlayLayer::update(dt);
        
        // Update all active features
        GameplayFeatures::update(this, dt);
        PhysicsFeatures::update(this, dt);
        VisualFeatures::update(this, dt);
        RepeatClicksFeatures::update(this, dt);
    }
};

$on_mod(Loaded) {
    CustomUtilsMenu::setup();
}
