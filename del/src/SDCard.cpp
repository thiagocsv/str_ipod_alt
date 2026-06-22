#include "esp_vfs_fat.h"
#include "driver/sdspi_host.h"
#include "driver/spi_common.h"
#include "sdmmc_cmd.h"
#include "include/AppConfig.hpp"

bool sdInit()
{
    esp_err_t ret;

    esp_vfs_fat_sdmmc_mount_config_t mount_config =
    {
        .format_if_mount_failed = false,
        .max_files = 6,
        .allocation_unit_size = 16384
    };

    sdmmc_host_t host = SDSPI_HOST_DEFAULT();

    spi_bus_config_t bus_config =
    {
        .mosi_io_num = PIN_SD::MOSI,
        .miso_io_num = PIN_SD::MISO,
        .sclk_io_num = PIN_SD::CLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 4000
    };

    ret = spi_bus_initialize((spi_host_device_t)host.slot, &bus_config, SDSPI_DEFAULT_DMA);
    if(ret != ESP_OK)
        return false;

    sdspi_device_config_t slot_config = SDSPI_DEVICE_CONFIG_DEFAULT();
    slot_config.gpio_cs = (gpio_num_t)PIN_SD::CS;
    slot_config.host_id = (spi_host_device_t)host.slot;

    sdmmc_card_t *sdcard;

    ret = esp_vfs_fat_sdspi_mount(CONF::MOUNT_POINT, &host, &slot_config, &mount_config, &sdcard);

    return true;
}
