#pragma once

#include "SettingsPFD.hpp"
#include "SettingsNav.hpp"
#include "SettingsAHRS.hpp"
#include "SettingsInterface.hpp"

namespace pizda {
	using namespace YOBA;

	class Settings {
		public:
			SettingsPFD PFD {};
			SettingsNav nav {};
			SettingsAHRS AHRS {};
			SettingsInterface interface {};

			void readAll() {
				PFD.read();
				nav.read();
				AHRS.read();
				interface.read();
			}
	};
}
