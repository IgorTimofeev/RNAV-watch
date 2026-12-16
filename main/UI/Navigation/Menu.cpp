#include "Menu.hpp"

#include "hardware1/KorryButton.hpp"
#include "RC.hpp"
#include "Resources/Images.hpp"

namespace pizda {
	MenuItem::MenuItem() {
		setHeight(height);
	}

	void MenuItem::setTitle(const std::string_view value) {
		title = value;
	}

	std::string_view MenuItem::getTitle() const {
		return title;
	}

	const Color* MenuItem::getDefaultTitleColor() const {
		return defaultTitleColor;
	}

	void MenuItem::setDefaultTitleColor(const Color* value) {
		this->defaultTitleColor = value;
	}

	const Color* MenuItem::getActiveTitleColor() const {
		return activeTitleColor;
	}

	void MenuItem::setActiveTitleColor(const Color* value) {
		this->activeTitleColor = value;
	}

	void MenuItem::setSecondaryColors() {
		setDefaultTitleColor(&Theme::fg7);
	}

	void MenuItem::setBackStyle() {
		setSecondaryColors();
		setTitle("Back");
	}

	const Color* MenuItem::getActiveBackgroundColor() const {
		return activeBackgroundColor;
	}

	void MenuItem::setActiveBackgroundColor(const Color* value) {
		this->activeBackgroundColor = value;
	}

	void MenuItem::onRender(Renderer* renderer, const Rectangle& bounds) {
		renderSelectionBackground(renderer, bounds);
		renderTitleOnCenter(renderer, bounds);
	}

	void MenuItem::onEvent(Event* event) {
		if (event->getTypeID() != KorryEvent::typeID || !isActive())
			return;

		onKorryEvent(reinterpret_cast<KorryEvent*>(event));
	}

	void MenuItem::renderSelectionBackground(Renderer* renderer, const Rectangle& bounds) const {
		if (isActive()) {
			renderer->fillRectangle(bounds, 2, getActiveBackgroundColor());
		}
	}

	void MenuItem::renderTitleOnCenter(Renderer* renderer, const Rectangle& bounds) const {
		renderer->putText(
			Point(
				bounds.getXCenter() - Theme::fontNormal.getWidth(getTitle()) / 2,
				bounds.getYCenter() - Theme::fontNormal.getLineHeight() / 2
			),
			&Theme::fontNormal,
			isActive() ? getActiveTitleColor() : getDefaultTitleColor(),
			getTitle()
		);
	}

	void MenuItem::renderSideIndicator(Renderer* renderer, const Rectangle& bounds, const Color* color) {
		constexpr static uint8_t radius = 2;

		renderer->fillCircle(
			Point(
				bounds.getX2() - radius / 2 - 10,
				bounds.getYCenter() - radius / 2
			),
			radius,
			color
		);
	}

	void MenuItem::onKorryEvent(KorryEvent* event) {

	}

	void RouteMenuItem::setRoute(const Route* route) {
		this->route = route;
	}

	void RouteMenuItem::onKorryEvent(KorryEvent* event) {
		if (event->getButtonType() == KorryButtonType::middle && event->getEventType() == KorryEventType::down) {
			RC::getInstance().setRoute(route);

			event->setHandled(true);
		}
	}

	void FunctionMenuItem::setOnPress(const std::function<void()>& press) {
		this->press = press;
	}

	void FunctionMenuItem::onKorryEvent(KorryEvent* event) {
		if (event->getButtonType() == KorryButtonType::middle && event->getEventType() == KorryEventType::down) {
			if (press)
				press();

			event->setHandled(true);
		}
	}

	void BoolMenuItem::onRender(Renderer* renderer, const Rectangle& bounds) {
		renderSelectionBackground(renderer, bounds);
		renderTitleOnCenter(renderer, bounds);
		renderSideIndicator(renderer, bounds, getValue() ? &Theme::good : &Theme::bg4);
	}

	void BoolMenuItem::onKorryEvent(KorryEvent* event) {
		if (event->getEventType() == KorryEventType::down && event->getButtonType() == KorryButtonType::middle) {
			setValue(!getValue());
		}
	}

	// List
	void ListMenuItem::onRender(Renderer* renderer, const Rectangle& bounds) {
		renderSelectionBackground(renderer, bounds);
		renderTitleOnCenter(renderer, bounds);

		if (isSelected())
			renderSideIndicator(renderer, bounds, &Theme::green);
	}

	void ListMenuItem::onKorryEvent(KorryEvent* event) {
		if (event->getEventType() == KorryEventType::down && event->getButtonType() == KorryButtonType::middle) {
			onSelectionRequested();
		}
	}

	void InputMenuItem::setOnInput(const std::function<void()>& callback) {
		input = callback;
	}

	std::string InputMenuItem::getSuffix() const {
		return suffix;
	}

	void InputMenuItem::setSuffix(const std::string& value) {
		this->suffix = value;
	}

