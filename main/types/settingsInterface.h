#pragma once

#include <NVSSettings.hpp>

namespace pizda {
	using namespace YOBA;

	enum class SettingsInterfaceTheme : uint8_t {
		dark,
		bright
	};

	enum class SettingsInterfaceFace : uint8_t {
		PFD,
		chrono,
		rawGNSS
	};

	class SettingsInterface : public NVSSettings {
		public:
			SettingsInterfaceFace face = SettingsInterfaceFace::PFD;
			SettingsInterfaceTheme theme = SettingsInterfaceTheme::dark;

		protected:
			const char* getNamespace() override {
				return "int";
			}

			void onRead(const NVSStream& stream) override {
				face = static_cast<SettingsInterfaceFace>(stream.readUint8(_face, static_cast<uint8_t>(SettingsInterfaceFace::PFD)));
				theme = static_cast<SettingsInterfaceTheme>(stream.readUint8(_theme, static_cast<uint8_t>(SettingsInterfaceTheme::dark)));
			}

			void onWrite(const NVSStream& stream) override {
				stream.writeUint8(_face, static_cast<uint8_t>(face));
				stream.writeUint8(_theme, static_cast<uint8_t>(theme));
			}

		private:
			constexpr static auto _face = "rt";
			constexpr static auto _theme = "th";

	};
}

