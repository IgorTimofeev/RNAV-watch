#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Navigation/Page.hpp"

namespace pizda {
	using namespace YOBA;

	class AHRSSettingsPage : public MenuPage {
		public:
			AHRSSettingsPage();

			IntInputMenuItem updatingIntervalItem {};

			BoolMenuItem GPSSystemItem {};
			BoolMenuItem BeiDouSystemItem {};
			BoolMenuItem GLONASSSystemItem {};

			BoolMenuItem simulationItem {};

			RouteMenuItem backItem {};
	};
}