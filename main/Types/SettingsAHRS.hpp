#pragma once

#include <NVSSettings.hpp>

namespace pizda {
	using namespace YOBA;
	
	class SettingsAHRS : public NVSSettings {
		public:
			bool GPS = true;
			bool BeiDou = true;
			bool GLONASS = true;
			uint16_t updatingIntervalMs = 0;
			bool simulation = false;

		protected:
			const char* getNamespace() override {
				return "ahrs";
			}

			void onRead(const NVSStream& stream) override {
				updatingIntervalMs = stream.readUint16(_updatingIntervalMs, 1'000);

				GPS = stream.readBool(_GPS, true);
				BeiDou = stream.readBool(_BDS, true);
				GLONASS = stream.readBool(_GLONASS, true);

				simulation = stream.readBool(_simulation, false);
			}

			void onWrite(const NVSStream& stream) override {
				stream.writeUint16(_updatingIntervalMs, updatingIntervalMs);

				stream.writeBool(_GPS, GPS);
				stream.writeBool(_BDS, BeiDou);
				stream.writeBool(_GLONASS, GLONASS);

				stream.writeBool(_simulation, simulation);
			}

		private:
			constexpr static auto _updatingIntervalMs = "ui";

			constexpr static auto _GPS = "gp";
			constexpr static auto _BDS = "bd";
			constexpr static auto _GLONASS = "go";

			constexpr static auto _simulation = "si";

	};
}
