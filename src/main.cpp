#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/FMODAudioEngine.hpp>

using namespace geode::prelude;

bool g_isPlayerDying = false;

class $modify(PlayerObject) {
    void playerDestroyed(bool p0) {

        if (m_isDead) {
            PlayerObject::playerDestroyed(p0);
            return;
        }

        g_isPlayerDying = true;

        PlayerObject::playerDestroyed(p0);

        g_isPlayerDying = false;

        auto customSoundPath = Mod::get()->getSettingValue<std::filesystem::path>("death-sound");
        if (!customSoundPath.empty() && std::filesystem::exists(customSoundPath)) {
            FMOD::System* system = FMODAudioEngine::sharedEngine()->m_system;
            FMOD::Sound* customSound = nullptr;

            std::string finalPath = customSoundPath.generic_string();

            FMOD_RESULT result = system->createSound(finalPath.c_str(), FMOD_DEFAULT, nullptr, &customSound);

            if (result == FMOD_OK) {
                FMOD::Channel* channel = nullptr;
      
                system->playSound(customSound, nullptr, false, &channel);
                if (channel) {
                    
                    channel->setVolume(FMODAudioEngine::sharedEngine()->m_sfxVolume);
                }
            }
            else {
                log::error("FMOD rechazo el archivo. Error: {}", (int)result);
            }
        }
    }
};

class $modify(FMODAudioEngine) {

    void playEffect(gd::string p0, float p1, float p2, float p3) {
        
        if (g_isPlayerDying) return;
        FMODAudioEngine::playEffect(p0, p1, p2, p3);
    }

    void playEffectAdvanced(gd::string p0, float p1, float p2, float p3, float p4, bool p5, bool p6, int p7, int p8, int p9, int p10, bool p11, int p12, bool p13, bool p14, int p15, int p16, int p17, int p18) {
        
        if (g_isPlayerDying) return;
        FMODAudioEngine::playEffectAdvanced(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16, p17, p18);
    }
};