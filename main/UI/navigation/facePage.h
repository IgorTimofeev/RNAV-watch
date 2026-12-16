#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "types/settingsInterface.h"
#include "UI/navigation/page.h"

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