#pragma once

#include "Route.hpp"

#include "UI/Navigation/PFDPage.hpp"
#include "UI/Navigation/MainMenuPage.hpp"
#include "UI/Navigation/WaypointsPage.hpp"
#include "UI/Navigation/WaypointPage.hpp"
#include "UI/Navigation/WaypointEditPage.hpp"
#include "UI/Navigation/RawGNSSPage.hpp"
#include "UI/Navigation/MCPPage.hpp"
#include "UI/Navigation/AHRSSettingsPage.hpp"
#include "UI/Navigation/ThemeSettingsPage.hpp"
#include "UI/Navigation/PerformanceProfileSettingsPage.hpp"
#include "UI/Navigation/ChronoPage.hpp"
#include "UI/Navigation/FacePage.hpp"

namespace pizda {
	class Routes {
		public:
			constexpr static ElementRoute<PFDPage> PFD {};

			constexpr static ElementRoute<MainMenuPage> mainMenu {};
			constexpr static ElementRoute<WaypointsPage> waypoints {};
			constexpr static ElementRoute<WaypointPage> waypoint {};
			constexpr static ElementRoute<WaypointEditPage> waypointEdit {};
			constexpr static ElementRoute<RawGNSSPage> rawGNSS {};
			constexpr static ElementRoute<MCPPage> MCP {};
			constexpr static ElementRoute<ChronoPage> chrono {};
			constexpr static ElementRoute<FacePage> face {};

			constexpr static ElementRoute<ThemeSettingsPage> themeSettings {};
			constexpr static ElementRoute<PerformanceProfileSettingsPage> performanceProfile {};
			constexpr static ElementRoute<AHRSSettingsPage> AHRSSettings {};
	};
}