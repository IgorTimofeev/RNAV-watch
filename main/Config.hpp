#pragma once

#include "driver/ledc.h"
#include "cstdint"
#include "esp_adc/adc_oneshot.h"
#include "driver/uart.h"
#include "driver/gpio.h"
#include "driver/spi_master.h"

namespace pizda {
	class Config {
		public:
			class SPI {
				public:
					constexpr static spi_host_device_t hostDevice = SPI2_HOST;

					constexpr static gpio_num_t MOSI = GPIO_NUM_6;
					constexpr static gpio_num_t MISO = GPIO_NUM_5;
					constexpr static gpio_num_t SCK = GPIO_NUM_4;
			};

			class GNSS {
				public:
					constexpr static uart_port_t UARTPort = UART_NUM_1;
					constexpr static gpio_num_t RX = GPIO_NUM_20;
					constexpr static gpio_num_t TX = GPIO_NUM_21;

			};

			class display {
				public:
					constexpr static uint8_t SPIMode = 0;
					constexpr static uint32_t SPIFrequencyHz = 60'000'000;

					constexpr static gpio_num_t SS = GPIO_NUM_8;
					constexpr static gpio_num_t DC = GPIO_NUM_9;
					constexpr static gpio_num_t RST = GPIO_NUM_7;
			};

			class buttons {
				public:
					constexpr static gpio_num_t up = GPIO_NUM_1;
					constexpr static gpio_num_t middle = GPIO_NUM_2;
					constexpr static gpio_num_t down = GPIO_NUM_3;

			};
	};
}
