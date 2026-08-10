#pragma once
#include <Geode/Geode.hpp>

class GameplayFeatures {
public:
    static void init();
    static void update(PlayLayer* pl, float dt);
    
    // Feature toggles
    static bool clickGreenDashOrbs;
    static bool clickBlackOrbs;
    static bool easyBlackOrbUFO;
    static bool clickJumpPads;
    static bool clickGravityPads;
    static bool maintainGravity;
    static bool maintainGravityV2;
    static bool autoStraightFly;
    static bool autoStraightUFO;
    static bool autoclickerP1;
    static bool autoclickerP2;
    static bool noclip;
    static bool autoSwift;
    static bool extraClicks;
    static bool twoPlayerControlLink;
    static bool delayedTwoPlayerControlLink;
    static bool waveAutoSolve;
    static bool slopeWaveSpam;
    static bool movingWaveGapSpam;
};
