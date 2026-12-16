#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Theme.hpp"
#include "UI/Navigation/Menu.hpp"

namespace pizda {
	using namespace YOBA;

	class Page : public Layout {
		public:
			Page();

			StackLayout rows {};
			TextView title {};
	};

	class MenuPage : public Page {
		public:
			MenuPage();

			constexpr static uint8_t menuWidth = 140;

			constexpr static uint8_t menuItemCount = 5;
			constexpr static uint8_t menuHeight = (MenuItem::height + Menu::itemSpacing) * menuItemCount - Menu::itemSpacing;

			Menu menu {};
	};
}