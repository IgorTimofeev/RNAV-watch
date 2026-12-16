#include <format>

#include <Units.hpp>

#include "PFDPage.hpp"
#include "RC.hpp"
#include "hardware1/KorryButton.hpp"
#include "Resources/Images.hpp"
#include "UI/Theme.hpp"
#include "UI/Navigation/Routes.hpp"

namespace pizda {
	void PFDPage::onTick() {
		invalidate();
	}

	void PFDPage::renderTrendArrow(Renderer* renderer, const Point& center, const float trend, const float radPerTrendUnit, const float offsetRad) {
		if (std::abs(trend) <= 1)
			return;

		const auto angleRad = std::clamp(trend * radPerTrendUnit, Math::toRadians(-70.f), Math::toRadians(70.f));

		auto angleFrom = offsetRad;
		auto angleTo = offsetRad + angleRad;

		while (angleFrom < 0)
			angleFrom += std::numbers::pi_v<float> * 2;

		while (angleTo < 0)
			angleTo += std::numbers::pi_v<float> * 2;

		if (std::abs(angleTo - angleFrom) > std::numbers::pi_v<float>) {
			std::swap(angleFrom, angleTo);

			if (angleTo == 0)
				angleTo = Math::toRadians(359.99);
		}

		// ESP_LOGI("pizda", "angleRad: %f, angleFrom: %f, angleTo: %f", Math::toDegrees(angleRad), Math::toDegrees(angleFrom), Math::toDegrees(angleTo));

		renderer->strokeArc(
			center,
			static_cast<uint16_t>(compassRadius + 2),
			angleFrom,
			angleTo,
			&Theme::green
		);
	}

	void PFDPage::renderUnderlayText(Renderer* renderer, const int32_t x, const int32_t y, const Color* color, const std::string_view text) {
		renderer->putText(
			Point(
				x - Theme::fontNormal.getWidth(text) / 2,
				y + sidebarUnderlayHeight / 2 - Theme::fontNormal.getLineHeight() / 2
			),
			&Theme::fontNormal,
			color,
			text
		);
	}

	void PFDPage::renderSpeedLines(Renderer* renderer, const Rectangle& sidebarBounds, const Point& center, const float value) const {
		const auto& rc = RC::getInstance();

		const auto snappedLineValue = static_cast<int32_t>(value / static_cast<float>(rc.performanceProfile.speed.step)) * rc.performanceProfile.speed.step;

		auto lineValue = snappedLineValue;
		Point lineTo;

		const auto computeLineTo = [&lineValue, &lineTo, &center, &rc, value] {
			lineTo =
				center + static_cast<Point>(
					Vector2F(displayRadius - speedBarWidth, 0)
					.rotate(std::numbers::pi_v<float> - (value - static_cast<float>(lineValue)) * rc.performanceProfile.speed.radPerUnit)
				);
		};

		const auto renderLine = [&lineValue, &lineTo, renderer, &rc] {
			const auto isBig = lineValue % rc.performanceProfile.speed.stepBig == 0;
			const auto lineLength = isBig ? sidebarLineLength1 : sidebarLineLength2;

			renderer->strokeHorizontalLine(
				lineTo,
				lineLength,
				&Theme::fg6
			);

			if (isBig) {
				renderer->putText(
					Point(
						lineTo.getX() + lineLength + sidebarLineTextOffset,
						lineTo.getY() - Theme::fontSmall.getLineHeight() / 2
					),
					&Theme::fontSmall,
					&Theme::fg6,
					std::to_string(lineValue)
				);
			}

			return false;
		};

		// Down
		while (true) {
			computeLineTo();

			// ESP_LOGI("pizda", "DOWN lineValue: %f, linetoY: %f", (float) lineValue, (float) lineTo.getY());

			if (lineTo.getY() > sidebarBounds.getY2())
				break;

			renderLine();

			lineValue -= rc.performanceProfile.speed.step;

			if (lineValue < 0)
				break;
		}

		// Up
		lineValue = snappedLineValue + rc.performanceProfile.speed.step;

		while (true) {
			computeLineTo();

			// ESP_LOGI("pizda", "UP lineValue: %f, linetoY: %f", (float) lineValue, (float) lineTo.getY());

			if (lineTo.getY() < sidebarBounds.getY())
				break;

			renderLine();

			lineValue += rc.performanceProfile.speed.step;
		}
	}

