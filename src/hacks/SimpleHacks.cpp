#if !defined(__ANDROID__)
#include "Common.h"
#include "Settings.hpp"

#include <Geode/modify/HardStreak.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(HardStreak)
{
	void updateStroke(float dt)
	{
		if (Settings::get<bool>("player/trail/enabled", false))
		{
			float trailSize = Settings::get<float>("player/trail/size", 1.f);
			MBO(float, this, 0x168) = trailSize;

			if (Settings::get<bool>("player/trail/color/enabled", false))
			{
				float trailColor[3]{
					Settings::get<float>("player/trail/color/r", 1.f),
					Settings::get<float>("player/trail/color/g", 1.f),
					Settings::get<float>("player/trail/color/b", 1.f)
				};

				this->setColor({
					static_cast<unsigned char>(trailColor[0] * 255),
					static_cast<unsigned char>(trailColor[1] * 255),
					static_cast<unsigned char>(trailColor[2] * 255)}
				);
			}
		}

		HardStreak::updateStroke(dt);
	}
};

class $modify(PlayLayer)
{
	struct Fields
	{
		geode::Patch* AnticheatPatch = nullptr;
	};

	void resetLevel()
	{
		bool instantComplete = Settings::get<bool>("level/instant_complete", false);

		if (instantComplete)
		{
			// skips the whole if check that checks for time in level and a bunch of other stuff
			m_fields->AnticheatPatch = Mod::get()->patch(reinterpret_cast<void*>(base::get() + 0x2DDC03), { 0xEB, 0x53 }).unwrap();
			m_fields->AnticheatPatch->enable();
		}

		PlayLayer::resetLevel();

		if (instantComplete)
		{
			this->playPlatformerEndAnimationToPos({ .0f, 105.f }, true);

			m_fields->AnticheatPatch->disable();
		}
	}
};

#endif // !__ANDROID__
