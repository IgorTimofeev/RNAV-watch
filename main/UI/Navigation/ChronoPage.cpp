#include <format>
#include <Units.hpp>

#include "ChronoPage.hpp"
#include "RC.hpp"
#include "UI/Theme.hpp"
#include "UI/Navigation/Routes.hpp"

namespace pizda {
	ChronoPageTimerState ChronoPage::timerState = ChronoPageTimerState::zero;
	int64_t ChronoPage::timerTime = 0;
	float ChronoPage::timerDistance = 0;
	bool ChronoPage::timerView = true;

	void ChronoPage::onTick() {
		invalidate();
	}

	void ChronoPage::onRender(Renderer* renderer, const Rectangle& bounds) {
		auto& rc = RC::getInstance();

		const auto center = bounds.getCenter();
		const auto radius = bounds.getHeight() / 2;

		constexpr static uint8_t hourLineToMargin = 17;
		constexpr static uint8_t hourLineLength = 3;
		constexpr static uint8_t hourLineTextCenterMargin = 11;
		constexpr static uint8_t hourHandLength = 22;
		const auto hourLineRadius = radius - hourLineToMargin;

		constexpr static uint8_t minuteLineToMargin = 7;
		constexpr static uint8_t minuteLineLengthSmall = 1;
		constexpr static uint8_t minuteLineLengthBig = 3;
		constexpr static uint8_t minuteLineTextCenterMargin = 11;
		constexpr static uint8_t minuteHandLength = 22;
		const auto minuteLineRadius = radius - hourLineToMargin - minuteLineToMargin - minuteLineLengthBig;

		// Minute lines
		for (uint8_t minute = 0; minute < 60; minute++) {
			const auto isBig = minute % 5 == 0;
			const auto lineLength = isBig ? minuteLineLengthBig : minuteLineLengthSmall;
			const auto lineVecNorm = Vector2F(0, -1).rotate(static_cast<float>(minute) / 60.f * std::numbers::pi_v<float> * 2);
			const auto lineVecTo = lineVecNorm * static_cast<float>(minuteLineRadius);
			const auto lineVecFrom = lineVecTo - lineVecNorm * lineLength;

			renderer->strokeLine(
				center + static_cast<Point>(lineVecFrom),
				center + static_cast<Point>(lineVecTo),
				isBig ? &Theme::purple1 : &Theme::purple2
			);

			if (isBig) {
				const auto text = std::format("{:02}", minute);
				const auto textWidth = Theme::fontNormal.getWidth(text);
				const auto textPos = center + static_cast<Point>(lineVecFrom - lineVecNorm * minuteLineTextCenterMargin);

				renderer->putText(
					Point(
						textPos.getX() - textWidth / 2,
						textPos.getY() - Theme::fontNormal.getLineHeight() / 2
					),
					&Theme::fontNormal,
					&Theme::purple1,
					text
				);
			}
		}

		// Hour lines
		for (uint8_t hour = 0; hour < 24; hour++) {
			const auto lineVecNorm = Vector2F(0, -1).rotate(static_cast<float>(hour) / 24.f * std::numbers::pi_v<float> * 2);
			const auto lineVecTo = lineVecNorm * static_cast<float>(hourLineRadius);
			const auto lineVecFrom = lineVecTo - lineVecNorm * hourLineLength;

			renderer->strokeLine(
				center + static_cast<Point>(lineVecFrom),
				center + static_cast<Point>(lineVecTo),
				&Theme::fg5
			);

			const auto text = hour == 0 ? "24" : std::to_string(hour);
			const auto textWidth = Theme::fontNormal.getWidth(text);
			const auto textPos = center + static_cast<Point>(lineVecTo + lineVecNorm * hourLineTextCenterMargin);

			renderer->putText(
				Point(
					textPos.getX() - textWidth / 2,
					textPos.getY() - Theme::fontNormal.getLineHeight() / 2
				),
				&Theme::fontNormal,
				&Theme::fg1,
				text
			);
		}

		// Hands
		const auto renderHand = [renderer, &center](const uint8_t radiusTo, const uint16_t length, const Color* color, const uint8_t thickness, const float value01) {
			const auto lineVecNorm = Vector2F(0, -1).rotate(value01 * std::numbers::pi_v<float> * 2.0f);
			const auto lineVecTo = lineVecNorm * radiusTo;
			const auto lineVecFrom = lineVecTo - lineVecNorm * length;

			renderer->strokeLine(
				center + static_cast<Point>(lineVecFrom),
				center + static_cast<Point>(lineVecTo),
				color,
				thickness
			);
		};

		renderHand(radius, hourHandLength, &Theme::fg1, 2, (static_cast<float>(rc.ahrs.getTimeHours()) + static_cast<float>(rc.ahrs.getTimeMinutes()) / 60.f) / 24.f);
		renderHand(minuteLineRadius, minuteHandLength, &Theme::purple1, 2, (static_cast<float>(rc.ahrs.getTimeMinutes()) + static_cast<float>(rc.ahrs.getTimeSeconds()) / 60.f) / 60.f);

		// CYKA
		{
			constexpr static uint8_t spacingSmall = 0;
			constexpr static uint8_t spacingBig = 7;

			auto y = center.getY() - ((Theme::fontNormal.getLineHeight() + spacingSmall + Theme::fontNormal.getLineHeight(2)) * 2 + spacingBig) / 2;

			const auto renderDomAndSub = [renderer, &center, &y](const std::string_view title, const std::string_view text) {
				renderer->putText(
					Point(
						center.getX() - Theme::fontNormal.getWidth(title) / 2,
						y
					),
					&Theme::fontNormal,
					&Theme::fg4,
					title
				);

				y += Theme::fontNormal.getLineHeight() + spacingSmall;

				renderer->putText(
					Point(
						center.getX() - Theme::fontNormal.getWidth(2, text) / 2,
						y
					),
					&Theme::fontNormal,
					2,
					&Theme::fg1,
					text
				);

				y += Theme::fontNormal.getLineHeight(2) + spacingBig;
			};

			// Time
			{
				int64_t timeUs;

				if (timerView) {
					switch (timerState) {
						case ChronoPageTimerState::zero: {
							timeUs = 0;
							break;
						}
						case ChronoPageTimerState::active: {
							timeUs = esp_timer_get_time() - timerTime;
							break;
						}
						default: {
							timeUs = timerTime;
							break;
						}
					}
				}
				else {
					timeUs = esp_timer_get_time();
				}

				renderDomAndSub(
					timerView ? "Timer" : "Uptime",
					std::format("{:02}:{:02}:{:02}", timeUs / 3600'000'000, timeUs / 60'000'000 % 60, timeUs / 1'000'000 % 60)
				);
			}

			// Distance
			{
				float distanceM;

				if (timerView) {
					switch (timerState) {
						case ChronoPageTimerState::zero: {
							distanceM = 0;
							break;
						}
						case ChronoPageTimerState::active: {
							distanceM = rc.ahrs.getDistanceM() - timerDistance;
							break;
						}
						default: {
							distanceM = timerDistance;
							break;
						}
					}
				}
				else {
					distanceM = rc.ahrs.getDistanceM();
				}

				renderDomAndSub(
					timerView ? "Distance" : "Total dist",
					std::format("{:.1f} nm", Units::convertDistance(distanceM, DistanceUnit::meter, DistanceUnit::nauticalMile))
				);
			}
		}
	}

