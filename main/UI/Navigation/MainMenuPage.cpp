#include "MainMenuPage.hpp"
#include "UI/Navigation/Routes.hpp"
#include <esp_sleep.h>

#include "RC.hpp"

namespace pizda {
	MainMenuPage::MainMenuPage() {
		title.setText("Main menu");

		// Face
		faceItem.setTitle("Display");
		faceItem.setRoute(&Routes::face);
		menu.addItem(&faceItem);

		// Waypoints
		waypointsItem.setTitle("Waypoints");
		waypointsItem.setRoute(&Routes::waypoints);
		menu.addItem(&waypointsItem);

		// MCP
		MCPItem.setTitle("MCP");
		MCPItem.setRoute(&Routes::MCP);
		menu.addItem(&MCPItem);

		// AHRS
		AHRSSettingsItem.setTitle("AHRS");
		AHRSSettingsItem.setRoute(&Routes::AHRSSettings);
		menu.addItem(&AHRSSettingsItem);

		// Theme
		themeItem.setTitle("Theme");
		themeItem.setRoute(&Routes::themeSettings);
		menu.addItem(&themeItem);

		// Sleep
		sleepItem.setTitle("Sleep");
		sleepItem.setDefaultTitleColor(&Theme::speedBarRed);
		sleepItem.setActiveBackgroundColor(&Theme::speedBarRed);
		sleepItem.setActiveTitleColor(&Theme::bg1);

		sleepItem.setOnPress([] {
			RC::getInstance().sleep();
		});

		menu.addItem(&sleepItem);

		// Back
		backItem.setBackStyle();

		backItem.setOnPress([] {
			RC::getInstance().setFaceRouteFromSettings();
		});

		menu.addItem(&backItem);

		menu.setSelectedIndex(0);
	}
}
