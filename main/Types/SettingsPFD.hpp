#pragma once

#include <NVSSettings.hpp>

namespace pizda {
	using namespace YOBA;

	enum class SettingsPFDScale : uint8_t {
		foot,
		bike,
		car,
		airplane
	};

	class SettingsPFD : public NVSSettings {
		public:
			SettingsPFDScale scale = SettingsPFDScale::bike;
			uint16_t speedKt = 0;
			uint16_t altitudeFt = 0;
			uint16_t pressureHPA = 0;
			uint16_t minimumsFt = 0;

		protected:
			const char* getNamespace() override {
				return "pfd";
			}

			void onRead(const NVSStream& stream) override {
				scale = static_cast<SettingsPFDScale>(stream.readUint8(_scale, static_cast<uint8_t>(SettingsPFDScale::bike)));
				speedKt = stream.readUint16(_speedKt, 10);
				altitudeFt = stream.readUint16(_altitudeFt, 120);
				pressureHPA = stream.readUint16(_pressureHPA, 1013);
				minimumsFt = stream.readUint16(_minimumsFt, 150);
			}

			void onWrite(const NVSStream& stream) override {
				stream.writeUint8(_scale, static_cast<uint8_t>(scale));
				stream.writeUint16(_speedKt, speedKt);
				stream.writeUint16(_altitudeFt, altitudeFt);
				stream.writeUint16(_pressureHPA, pressureHPA);
				stream.writeUint16(_minimumsFt, minimumsFt);
			}

		private:
			constexpr static auto _scale = "sc";
			constexpr static auto _speedKt = "sp";
			constexpr static auto _altitudeFt = "al";
			constexpr static auto _pressureHPA = "pr";
			constexpr static auto _minimumsFt = "mn";

	};
}
