#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>
#include <YOBA/resources/fonts/Unscii16Font.hpp>
#include <YOBA/resources/fonts/PIXY10Font.hpp>
#include <YOBA/resources/fonts/Vaticanus8Font.hpp>

namespace pizda {
	using namespace YOBA;

	class Theme {
		public:
			static RGB565Color bg1;
			static RGB565Color bg2;
			static RGB565Color bg3;
			static RGB565Color bg4;
			static RGB565Color bg5;
			static RGB565Color bg6;
			static RGB565Color bg7;

			static RGB565Color fg1;
			static RGB565Color fg2;
			static RGB565Color fg3;
			static RGB565Color fg4;
			static RGB565Color fg5;
			static RGB565Color fg6;
			static RGB565Color fg7;

			static RGB565Color bgRed1;
			static RGB565Color bgRed2;
			static RGB565Color bgRed3;

			static RGB565Color fgRed1;

			static RGB565Color good;

			static RGB565Color bad1;
			static RGB565Color bad2;

			static RGB565Color red;
			static RGB565Color redBright;
			static RGB565Color purple1;
			static RGB565Color purple2;
			static RGB565Color green;
			static RGB565Color yellow;
			static RGB565Color ocean;

			static RGB565Color speedBarWhite;
			static RGB565Color speedBarGreen;
			static RGB565Color speedBarYellow;
			static RGB565Color speedBarRed;

			constexpr static Unscii16Font fontBig {};
			constexpr static PIXY10Font fontNormal {};
			constexpr static Vaticanus8Font fontSmall {};

			static void setDark();
			static void setBright();

		private:
			static void setCommon();
	};
}