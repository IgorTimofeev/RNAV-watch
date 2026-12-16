#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "hardware1/KorryButton.hpp"

namespace pizda {
	using namespace YOBA;

	class WatchKeyboard;

	class WatchKeyboardButton : public Control {
		public:
			explicit WatchKeyboardButton(char text);

		protected:
			void onRender(Renderer* renderer, const Rectangle& bounds) override;
			void onEvent(Event* event) override;
			virtual void onPressed() = 0;

			WatchKeyboard* getKeyboard() const;

		public:
			char getText() const;

		private:
			char text;
	};

	class TextWatchKeyboardButton : public WatchKeyboardButton {
		public:
			explicit TextWatchKeyboardButton(char text);

			void onPressed() override;
	};

	class BackspaceWatchKeyboardButton : public WatchKeyboardButton {
		public:
			explicit BackspaceWatchKeyboardButton();

			void onPressed() override;
	};

	class EnterWatchKeyboardButton : public WatchKeyboardButton {
		public:
			explicit EnterWatchKeyboardButton();

			void onPressed() override;
	};

	class WatchKeyboardButtonsRow : public StackLayout {
		public:
			WatchKeyboardButtonsRow();

			void addButton(WatchKeyboardButton* button);
	};

	class WatchKeyboard : public RelativeStackLayout {
		friend class TextWatchKeyboardButton;
		friend class BackspaceWatchKeyboardButton;
		friend class EnterWatchKeyboardButton;

		public:
			explicit WatchKeyboard();
			~WatchKeyboard() override;

			std::string_view getText() const;
			void setText(const std::string_view& value);

			static WatchKeyboard* show();
			static void hide();

			void setAZLayout();
			void setIntLayout(bool allowNegative = true);
			void setFloatLayout(bool allowNegative = true);
			void setOnInputFinished(const std::function<void(const std::string_view&)>& value);

		protected:
			void onEventBeforeChildren(Event* event) override;

		private:
			static WatchKeyboard* instance;

			std::function<void(const std::string_view&)> onInputFinished = nullptr;

			OverlayShape overlay {};
			Layout valueLayout {};
			RectangularShape valueBackgroundRect {};

			MarginTransform valueTextTransform {};
			TextView valueText {};

			Layout buttonsLayout {};
			RectangularShape buttonsBackgroundRect {};

			MarginTransform buttonsRowsTransform {};
			StackLayout buttonsRows {};

			WatchKeyboardButtonsRow* addButtonsRow();
			WatchKeyboardButtonsRow* addButtonsRow(const std::initializer_list<WatchKeyboardButton*>& buttons);
			WatchKeyboardButtonsRow* addButtonsRow(const std::initializer_list<char>& buttons);

			void focusLast() const;
			void onInput(char ch);
			void onBackspace();
			void onEnter() const;
	};
}