	void PFDPage::renderSpeedBars(Renderer* renderer, const Point& center, const float value) {
		const auto& rc = RC::getInstance();

		// Bars
		constexpr static uint8_t diffAngleDeg = 50;
		constexpr static float minAngleRad = Math::toRadians(180 - diffAngleDeg);
		constexpr static float maxAngleRad = Math::toRadians(180 + diffAngleDeg);

		for (const auto& [from, to, color] : rc.performanceProfile.speed.bars) {
			const auto radFrom = std::clamp(
				std::numbers::pi_v<float> - (from - value) * rc.performanceProfile.speed.radPerUnit,
				minAngleRad,
				maxAngleRad
			);

			const auto radTo = std::clamp(
				std::numbers::pi_v<float> - (to - value) * rc.performanceProfile.speed.radPerUnit,
				minAngleRad,
				maxAngleRad
			);

			// ESP_LOGI("SPD BARS", "from: %f, to: %f", Math::toDegrees(radFrom), Math::toDegrees(radTo));

			if (radFrom == radTo)
				continue;

			// Thicc bars
			for (uint8_t i = 0; i < speedBarWidth; i++) {
				// To always > from
				renderer->strokeArc(
					center,
					displayRadius - i,
					radTo,
					radFrom,
					color
				);
			}
		}
	}

	void PFDPage::renderSpeedValue(Renderer* renderer, const Rectangle& sidebarBounds, const Point& center, const float value) {
		auto& rc = RC::getInstance();

		const auto bg = rc.ahrs.getState() == AHRSState::aligned ? &Theme::bg4 : &Theme::bgRed2;
		const auto fg = rc.ahrs.getState() == AHRSState::aligned ? &Theme::fg1 : &Theme::fgRed1;
		const auto text = rc.ahrs.getState() == AHRSState::aligned ? std::format("{:03}", static_cast<int16_t>(value)) : "---";

		const auto valueBounds = Rectangle(
		   sidebarBounds.getX(),
		   center.getY() - sidebarValueHeight / 2,
		   sidebarValueTextMargin + Theme::fontBig.getWidth(value < 1000 ? "888" : "8888"),
		   sidebarValueHeight
	   );

		renderer->fillRectangle(
			valueBounds,
			bg
		);

		renderer->fillTriangle(
			Point(
				valueBounds.getX2() + 1,
				valueBounds.getY()
			),
			Point(
				valueBounds.getX2() + 1,
				valueBounds.getY2()
			),
			Point(
				valueBounds.getX2() + 1 + sidebarValueTriangleWidth - 1,
				center.getY()
			),
			bg
		);

		renderer->putText(
			Point(
				valueBounds.getX() + sidebarValueTextMargin,
				center.getY() - Theme::fontBig.getLineHeight() / 2 + 1
			),
			&Theme::fontBig,
			fg,
			text
		);
	}

	void PFDPage::renderSpeedUnderlayText(Renderer* renderer, const Rectangle& sidebarBounds) {
		const auto& rc = RC::getInstance();

		const auto underlayX = sidebarBounds.getX() + sidebarUnderlayTextCenterMargin;
		renderUnderlayText(renderer, underlayX, sidebarBounds.getY() - sidebarUnderlayHeight, &Theme::ocean, std::to_string(rc.settings.PFD.speedKt));
		renderUnderlayText(renderer, underlayX, sidebarBounds.getY2() + 1, &Theme::purple1, "GS");
	}

	void PFDPage::renderSpeedTrendArrow(Renderer* renderer, const Point& center) {
		const auto& rc = RC::getInstance();

		renderTrendArrow(
			renderer,
			center,
			-rc.speedTrendKt,
			rc.performanceProfile.speed.radPerUnit,
			std::numbers::pi_v<float>
		);
	}

