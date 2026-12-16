#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "Types/SettingsInterface.hpp"
#include "UI/Navigation/Page.hpp"

namespace pizda {
	using namespace YOBA;

	class FacePage : public MenuPage {
		public:
			FacePage();

			FunctionMenuItem PFDItem {};
			FunctionMenuItem chronoItem {};
			FunctionMenuItem rawGNSSItem {};
			RouteMenuItem backItem {};
	};
}