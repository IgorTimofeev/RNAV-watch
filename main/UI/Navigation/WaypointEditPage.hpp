#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Navigation/Page.hpp"

namespace pizda {
	using namespace YOBA;

	class WaypointEditPage : public MenuPage {
		public:
			WaypointEditPage();

			static int32_t waypointIndex;

			AZTextMenuItem nameItem {};
			FloatInputMenuItem latItem {};
			FloatInputMenuItem lonItem {};
			IntInputMenuItem altItem {};

			FunctionMenuItem confirmItem {};
			RouteMenuItem backItem {};
	};
}