	void InputMenuItem::onRender(Renderer* renderer, const Rectangle& bounds) {
		renderSelectionBackground(renderer, bounds);

		const auto titleWidth = Theme::fontNormal.getWidth(getTitle());
		const auto textWidth = Theme::fontNormal.getWidth(getText());
		const auto suffixWidth = suffix.empty() ? 0 : Theme::fontNormal.getWidth(suffix);

		// Title
		auto pos = Point(
			bounds.getXCenter() - (titleWidth + textWidth + suffixWidth) / 2,
			bounds.getYCenter() - Theme::fontNormal.getLineHeight() / 2
		);

		const auto titleColor = isActive() ? getActiveTitleColor() : getDefaultTitleColor();

		renderer->putText(
			pos,
			&Theme::fontNormal,
			titleColor,
			getTitle()
		);

		// Text
		pos.setX(pos.getX() + titleWidth);

		renderer->putText(
			pos,
			&Theme::fontNormal,
			isActive() ? &Theme::bg6 : &Theme::fg6,
			getText()
		);

		// Suffix
		if (!suffix.empty()) {
			pos.setX(pos.getX() + textWidth);

			renderer->putText(
				pos,
				&Theme::fontNormal,
				titleColor,
				suffix
			);
		}
	}

	// Text
	void InputMenuItem::onKorryEvent(KorryEvent* event) {
		if (event->getButtonType() != KorryButtonType::middle || event->getEventType() != KorryEventType::down)
			return;

		const auto keyboard = WatchKeyboard::show();

		keyboard->setText(getText());

		keyboard->setOnInputFinished([this](const std::string_view text) {
			setText(text);

			if (input)
				input();
		});

		onKeyboardShown(keyboard);

		event->setHandled(true);
	}

	// AZ
	void AZTextMenuItem::onKeyboardShown(WatchKeyboard* keyboard) {
		keyboard->setAZLayout();
	}

	// Int
	int32_t IntInputMenuItem::textToValue() const {
		return Text::tryParseInt32Or(getText().data());
	}

	void IntInputMenuItem::onKeyboardShown(WatchKeyboard* keyboard) {
		keyboard->setIntLayout(getAllowNegative());
	}

	// Float
	float FloatInputMenuItem::textToValue() const {
		return Text::tryParseFloatOr(getText().data());
	}

	void FloatInputMenuItem::onKeyboardShown(WatchKeyboard* keyboard) {
		keyboard->setFloatLayout(getAllowNegative());
	}

	Menu::Menu() {
		setScrollBarSize(3);
		setScrollBarCornerRadius(1);
		setScrollBarOffset(0);
		setScrollBarThumbColor(&Theme::bg3);
		setHorizontalScrollMode(ScrollMode::disabled);
		setVerticalScrollMode(ScrollMode::enabledOnOverflow);

		itemsLayoutTransform.setMargin({ 8, 0, 8, 0 });
		itemsLayout.setLayoutTransform(&itemsLayoutTransform);

		itemsLayout.setGap(itemSpacing);
		*this += &itemsLayout;
	}

	void Menu::addItem(MenuItem* item) {
		itemsLayout += item;
	}

	uint16_t Menu::getItemsCount() const {
		return itemsLayout.getChildrenCount();
	}

	MenuItem* Menu::getItemAt(const uint16_t index) const {
		return dynamic_cast<MenuItem*>(itemsLayout.getChildAt(index));
	}

	uint16_t Menu::getSelectedIndex() const {
		return selectedIndex;
	}

	MenuItem* Menu::getSelectedItem() const {
		return getItemAt(selectedIndex);
	}

	void Menu::setSelectedIndex(const uint16_t value) {
		selectedIndex = value;
		updateItemsFromSelection();

		invalidate();
	}

	void Menu::onEventBeforeChild(Event* event) {
		if (event->getTypeID() != KorryEvent::typeID)
			return;

		const auto korryEvent = reinterpret_cast<KorryEvent*>(event);

		if (
			(korryEvent->getButtonType() == KorryButtonType::up || korryEvent->getButtonType() == KorryButtonType::down)
			&& (korryEvent->getEventType() == KorryEventType::down || korryEvent->getEventType() == KorryEventType::tick)
		) {
			auto newIndex = static_cast<int16_t>(selectedIndex + (korryEvent->getButtonType() == KorryButtonType::down ? 1 : -1));

			// Cycling
			if (newIndex < 0) {
				newIndex = static_cast<int16_t>(getItemsCount() - 1);
			}
			else if (newIndex >= getItemsCount()) {
				newIndex = 0;
			}

			setSelectedIndex(static_cast<uint16_t>(newIndex));
			scrollTo(getSelectedItem());

			event->setHandled(true);
		}
	}

	void Menu::updateItemsFromSelection() const {
		for (uint16_t i = 0; i < getItemsCount(); i++) {
			getItemAt(i)->setActive(i == selectedIndex);
		}
	}
}