	void PFDPage::renderSpeedBugs(Renderer* renderer, const Point& center, const float value) {
		const auto& rc = RC::getInstance();

		for (const auto& [name, speed] : rc.performanceProfile.speed.bugs) {
			const auto angleRad = (value - static_cast<float>(speed)) * rc.performanceProfile.speed.radPerUnit;

			if (std::abs(angleRad) > Math::toRadians(50))
				continue;

			const auto pos =
				center
				+ static_cast<Point>(
					Vector2F(displayRadius - speedBarWidth, 0)
					.rotate(std::numbers::pi_v<float> - angleRad)
				);

			renderer->strokeHorizontalLine(
				pos,
				speedBugLineWidth,
				&Theme::green
			);

			renderer->putText(
				Point(
					pos.getX() + speedBugLineWidth + speedBugTextMargin,
					pos.getY() - Theme::fontNormal.getLineHeight() / 2
				),
				&Theme::fontNormal,
				&Theme::green,
				name
			);
		}
	}

	void PFDPage::renderAltitudeLines(Renderer* renderer, const Rectangle& sidebarBounds, const Point& center, const float value) const {
		const auto& rc = RC::getInstance();

		const auto snappedLineValue = static_cast<int32_t>(value / static_cast<float>(rc.performanceProfile.altitude.step)) * rc.performanceProfile.altitude.step;

		auto lineValue = snappedLineValue;
		Point lineTo;

		const auto computeLineTo = [&lineValue, &lineTo, &center, &rc, value] {
			lineTo =
				center +
				static_cast<Point>(
					Vector2F(displayRadius, 0)
					.rotate((value - static_cast<float>(lineValue)) * rc.performanceProfile.altitude.radPerUnit)
				);
		};

		const auto renderLine = [&lineValue, &lineTo, renderer, &rc] {
			const auto isBig = lineValue % rc.performanceProfile.altitude.stepBig == 0;
			const auto lineLength = isBig ? sidebarLineLength1 : sidebarLineLength2;

			renderer->strokeHorizontalLine(
				Point(
					lineTo.getX() - lineLength,
					lineTo.getY()
				),
				lineLength,
				&Theme::fg6
			);

			if (isBig) {
				const auto text = std::to_string(lineValue);

				renderer->putText(
					Point(
						lineTo.getX() - lineLength - sidebarLineTextOffset - Theme::fontSmall.getWidth(text),
						lineTo.getY() - Theme::fontSmall.getLineHeight() / 2
					),
					&Theme::fontSmall,
					&Theme::fg6,
					text
				);
			}
		};

		// Down
		while (true) {
			computeLineTo();

			if (lineTo.getY() > sidebarBounds.getY2())
				break;

			renderLine();

			lineValue -= rc.performanceProfile.altitude.step;
		}

		// Up
		lineValue = snappedLineValue + rc.performanceProfile.altitude.step;

		while (true) {
			computeLineTo();

			if (lineTo.getY() < sidebarBounds.getY())
				break;

			renderLine();

			lineValue += rc.performanceProfile.altitude.step;
		}
	}

	void PFDPage::renderAltitudeMinimums(Renderer* renderer, const Rectangle& sidebarBounds, const Point& center, const float value) {
		const auto& rc = RC::getInstance();

		const auto minimumsPt =
			center
			+ static_cast<Point>(
				Vector2F(displayRadius, 0)
				.rotate((value - static_cast<float>(rc.settings.PFD.altitudeFt)) * rc.performanceProfile.altitude.radPerUnit)
			);

		if (minimumsPt.getY() >= sidebarBounds.getY() && minimumsPt.getY() <= sidebarBounds.getY2()) {
			renderer->strokeHorizontalLine(
				Point(
					minimumsPt.getX() - minimumsLineWidth,
					minimumsPt.getY()
				),
				minimumsLineWidth,
				&Theme::yellow
			);

			renderer->fillTriangle(
				Point(
					minimumsPt.getX() - minimumsLineWidth - minimumsTriangleWidth,
					minimumsPt.getY() - minimumsTriangleHeight
				),
				Point(
					minimumsPt.getX() - minimumsLineWidth - minimumsTriangleWidth,
					minimumsPt.getY() + minimumsTriangleHeight
				),
				Point(
					minimumsPt.getX() - minimumsLineWidth,
					minimumsPt.getY()
				),
				&Theme::yellow
			);
		}
	}

