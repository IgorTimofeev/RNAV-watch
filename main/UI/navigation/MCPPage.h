#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/navigation/page.h"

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