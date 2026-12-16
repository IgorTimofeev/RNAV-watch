#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Navigation/Page.hpp"

namespace pizda {
	using namespace YOBA;

	class WaypointPage : public MenuPage {
		public:
			WaypointPage();

			FunctionMenuItem navItem {};
			FunctionMenuItem bearingItem {};
			FunctionMenuItem editItem {};
			FunctionMenuItem deleteItem {};
			RouteMenuItem backItem {};
	};
}