	void PFDPage::renderAltitudeValue(Renderer* renderer, const Rectangle& sidebarBounds, const Point& center, const float value) {
		auto& rc = RC::getInstance();

		const auto bg = rc.ahrs.getState() == AHRSState::aligned ? &Theme::bg4 : &Theme::bgRed2;
		const auto fg = rc.ahrs.getState() == AHRSState::aligned ? &Theme::fg1 : &Theme::fgRed1;
		const auto text = rc.ahrs.getState() == AHRSState::aligned ? std::format("{:03}", static_cast<int16_t>(value)) : "---";

		auto valueBounds  = Rectangle(
		   0,
		   center.getY() - sidebarValueHeight / 2,
		   sidebarValueTextMargin + Theme::fontBig.getWidth(value < 1'000 ? "888" : (value < 10'000 ? "8888" : "88888")),
		   sidebarValueHeight
	   );

		valueBounds.setX(sidebarBounds.getX2() - valueBounds.getWidth() + 1);

		renderer->fillRectangle(
			valueBounds,
			bg
		);

		renderer->fillTriangle(
			Point(
				valueBounds.getX() - 1,
				valueBounds.getY()
			),
			Point(
				valueBounds.getX() - 1,
				valueBounds.getY2()
			),
			Point(
				valueBounds.getX() - sidebarValueTriangleWidth + 1,
				center.getY()
			),
			bg
		);

