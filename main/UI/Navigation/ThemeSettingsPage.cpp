#include "ThemeSettingsPage.hpp"

#include "RC.hpp"
#include "UI/Navigation/Routes.hpp"

namespace pizda {
	ThemeMenuItem::ThemeMenuItem(const SettingsInterfaceTheme theme): theme(theme) {
		setTitle(theme == SettingsInterfaceTheme::dark ? "Dark" : "Bright");
	}

	bool ThemeMenuItem::isSelected() const {
		return RC::getInstance().settings.interface.theme == theme;
	}

	void ThemeMenuItem::onSelectionRequested() {
		auto& rc = RC::getInstance();
		rc.settings.interface.theme = theme;
		rc.settings.interface.writeLater();

		rc.updateThemeFromSettings();

		invalidate();
	}

	ThemeSettingsPage::ThemeSettingsPage() {
		title.setText("Theme");

		menu.addItem(&darkItem);
		menu.addItem(&brightItem);

		backItem.setBackStyle();
		backItem.setRoute(&Routes::mainMenu);
		menu.addItem(&backItem);

		menu.setSelectedIndex(0);
	}
}