	void ChronoPage::onEvent(Event* event) {
		if (event->getTypeID() != KorryEvent::typeID)
			return;

		const auto korryEvent = reinterpret_cast<KorryEvent*>(event);

		if (korryEvent->getEventType() != KorryEventType::down)
			return;

		if (korryEvent->getButtonType() == KorryButtonType::up) {
			if (timerView) {
				const auto& rc = RC::getInstance();

				switch (timerState) {
					case ChronoPageTimerState::zero: {
						timerState = ChronoPageTimerState::active;
						timerTime = esp_timer_get_time();
						timerDistance = rc.ahrs.getDistanceM();

						break;
					}
					case ChronoPageTimerState::active: {
						timerState = ChronoPageTimerState::paused;
						timerTime = esp_timer_get_time() - timerTime;
						timerDistance = rc.ahrs.getDistanceM() - timerDistance;

						break;
					}
					case ChronoPageTimerState::paused: {
						timerState = ChronoPageTimerState::zero;
						timerTime = 0;
						timerDistance = 0;

						break;
					}
				}

				invalidate();
			}
		}
		else if (korryEvent->getButtonType() == KorryButtonType::down) {
			timerView = !timerView;
			invalidate();
		}
		else {
			RC::getInstance().setRoute(&Routes::mainMenu);
		}

		event->setHandled(true);
	}
}