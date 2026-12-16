#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Navigation/Page.hpp"

namespace pizda {
	using namespace YOBA;

	class MCPPage : public MenuPage {
		public:
			MCPPage();

			IntInputMenuItem speedItem {};
			IntInputMenuItem altitudeItem {};
			IntInputMenuItem pressureItem {};
			IntInputMenuItem minimumsItem {};
			RouteMenuItem performanceProfileMenuItem {};
			RouteMenuItem backItem {};
	};
}