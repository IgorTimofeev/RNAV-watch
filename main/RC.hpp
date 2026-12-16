#pragma once

#include <cstdint>

#include <YOBA/Core.hpp>
#include <hardware1/AHRS/AHRS.hpp>
#include <hardware1/KorryButton.hpp>
#include <Config.hpp>

#include <Types/Settings.hpp>
#include <Types/PerformanceProfile.hpp>

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>
#include <YOBA/Rendering.hpp>
#include <YOBA/Hardware.hpp>

#include "UI/Theme.hpp"
#include "UI/Navigation/Routes.hpp"

#include "Config.hpp"

namespace pizda {
	using namespace YOBA;

	class RC {
		public:
			Settings settings {};
			AHRS ahrs {};

			SPIDisplayInterface displayInterface {};
			GC9A01Display display {};

			RGB565BufferedRenderer renderer {};

			KorryButton buttonUp {
				KorryButtonType::up,
				Config::Buttons::up
			};

			KorryButton buttonMiddle {
				KorryButtonType::middle,
				Config::Buttons::middle
			};

			KorryButton buttonDown {
				KorryButtonType::down,
				Config::Buttons::down
			};

			Application application {};
			PerformanceProfile performanceProfile {};

			float courseDeg = 0;

			float altitudeFt = 0;
			float altitudeTrendFt = 0;
			float altitudeMinimumsFt = 80;

			float speedKt = 0;
			float speedTrendKt = 0;

			float waypoint1BearingDeg = 0;
			float waypoint2BearingDeg = 0;

			static RC& getInstance();

			void setup();
			void tick();

			const Route* getRoute() const;
			void setRoute(const Route* route);

			void updateThemeFromSettings() const;
			void updatePerformanceProfileFromSettings();
			void sleep();
			void setFaceRouteFromSettings();

		private:
			RC() = default;

			constexpr static uint32_t mainTickInterval = 1'000'000 / 30;
			constexpr static uint32_t computePrimaryTickInterval = 1'000'000 / 30;

			const Route* selectedRoute = nullptr;
			Element* selectedPage = nullptr;

			int64_t computingPrimaryTickTime = 0;

			void SPIBusSetup() const;
			static void sleepSetup();
			void computeStuff();
	};
}
