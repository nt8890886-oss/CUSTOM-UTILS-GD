#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/ui/GeodeUI.hpp>

using namespace geode::prelude;

// trang thai cho 2P link
static float g_time = 0.f;
static bool g_used = false;
static std::vector<std::tuple<float, bool, int>> g_queue;

static bool on(char const* key) {
    return Mod::get()->getSettingValue<bool>(key);
}

#include <Geode/modify/GJBaseGameLayer.hpp>
class $modify(GJBaseGameLayer) {
    void handleButton(bool down, int button, bool isPlayer1) {
        GJBaseGameLayer::handleButton(down, button, isPlayer1);
        if (!PlayLayer::get()) return;

        if (on("extra-clicks") && down && button == 1) {
            g_used = true;
            GJBaseGameLayer::handleButton(false, button, isPlayer1);
            GJBaseGameLayer::handleButton(true, button, isPlayer1);
        }

        // P1 dieu khien ca P2
        if (!isPlayer1) return;
        if (on("delayed-link")) {
            g_used = true;
            float delay = Mod::get()->getSettingValue<int64_t>("link-delay") / 1000.f;
            g_queue.emplace_back(g_time + delay, down, button);
        } else if (on("2p-link")) {
            g_used = true;
            GJBaseGameLayer::handleButton(down, button, false);
        }
    }
};

class $modify(UtilsPlayLayer, PlayLayer) {
    struct Fields {
        float timer = 0.f;
        bool holdP1 = false;
        bool holdP2 = false;
        bool cheated = false;
        bool autoHold = false;
        bool touched = false;
        float targetY = -1.f;
    };

    void press(bool down) {
        if (m_fields->autoHold == down) return;
        m_fields->autoHold = down;
        this->handleButton(down, 1, true);
    }

    void assist() {
        auto f = m_fields.self();
        auto p = m_player1;
        if (!p) return;

        // tu bam orb xanh la (dash) va orb den
        bool orb = false;
        if (p->m_touchingRings) {
            for (auto ring : CCArrayExt<GameObject*>(p->m_touchingRings)) {
                if (on("click-green-orbs") && ring->m_objectType == GameObjectType::DashRing) orb = true;
                if (on("click-black-orbs") && ring->m_objectType == GameObjectType::DropRing) orb = true;
            }
        }
        if (orb) {
            if (!f->touched) { f->cheated = true; press(false); press(true); }
            f->touched = true;
            return;
        }
        if (f->touched) { f->touched = false; press(false); }

        // giu do cao khi bay ship / UFO
        if ((p->m_isShip && on("straight-fly")) || (p->m_isBird && on("straight-ufo"))) {
            f->cheated = true;
            float y = p->getPositionY();
            if (f->targetY < 0.f) f->targetY = y;
            bool low = p->m_isUpsideDown ? y > f->targetY : y < f->targetY;
            if (p->m_isBird) press(false);
            press(low);
            return;
        }
        f->targetY = -1.f;

        // spam wave
        if (p->m_isDart && (on("gap-spam") || (on("slope-spam") && p->m_isOnSlope))) {
            f->cheated = true;
            press(!f->autoHold);
            return;
        }
        press(false);
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (object != m_anticheatSpike && Mod::get()->getSettingValue<bool>("noclip")) {
            m_fields->cheated = true;
            return;
        }
        PlayLayer::destroyPlayer(player, object);
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        g_time += dt;
        while (!g_queue.empty() && std::get<0>(g_queue.front()) <= g_time) {
            auto [when, down, button] = g_queue.front();
            g_queue.erase(g_queue.begin());
            this->handleButton(down, button, false);
        }

        this->assist();

        bool p1 = Mod::get()->getSettingValue<bool>("autoclicker-p1");
        bool p2 = Mod::get()->getSettingValue<bool>("autoclicker-p2");
        auto f = m_fields.self();

        // tha nut neu vua tat autoclicker
        if (!p1 && f->holdP1) { f->holdP1 = false; this->handleButton(false, 1, true); }
        if (!p2 && f->holdP2) { f->holdP2 = false; this->handleButton(false, 1, false); }
        if (!p1 && !p2) return;

        f->cheated = true;
        f->timer += dt;
        float half = 0.5f / Mod::get()->getSettingValue<int64_t>("cps");
        if (f->timer < half) return;
        f->timer = 0.f;

        if (p1) { f->holdP1 = !f->holdP1; this->handleButton(f->holdP1, 1, true); }
        if (p2) { f->holdP2 = !f->holdP2; this->handleButton(f->holdP2, 1, false); }
    }

    void resetLevel() {
        g_queue.clear();
        g_used = false;
        PlayLayer::resetLevel();
        m_fields->cheated = false;
        m_fields->timer = 0.f;
        m_fields->holdP1 = false;
        m_fields->holdP2 = false;
        m_fields->autoHold = false;
        m_fields->touched = false;
        m_fields->targetY = -1.f;
    }

    // khong luu thanh tich neu da dung hack
    void levelComplete() {
        if (m_fields->cheated || g_used) m_isTestMode = true;
        PlayLayer::levelComplete();
    }
};

// nut logo trong menu tam dung
class $modify(UtilsPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        CCNode* sprite = CCSprite::create("logo-button.png"_spr);
        // khong tai duoc logo thi hien chu CU
        if (!sprite) sprite = ButtonSprite::create("CU");

        auto button = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(UtilsPauseLayer::onCustomUtils)
        );
        button->setID("custom-utils-button"_spr);

        if (auto menu = this->getChildByID("left-button-menu")) {
            menu->addChild(button);
            menu->updateLayout();
        } else {
            // khong co menu trai thi tu tao menu rieng
            auto own = CCMenu::create();
            own->setPosition({100.f, CCDirector::get()->getWinSize().height - 30.f});
            own->addChild(button);
            this->addChild(own, 10);
        }
    }

    void onCustomUtils(CCObject*) {
        openSettingsPopup(Mod::get());
    }
};
