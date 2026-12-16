#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Navigation/Page.hpp"

namespace pizda {
	using namespace YOBA;

	class MainMenuPage : public MenuPage {
		public:
			MainMenuPage();

			RouteMenuItem faceItem {};
			RouteMenuItem waypointsItem {};
			RouteMenuItem MCPItem {};
			RouteMenuItem AHRSSettingsItem {};
			RouteMenuItem themeItem {};
			FunctionMenuItem sleepItem {};
			FunctionMenuItem backItem {};
	};
}