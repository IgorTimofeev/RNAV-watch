#include "WaypointsPage.hpp"

#include "RC.hpp"
#include "UI/Navigation/Routes.hpp"

namespace pizda {
	WaypointPage::WaypointPage() {
		auto& rc = RC::getInstance();
		const auto waypointIndex = WaypointMenuItem::getLastWaypointIndex();
		const auto& waypoint = rc.settings.nav.waypoints[waypointIndex];

		title.setText(waypoint.name);

		// Nav
		navItem.setTitle("As destination");

		navItem.setOnPress([&rc, waypointIndex, &waypoint] {
			rc.settings.nav.waypoint1Index = waypointIndex;

			// Setting wpt crs to brg
			rc.settings.nav.waypoint1CourseDeg = static_cast<uint16_t>(Math::normalizeAngleDeg360(Math::toDegrees(GeoCoordinates::getBearing(
				rc.ahrs.getLatitudeRad(),
				rc.ahrs.getLongitudeRad(),
				waypoint.coordinates.getLatitude(),
				waypoint.coordinates.getLongitude()
			))));

			rc.settings.nav.writeLater();

			rc.setFaceRouteFromSettings();
		});

		menu.addItem(&navItem);

		// Bearing
		bearingItem.setTitle("As bearing");

		bearingItem.setOnPress([&rc, waypointIndex] {
			rc.settings.nav.waypoint2Index = waypointIndex;
			rc.settings.nav.writeLater();

			rc.setFaceRouteFromSettings();
		});

		menu.addItem(&bearingItem);

		// Edit
		editItem.setTitle("Edit");

		editItem.setOnPress([&rc, waypointIndex] {
			WaypointEditPage::waypointIndex = waypointIndex;

			rc.setRoute(&Routes::waypointEdit);
		});

		menu.addItem(&editItem);

		// Delete
		if (rc.settings.nav.waypoints.size() > 1) {
			deleteItem.setTitle("Delete");
			deleteItem.setActiveBackgroundColor(&Theme::red);
			deleteItem.setDefaultTitleColor(&Theme::red);
			deleteItem.setActiveTitleColor(&Theme::bg1);

			deleteItem.setOnPress([&rc, waypointIndex] {
				if (waypointIndex <= rc.settings.nav.waypoint1Index)
					rc.settings.nav.waypoint1Index = 0;

				if (waypointIndex <= rc.settings.nav.waypoint2Index)
					rc.settings.nav.waypoint2Index = 0;

				rc.settings.nav.waypoints.erase(rc.settings.nav.waypoints.begin() + waypointIndex);
				rc.settings.nav.writeLater();

				rc.setRoute(&Routes::waypoints);
			});

			menu.addItem(&deleteItem);
		}

		// Back
		backItem.setBackStyle();
		backItem.setRoute(&Routes::waypoints);
		menu.addItem(&backItem);

		menu.setSelectedIndex(0);
	}
}
