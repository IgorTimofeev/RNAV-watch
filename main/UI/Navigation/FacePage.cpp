#include "FacePage.hpp"

#include "RC.hpp"
#include "UI/Navigation/Routes.hpp"

namespace pizda {
	FacePage::FacePage() {
		title.setText("Theme");

		auto& rc = RC::getInstance();

		// PFD
		PFDItem.setTitle("PFD");

		PFDItem.setOnPress([&rc] {
			rc.settings.interface.face = SettingsInterfaceFace::PFD;
			rc.settings.interface.writeLater();

			rc.setFaceRouteFromSettings();
		});

		menu.addItem(&PFDItem);

		// Chrono
		chronoItem.setTitle("Chrono");

		chronoItem.setOnPress([&rc] {
			rc.settings.interface.face = SettingsInterfaceFace::chrono;
			rc.settings.interface.writeLater();

			rc.setFaceRouteFromSettings();
		});

		menu.addItem(&chronoItem);

		// RAW GNSS
		rawGNSSItem.setTitle("Raw GNSS");

		rawGNSSItem.setOnPress([&rc] {
			rc.settings.interface.face = SettingsInterfaceFace::rawGNSS;
			rc.settings.interface.writeLater();

			rc.setFaceRouteFromSettings();
		});

		menu.addItem(&rawGNSSItem);

		// Back
		backItem.setBackStyle();
		backItem.setRoute(&Routes::mainMenu);
		menu.addItem(&backItem);

		menu.setSelectedIndex(0);
	}
}
