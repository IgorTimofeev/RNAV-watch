#include "AHRSSettingsPage.hpp"
#include "UI/Navigation/Routes.hpp"
#include "RC.hpp"

namespace pizda {
	AHRSSettingsPage::AHRSSettingsPage() {
		title.setText("AHRS settings");

		auto& rc = RC::getInstance();

		// Updating interval
		updatingIntervalItem.setTitle("UPD: ");
		updatingIntervalItem.setValue(rc.settings.AHRS.updatingIntervalMs);
		updatingIntervalItem.setSuffix(" ms");

		updatingIntervalItem.setOnInput([this, &rc] {
			rc.settings.AHRS.updatingIntervalMs = updatingIntervalItem.getValue();
			rc.settings.AHRS.writeLater();

			rc.ahrs.updateUpdatingIntervalFromSettings();
		});

		menu.addItem(&updatingIntervalItem);

		// GPS
		GPSSystemItem.setTitle("GPS");
		GPSSystemItem.setValue(rc.settings.AHRS.GPS);

		GPSSystemItem.setOnValueChanged([this, &rc] {
			rc.settings.AHRS.GPS = GPSSystemItem.getValue();
			rc.settings.AHRS.writeLater();

			rc.ahrs.updateSystemsFromSettings();
		});

		menu.addItem(&GPSSystemItem);

		// BeiDou
		BeiDouSystemItem.setTitle("BeiDou");
		BeiDouSystemItem.setValue(rc.settings.AHRS.BeiDou);

		BeiDouSystemItem.setOnValueChanged([this, &rc] {
			rc.settings.AHRS.BeiDou = BeiDouSystemItem.getValue();
			rc.settings.AHRS.writeLater();

			rc.ahrs.updateSystemsFromSettings();
		});

		menu.addItem(&BeiDouSystemItem);

		// GLONASS
		GLONASSSystemItem.setTitle("GLONASS");
		GLONASSSystemItem.setValue(rc.settings.AHRS.GLONASS);

		GLONASSSystemItem.setOnValueChanged([this, &rc] {
			rc.settings.AHRS.GLONASS = GLONASSSystemItem.getValue();
			rc.settings.AHRS.writeLater();

			rc.ahrs.updateSystemsFromSettings();
		});

		menu.addItem(&GLONASSSystemItem);

		// Simulation
		simulationItem.setTitle("Simulation");
		simulationItem.setValue(rc.settings.AHRS.simulation);

		simulationItem.setOnValueChanged([this, &rc] {
			rc.settings.AHRS.simulation = simulationItem.getValue();
			rc.settings.AHRS.writeLater();
		});

		menu.addItem(&simulationItem);

		// Back
		backItem.setBackStyle();
		backItem.setRoute(&Routes::mainMenu);
		menu.addItem(&backItem);

		menu.setSelectedIndex(0);
	}
}
