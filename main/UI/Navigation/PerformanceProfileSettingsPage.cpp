#include "PerformanceProfileSettingsPage.hpp"

#include "RC.hpp"
#include "UI/Navigation/Routes.hpp"

namespace pizda {
	PerformanceProfileMenuItem::PerformanceProfileMenuItem(const SettingsNavPerformanceProfile performanceProfile) : performanceProfile(performanceProfile) {
		switch (performanceProfile) {
			case SettingsNavPerformanceProfile::onFoot:
				setTitle("On foot");
				break;
			case SettingsNavPerformanceProfile::cycling:
				setTitle("Cycling");
				break;
			case SettingsNavPerformanceProfile::diamondDA40:
				setTitle("Diamond DA-40");
				break;
		}
	}

	bool PerformanceProfileMenuItem::isSelected() const {
		return RC::getInstance().settings.nav.performanceProfile == performanceProfile;
	}

	void PerformanceProfileMenuItem::onSelectionRequested() {
		auto& rc = RC::getInstance();
		rc.settings.nav.performanceProfile = performanceProfile;
		rc.settings.nav.writeLater();

		rc.updatePerformanceProfileFromSettings();

		invalidate();
	}

	PerformanceProfileSettingsPage::PerformanceProfileSettingsPage() {
		title.setText("Performance profile");

		menu.addItem(&footItem);
		menu.addItem(&cyclingItem);
		menu.addItem(&diamondDA40Item);

		backItem.setBackStyle();
		backItem.setRoute(&Routes::mainMenu);
		menu.addItem(&backItem);

		menu.setSelectedIndex(0);
	}
}
