#include "MCPPage.hpp"
#include "UI/Navigation/Routes.hpp"
#include "RC.hpp"

namespace pizda {
	MCPPage::MCPPage() {
		title.setText("PFD settings");

		auto& rc = RC::getInstance();

		// Speed
		speedItem.setTitle("Speed: ");
		speedItem.setValue(rc.settings.PFD.speedKt);

		speedItem.setOnInput([&rc, this] {
			rc.settings.PFD.speedKt = speedItem.getValue();
			rc.settings.PFD.writeLater();
		});

		menu.addItem(&speedItem);

		// Altitude
		altitudeItem.setTitle("Altitude: ");
		altitudeItem.setValue(rc.settings.PFD.altitudeFt);

		altitudeItem.setOnInput([&rc, this] {
			rc.settings.PFD.altitudeFt = altitudeItem.getValue();
			rc.settings.PFD.writeLater();
		});

		menu.addItem(&altitudeItem);

		// Pressure
		pressureItem.setTitle("Baro: ");
		pressureItem.setValue(rc.settings.PFD.pressureHPA);

		pressureItem.setOnInput([&rc, this] {
			rc.settings.PFD.pressureHPA = pressureItem.getValue();
			rc.settings.PFD.writeLater();
		});

		menu.addItem(&pressureItem);

		// Minimums
		minimumsItem.setTitle("Minimums: ");
		minimumsItem.setValue(rc.settings.PFD.minimumsFt);

		minimumsItem.setOnInput([&rc, this] {
			rc.settings.PFD.minimumsFt = minimumsItem.getValue();
			rc.settings.PFD.writeLater();
		});

		menu.addItem(&minimumsItem);

		// Performance profile
		performanceProfileMenuItem.setTitle("Perf profile");
		performanceProfileMenuItem.setRoute(&Routes::performanceProfile);
		menu.addItem(&performanceProfileMenuItem);

		// Back
		backItem.setBackStyle();
		backItem.setRoute(&Routes::mainMenu);
		menu.addItem(&backItem);

		menu.setSelectedIndex(0);
	}
}
