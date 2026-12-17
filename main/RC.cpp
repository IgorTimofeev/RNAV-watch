#include <RC.hpp>

#include <Units.hpp>
#include <EMAFilter.hpp>

#include <esp_sleep.h>
#include <format>

#include "Resources/Images.hpp"

namespace pizda {
	using namespace YOBA;

	RC& RC::getInstance() {
		static auto instance = RC();

		return instance;
	}

	void RC::start() {
		// SPI comes first
		SPIBusSetup();

		// Display
		displayInterface.setup(
			Config::SPI::MOSI,
			Config::SPI::SCK,
			Config::display::SS,
			Config::display::DC,
			Config::display::RST,

			Config::SPI::hostDevice,
			Config::display::SPIMode,
			Config::display::SPIFrequencyHz
		);

		display.setup(
			&displayInterface,
			Size(240, 240),
			Rotation::none,
			ColorModel::RGB565
		);

		renderer.setup();
		renderer.setTarget(&display);

		// Rendering splash screen
		renderer.clear(&Theme::bg1);
		renderer.putImage(Rectangle(display.getSize()), &Images::splashScreen);
		renderer.flush();

		// Turning display on
		display.turnOn();

		// Settings
		settings.readAll();

		// Buttons
		buttonUp.setup();
		buttonMiddle.setup();
		buttonDown.setup();

		// Sleep
		sleepSetup();

		// GNSS
		ahrs.setup();
		ahrs.updateUpdatingIntervalFromSettings();

		// UI
		updateThemeFromSettings();
		updatePerformanceProfileFromSettings();
		application.setRenderer(&renderer);
		application.setBackgroundColor(&Theme::bg1);

		application.addHID(&buttonUp);
		application.addHID(&buttonMiddle);
		application.addHID(&buttonDown);

		setFaceRouteFromSettings();

		// This shit is blazingly 🔥 fast 🚀, so letting user enjoy logo for a few moments
		vTaskDelay(pdMS_TO_TICKS(1000));

		while (true) {
			const auto time = esp_timer_get_time();

			interpolateData();

			application.tick();
			application.updateLayout();
			application.render();

			// Skipping remaining tick time if any
			const auto deltaTime = esp_timer_get_time() - time;

			vTaskDelay(
				deltaTime < mainTickInterval
				? pdMS_TO_TICKS((mainTickInterval - deltaTime) / 1000)
				: 1
			);
		}
	}

	void RC::updateThemeFromSettings() const {
		switch (settings.interface.theme) {
			case SettingsInterfaceTheme::dark:
				Theme::setDark();
				break;

			default:
				Theme::setBright();
				break;
		}
	}

	void RC::updatePerformanceProfileFromSettings() {
		switch (settings.nav.performanceProfile) {
			case SettingsNavPerformanceProfile::onFoot:
				performanceProfile.setOnFoot();
				break;
			case SettingsNavPerformanceProfile::cycling:
				performanceProfile.setCycling();
				break;
			case SettingsNavPerformanceProfile::diamondDA40:
				performanceProfile.setDiamondDA40();
				break;
		}
	}

	const Route* RC::getRoute() const {
		return selectedRoute;
	}

	void RC::setRoute(const Route* route) {
		if (selectedPage) {
			application -= selectedPage;
			delete selectedPage;
		}

		selectedRoute = route;
		selectedPage = selectedRoute->buildElement();
		application += selectedPage;
	}