		renderer->putText(
			Point(
				valueBounds.getX2() - sidebarValueTextMargin + 2 - Theme::fontBig.getWidth(text),
				center.getY() - Theme::fontBig.getLineHeight() / 2 + 1
			),
			&Theme::fontBig,
			fg,
			text
		);
	}

	void PFDPage::renderAltitudeUnderlayText(Renderer* renderer, const Rectangle& sidebarBounds) {
		const auto& rc = RC::getInstance();

		const auto underlayX = sidebarBounds.getX2() - sidebarUnderlayTextCenterMargin + 1;
		renderUnderlayText(renderer, underlayX, sidebarBounds.getY() - sidebarUnderlayHeight, &Theme::ocean, std::to_string(rc.settings.PFD.altitudeFt));
		renderUnderlayText(renderer, underlayX, sidebarBounds.getY2() + 1, &Theme::yellow, std::to_string(rc.settings.PFD.pressureHPA));
	}

	void PFDPage::renderAltitudeTrendArrow(Renderer* renderer, const Point& center) {
		const auto& rc = RC::getInstance();

		renderTrendArrow(
			renderer,
			center,
			rc.altitudeTrendFt,
			rc.performanceProfile.altitude.radPerUnit,
			0
		);
	}

	void PFDPage::renderCompass(Renderer* renderer, const Rectangle& bounds) {
		auto& rc = RC::getInstance();
		const auto center = bounds.getCenter();

		// Aligned
		if (rc.ahrs.getState() == AHRSState::aligned) {
			renderer->fillCircle(
			   center,
			   compassRadius,
			   &Theme::bg3
			);

			const auto centerVec = static_cast<Vector2F>(center);
			const auto headingRad = Math::toRadians(rc.courseDeg);

			for (uint16_t lineDeg = 0; lineDeg < 360; lineDeg += 5) {
				const auto lineVec = Vector2F(0, -compassRadius).rotate(Math::toRadians(lineDeg) - headingRad);
				const auto lineVecNorm = lineVec.normalize();

				// Line
				uint8_t lineLength;

				if (lineDeg % 30 == 0) {
					lineLength = compassLineLength1;
				}
				else if (lineDeg % 10 == 0) {
					lineLength = compassLineLength2;
				}
				else {
					lineLength = compassLineLength3;
				}

				renderer->strokeLine(
				   static_cast<Point>(centerVec + lineVec),
				   static_cast<Point>(centerVec + lineVec - lineVecNorm * lineLength),
				   lineDeg == 0 ? &Theme::speedBarRed : &Theme::fg2
			   );

				// Text for big
				if (lineLength == compassLineLength1) {
					std::string text;
					const Color* color;

					switch (lineDeg) {
						case 0:
							text = "N";
							color = &Theme::speedBarRed;
							break;
						case 90:
							text = "E";
							color = &Theme::fg1;
							break;
						case 180:
							text = "S";
							color = &Theme::fg1;
							break;
						case 270:
							text = "W";
							color = &Theme::fg1;
							break;
						default:
							text = std::to_string(lineDeg / 10);
							color = &Theme::fg1;
							break;
					}

					const auto textVec = centerVec + lineVec - lineVecNorm * (static_cast<float>(lineLength) + compassLineTexOffset);

					renderer->putText(
						Point(
							static_cast<int32_t>(textVec.getX()) - Theme::fontNormal.getWidth(text) / 2,
							static_cast<int32_t>(textVec.getY()) - Theme::fontNormal.getLineHeight() / 2
						),
						&Theme::fontNormal,
						color,
						text
					);
				}
			}

			// Bearing
			{
				const auto bearingRad = Math::toRadians(rc.waypoint2BearingDeg);
				const auto bearingVec = Vector2F(0, -bearingRadius).rotate(bearingRad - headingRad);
				const auto bearingVecNorm = bearingVec.normalize();
				const auto bearingVecNormPerp = bearingVecNorm.getClockwisePerpendicular();

				// Line
				const auto lineFromVec = centerVec - bearingVec;
				const auto lineToVec = centerVec + bearingVec;

				// Line to
				renderer->strokeLine(
					static_cast<Point>(lineToVec - bearingVecNorm * bearingLength),
					static_cast<Point>(lineToVec),
					&Theme::ocean,
					2
				);

				// Line from
				renderer->strokeLine(
					static_cast<Point>(lineFromVec + bearingVecNorm * bearingLength),
					static_cast<Point>(lineFromVec),
					&Theme::ocean,
					2
				);

				// Arrow
				const auto arrowVec = lineToVec - bearingVecNorm * bearingArrowHeight;

				// Arrow left
				renderer->strokeLine(
					static_cast<Point>(arrowVec - bearingVecNormPerp * bearingArrowWidth),
					static_cast<Point>(lineToVec),
					&Theme::ocean,
					2
				);

				// Arrow right
				renderer->strokeLine(
					static_cast<Point>(arrowVec + bearingVecNormPerp * bearingArrowWidth),
					static_cast<Point>(lineToVec),
					&Theme::ocean,
					2
				);
			}

			// HSI
			{
				const auto HSICDIDeg = Math::normalizeAngleDeg180(static_cast<float>(rc.settings.nav.waypoint1CourseDeg) - rc.waypoint1BearingDeg);
				const auto HSIVec = Vector2F(0, -HSIRadius).rotate(Math::toRadians(rc.settings.nav.waypoint1CourseDeg) - headingRad);
				const auto HSIVecNorm = HSIVec.normalize();
				const auto HSIVecNormPerp = HSIVecNorm.getClockwisePerpendicular();

				// ESP_LOGI("HSI", "HSICDIDeg: %f", HSICDIDeg);

				// CDI ellipses
				for (int16_t stepIndex = -HSICDIAngleSteps; stepIndex <= HSICDIAngleSteps; stepIndex++) {
					if (stepIndex == 0)
						continue;

					renderer->fillCircle(
						static_cast<Point>(centerVec + HSIVecNormPerp * static_cast<float>(stepIndex * HSICDIAngleStepDeg * HSICDIAnglePixelsPerDeg)),
						HSICDIAngleRadius,
						&Theme::fg1
					);
				}

				// Line head
				const auto HSILineHeadToVec = centerVec + HSIVec;
				const auto HSILineHeadTo = static_cast<Point>(HSILineHeadToVec);

				const auto HSILineHeadFromVec = HSILineHeadToVec - HSIVecNorm * HSIFixedLengthHalf;

				renderer->strokeLine(
					static_cast<Point>(HSILineHeadFromVec),
					HSILineHeadTo,
					&Theme::purple1,
					2
				);

				// Line tail
				const auto HSILineTailFromVec = centerVec - HSIVec + HSIVecNorm * HSIFixedLengthHalf;

				renderer->strokeLine(
					static_cast<Point>(HSILineTailFromVec),
					static_cast<Point>(centerVec - HSIVec),
					&Theme::purple1,
					2
				);

				// Big arrow
				{
					const auto arrowFrom = HSILineHeadToVec - HSIVecNorm * HSIArrowBigHeight;

					renderer->fillTriangle(
						static_cast<Point>(arrowFrom + HSIVecNormPerp * HSIArrowBigWidth),
						static_cast<Point>(arrowFrom - HSIVecNormPerp * HSIArrowBigWidth),
						HSILineHeadTo,
						&Theme::purple1
					);
				}

				// Small arrow
				{
					if (std::abs(HSICDIDeg) < 90) {
						renderer->fillTriangle(
							static_cast<Point>(HSILineHeadFromVec + HSIVecNormPerp * HSIArrowSmallWidth),
							static_cast<Point>(HSILineHeadFromVec - HSIVecNormPerp * HSIArrowSmallWidth),
							static_cast<Point>(HSILineHeadFromVec + HSIVecNorm * HSIArrowSmallHeight),
							&Theme::purple1
						);
					}
					else {
						renderer->fillTriangle(
							static_cast<Point>(HSILineTailFromVec + HSIVecNormPerp * HSIArrowSmallWidth),
							static_cast<Point>(HSILineTailFromVec - HSIVecNormPerp * HSIArrowSmallWidth),
							static_cast<Point>(HSILineTailFromVec - HSIVecNorm * HSIArrowSmallHeight),
							&Theme::purple1
						);
					}
				}

				// CDI
				const auto HSICDIOffsetPixels = std::clamp(
					std::abs(HSICDIDeg) > 90 ? (HSICDIDeg > 0 ? 180.f : -180.f) - HSICDIDeg : HSICDIDeg,
					-static_cast<float>(HSICDIAngleMaxDeg),
					static_cast<float>(HSICDIAngleMaxDeg)
				) * HSICDIAnglePixelsPerDeg;

				const auto HSICDIVec = centerVec + HSIVecNormPerp * HSICDIOffsetPixels;

				renderer->strokeLine(
					static_cast<Point>(HSICDIVec + HSIVecNorm * HSICDILengthHalf),
					static_cast<Point>(HSICDIVec - HSIVecNorm * HSICDILengthHalf),
					&Theme::purple1,
					2
				);
			}

			// Fields
			{
				const auto fieldsVec = static_cast<Point>(Vector2F(fieldsRadius, 0).rotate(Math::toRadians(-45)));

				// WPT
				{
					const auto& waypoint = rc.settings.nav.waypoints[rc.settings.nav.waypoint1Index];

					renderField(
					   renderer,
					   Point(
						   center.getX() - fieldsVec.getX(),
						   center.getY() + fieldsVec.getY()
					   ),
					   "WPT",
					   waypoint.name
				   );
				}

				// CRS
				renderField(
					renderer,
					Point(
						center.getX() + fieldsVec.getX(),
						center.getY() + fieldsVec.getY()
					),
					"CRS",
					std::format("{:03}", rc.settings.nav.waypoint1CourseDeg)
				);

				// DIS
				renderField(
					renderer,
					Point(
						center.getX() - fieldsVec.getX(),
						center.getY() - fieldsVec.getY()
					),
					"DIS",
					std::format("{:.1f} nm", Units::convertDistance(rc.ahrs.getWaypoint1DistanceM(), DistanceUnit::meter, DistanceUnit::nauticalMile))
				);

				// ETE
				renderField(
					renderer,
					Point(
						center.getX() + fieldsVec.getX(),
						center.getY() - fieldsVec.getY()
					),
					"ETE",
					rc.ahrs.getWaypoint1ETESec() > 0
					? std::format("{:02}:{:02}", rc.ahrs.getWaypoint1ETESec() / 3600, rc.ahrs.getWaypoint1ETESec() / 60 % 60)
					: "--:--"
				);
			}
		}
		// Pizda
		else {
			renderer->fillCircle(
			   center,
			   compassRadius,
			   &Theme::bgRed1
			);

			const auto text = rc.ahrs.getState() == AHRSState::coldAndDark ? "AHRS ALIGN" : "GNSS PRIMARY LOST";

			renderer->putText(
				Point(
					center.getX() - Theme::fontBig.getWidth(text) / 2,
					center.getY() - Theme::fontBig.getLineHeight() / 2
				),
				&Theme::fontBig,
				&Theme::yellow,
				text
			);
		}
	}

	void PFDPage::renderField(Renderer* renderer, const Point& point, const std::string_view text1, const std::string_view text2) {
		constexpr static uint8_t spacing = 1;

		renderer->putText(
			Point(
				point.getX() - Theme::fontNormal.getWidth(text1) / 2,
				point.getY() - Theme::fontNormal.getLineHeight() - spacing / 2
			),
			&Theme::fontNormal,
			&Theme::fg5,
			text1
		);

		renderer->putText(
			Point(
				point.getX() - Theme::fontNormal.getWidth(text2) / 2,
				point.getY() + spacing / 2
			),
			&Theme::fontNormal,
			&Theme::purple1,
			text2
		);
	}

	void PFDPage::onRender(Renderer* renderer, const Rectangle& bounds) {
		auto& rc = RC::getInstance();
		const auto center = bounds.getCenter();
		const auto speed = rc.speedKt;
		const auto altitude = rc.altitudeFt;

		const auto sidebarBounds = Rectangle(
			bounds.getX(),
			center.getY() - sidebarHeight / 2,
			bounds.getWidth(),
			sidebarHeight
		);

		// Background
		renderer->clear(&Theme::bg2);

		// Sidebars
		renderSpeedLines(renderer, sidebarBounds, center, speed);
		renderSpeedBars(renderer, center, speed);
		renderSpeedBugs(renderer, center, speed);

		renderAltitudeLines(renderer, sidebarBounds, center, altitude);

		// Vertical panels
		{
			// Top
			renderer->fillRectangle(
				Rectangle(
					bounds.getX(),
					bounds.getY(),
					bounds.getWidth(),
					sidebarBounds.getY() - sidebarUnderlayHeight
				),
				&Theme::bg1
			);

			// Bottom
			renderer->fillRectangle(
				Rectangle(
					bounds.getX(),
					sidebarBounds.getY2() + 1 + sidebarUnderlayHeight,
					bounds.getWidth(),
					bounds.getHeight() - sidebarBounds.getY2() + 1
				),
				&Theme::bg1
			);
		}

		// Underlays
		{
			// Top
			renderer->fillRectangle(
				Rectangle(
					sidebarBounds.getX(),
					sidebarBounds.getY() - sidebarUnderlayHeight,
					sidebarBounds.getWidth(),
					sidebarUnderlayHeight
				),
				&Theme::bg3
			);

			// Bottom
			renderer->fillRectangle(
				Rectangle(
					sidebarBounds.getX(),
					sidebarBounds.getY2() + 1,
					sidebarBounds.getWidth(),
					sidebarUnderlayHeight
				),
				&Theme::bg3
			);

			// Texts
			renderSpeedUnderlayText(renderer, sidebarBounds);

			renderAltitudeUnderlayText(renderer, sidebarBounds);
		}

		// Course
		{
			constexpr static uint8_t courseWidth = 42;
			constexpr static uint8_t courseHeight = sidebarWidth + 5;

			const auto bg = rc.ahrs.getState() == AHRSState::aligned ? &Theme::bg2 : &Theme::bgRed2;
			const auto fg = rc.ahrs.getState() == AHRSState::aligned ? &Theme::fg1 : &Theme::fgRed1;
			const auto text = rc.ahrs.getState() == AHRSState::aligned ? std::format("{:03}", static_cast<int16_t>(rc.courseDeg)) : "---";

			renderer->fillRectangle(
				Rectangle(
					center.getX() - courseWidth / 2,
					bounds.getY(),
					courseWidth,
					courseHeight
				),
				4,
				bg
			);

			renderer->putText(
				Point(
					center.getX() - Theme::fontBig.getWidth(text) / 2,
					courseHeight / 2 - Theme::fontBig.getLineHeight() / 2 - 2
				),
				&Theme::fontBig,
				fg,
				text
			);
		}

		// Time
		{
			constexpr static uint8_t timeWidth = 62;
			constexpr static uint8_t timeHeight = sidebarWidth + 5;

			const auto bg = rc.ahrs.haveTime() ? &Theme::bg2 : &Theme::bgRed2;
			const auto fg = rc.ahrs.haveTime() ? &Theme::fg1 : &Theme::fgRed1;
			const auto text = rc.ahrs.haveTime() ? std::format("{:02}{:02}Z", rc.ahrs.getTimeHours(), rc.ahrs.getTimeMinutes()) : "----Z";

			renderer->fillRectangle(
				Rectangle(
					center.getX() - timeWidth / 2,
					bounds.getY2() - sidebarWidth - 5 + 1,
					timeWidth,
					timeHeight
				),
				bg
			);

			renderer->putText(
				Point(
					center.getX() - Theme::fontBig.getWidth(text) / 2,
					bounds.getY2() - timeHeight / 2 - Theme::fontBig.getLineHeight() / 2 + 3
				),
				&Theme::fontBig,
				fg,
				text
			);
		}

		// Compass
		renderCompass(renderer, bounds);

		// Over compass
		renderSpeedTrendArrow(renderer, center);
		renderSpeedValue(renderer, sidebarBounds, center, speed);

		renderAltitudeTrendArrow(renderer, center);
		renderAltitudeMinimums(renderer, sidebarBounds, center, altitude);
		renderAltitudeValue(renderer, sidebarBounds, center, altitude);

		// Satellites
		{
			const auto position = Point(
				center.getX() - 59,
				bounds.getY() + 16
			);

			renderer->putImage(
				Rectangle(
					Point(
						center.getX() - 59,
						bounds.getY() + 16
					),
					Images::satellite.getSize()
				),
				&Images::satellite
			);

			renderer->putText(
				Point(
					position.getX() + Images::satellite.getSize().getWidth() + 5,
					position.getY() + Images::satellite.getSize().getHeight() / 2 - Theme::fontNormal.getLineHeight() / 2 + 5
				),
				&Theme::fontNormal,
				&Theme::fg3,
				std::to_string(rc.ahrs.getSatellitesCount())
			);
		}

		// Battery
		{
			const auto batteryBounds = Rectangle(
				center.getX() + 40,
				bounds.getY() + 19,
				15,
				8
			);

			renderer->fillRectangle(
				batteryBounds,
				&Theme::bg6
			);

			renderer->fillRectangle(
				Rectangle(
					batteryBounds.getX() + 1,
					batteryBounds.getY() + 1,
					(batteryBounds.getWidth() - 2) * 8 / 10,
					batteryBounds.getHeight() - 2
				),
				&Theme::good
			);

			renderer->fillRectangle(
				Rectangle(
					batteryBounds.getX2() + 1,
					batteryBounds.getYCenter() - 1,
					3,
					3
				),
				&Theme::bg5
			);
		}
	}

	void PFDPage::onEvent(Event* event) {
		if (event->getTypeID() != KorryEvent::typeID)
			return;

		const auto korryEvent = reinterpret_cast<KorryEvent*>(event);

		if (korryEvent->getButtonType() == KorryButtonType::up || korryEvent->getButtonType() == KorryButtonType::down) {
			if (korryEvent->getEventType() == KorryEventType::down || korryEvent->getEventType() == KorryEventType::tick) {
				auto& rc = RC::getInstance();

				const uint8_t incrementMagnitude = korryEvent->getEventType() == KorryEventType::tick ? 5 : 1;

				const auto incrementValue =
					korryEvent->getButtonType() == KorryButtonType::down
					? static_cast<int16_t>(incrementMagnitude)
					: static_cast<int16_t>(-incrementMagnitude);

				rc.settings.nav.waypoint1CourseDeg = static_cast<uint16_t>(Math::normalizeAngleDeg360(static_cast<int32_t>(rc.settings.nav.waypoint1CourseDeg) + incrementValue));
				rc.settings.nav.writeLater();

				invalidate();

				event->setHandled(true);
			}
		}
		else {
			if (korryEvent->getEventType() == KorryEventType::down) {
				RC::getInstance().setRoute(&Routes::mainMenu);

				event->setHandled(true);
			}
		}
	}
}