	void RC::interpolateData() {
		const auto deltaTimeUs = esp_timer_get_time() - dataInterpolationTime;

		// Normal
		float EMAFilterFactor = EMAFilter::getDeltaTimeUsFactor(0.8f, deltaTimeUs);

		const auto isAHRSAligned = ahrs.getState() == AHRSState::aligned;

		speedKt = EMAFilter::apply(speedKt, isAHRSAligned ? Units::convertSpeed(ahrs.getSpeedMps(), SpeedUnit::meterPerSecond, SpeedUnit::knot) : 0, EMAFilterFactor);
		altitudeFt = EMAFilter::apply(altitudeFt, isAHRSAligned ? Units::convertDistance(ahrs.getAltitudeM(), DistanceUnit::meter, DistanceUnit::foot) : 0, EMAFilterFactor);

		// Course
		if (speedKt > 2) {
			const auto targetCourseDeg = ahrs.getCourseDeg();
			const auto courseLPFFactor = EMAFilter::getDeltaTimeUsFactor(1.0f, deltaTimeUs);

			// Clockwise
			if (courseDeg > 270 && targetCourseDeg < 90) {
				courseDeg = courseDeg - 360;
				courseDeg = EMAFilter::apply(courseDeg, targetCourseDeg, courseLPFFactor);
			}
			// Counter-clockwise
			else if (targetCourseDeg > 270 && courseDeg < 90) {
				courseDeg = EMAFilter::apply(courseDeg, targetCourseDeg - 360, courseLPFFactor);
				courseDeg = Math::normalizeAngleDeg360(courseDeg);
			}
			else {
				courseDeg = EMAFilter::apply(courseDeg, targetCourseDeg, courseLPFFactor);
			}
		}

		// Slow
		EMAFilterFactor = EMAFilter::getDeltaTimeUsFactor(0.5f, deltaTimeUs);

		speedTrendKt = EMAFilter::apply(speedTrendKt, isAHRSAligned ? Units::convertSpeed(ahrs.getSpeedTrendMps(), SpeedUnit::meterPerSecond, SpeedUnit::knot) : 0, EMAFilterFactor);
		altitudeTrendFt = EMAFilter::apply(altitudeTrendFt, isAHRSAligned ? Units::convertDistance(ahrs.getAltitudeTrendM(), DistanceUnit::meter, DistanceUnit::foot) : 0, EMAFilterFactor);

		waypoint1BearingDeg = EMAFilter::apply(waypoint1BearingDeg, ahrs.getWaypoint1BearingDeg(), EMAFilterFactor);
		waypoint2BearingDeg = EMAFilter::apply(waypoint2BearingDeg, ahrs.getWaypoint2BearingDeg(), EMAFilterFactor);

		// ESP_LOGI("CDI", "gps lat: %f, lon: %f", Math::toDegrees(gps.getLatitudeRad()), Math::toDegrees(gps.getLongitudeRad()));
		// ESP_LOGI("CDI", "Bearing deg: %f", WPTBearingDeg);
		// ESP_LOGI("CDI", "dist: %f", WPTDistanceM);
		// ESP_LOGI("CDI", "WPTCourseDeviationDeg deg: %f", WPTCourseDeviationDeg);

		dataInterpolationTime = esp_timer_get_time();
	}

	void RC::SPIBusSetup() const {
		spi_bus_config_t busConfig {};
		busConfig.mosi_io_num = Config::SPI::MOSI;
		busConfig.miso_io_num = Config::SPI::MISO;
		busConfig.sclk_io_num = Config::SPI::SCK;
		busConfig.quadwp_io_num = -1;
		busConfig.quadhd_io_num = -1;
		busConfig.max_transfer_sz = static_cast<int32_t>(display.getSize().getSquare()) * 2;

		ESP_ERROR_CHECK(spi_bus_initialize(Config::SPI::hostDevice, &busConfig, SPI_DMA_CH_AUTO));
	}

	void RC::sleepSetup() {
		ESP_ERROR_CHECK(gpio_wakeup_enable(Config::buttons::middle, GPIO_INTR_LOW_LEVEL));
		ESP_ERROR_CHECK(esp_sleep_enable_gpio_wakeup());
	}

	void RC::sleep() {
		ESP_LOGI("RC", "Light sleep started");

		// Waiting for button release
		while (buttonMiddle.isPressed())
			vTaskDelay(pdMS_TO_TICKS(10));

		// Turning off peripherals for power saving
		display.turnOff();

		// Zzzzz....
		ESP_ERROR_CHECK(esp_light_sleep_start());

		// Moving to active face
		setFaceRouteFromSettings();
		application.render();

		// Turning peripherals on again
		display.turnOn();

		ESP_LOGI("RC", "Light sleep finished");
	}

	void RC::setFaceRouteFromSettings() {
		switch (settings.interface.face) {
			case SettingsInterfaceFace::PFD:
				setRoute(&Routes::PFD);
				break;
			case SettingsInterfaceFace::chrono:
				setRoute(&Routes::chrono);
				break;
			case SettingsInterfaceFace::rawGNSS:
				setRoute(&Routes::rawGNSS);
				break;
		}
	}
}
