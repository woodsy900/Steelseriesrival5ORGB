#include "RGBController_SteelSeriesRival5.h"

/*RGBController_SteelSeriesRival5::RGBController_SteelSeriesRival5(SteelSeriesMouseController* controller_ptr)
{
    controller = controller_ptr;
}
*/

RGBController_SteelSeriesRival5::RGBController_SteelSeriesRival5(SteelSeriesMouseController* controller_ptr)
{
    controller              = controller_ptr;

    name                    = controller->GetNameString();
    vendor                  = "SteelSeries";
    type                    = DEVICE_TYPE_MOUSE;
    description             = "SteelSeries Mouse Device";
    location                = controller->GetDeviceLocation();
    serial                  = controller->GetSerialString();
    version                 = controller->GetFirmwareVersion();

    mode Direct;
    Direct.name             = "Direct";
    Direct.value            = STEELSERIES_MOUSE_EFFECT_DIRECT;
    Direct.flags            = MODE_FLAG_HAS_PER_LED_COLOR;
    Direct.color_mode       = MODE_COLORS_PER_LED;
    Direct.brightness_min   = 0x00;
    Direct.brightness_max   = STEELSERIES_MOUSE_BRIGHTNESS_MAX;
    Direct.brightness       = STEELSERIES_MOUSE_BRIGHTNESS_MAX;

    mode Breathing;
    Breathing.name          = "Breathing";
    Breathing.value         = STEELSERIES_MOUSE_EFFECT_BREATHING_MIN;
    Breathing.flags         = MODE_FLAG_HAS_PER_LED_COLOR | MODE_FLAG_HAS_SPEED | MODE_FLAG_MANUAL_SAVE;
    Breathing.color_mode    = MODE_COLORS_PER_LED;
    Breathing.speed_min     = 0;
    Breathing.speed_max     = 2;
    Breathing.speed         = 1;

    mode SpectrumCycle;
    SpectrumCycle.name      = "Spectrum Cycle";
    SpectrumCycle.value     = STEELSERIES_MOUSE_EFFECT_SPECTRUM_CYCLE;
    SpectrumCycle.flags     = MODE_FLAG_MANUAL_SAVE;

    mode RainbowBreathing;
    RainbowBreathing.name   = "Rainbow Breathing";
    RainbowBreathing.value  = STEELSERIES_MOUSE_EFFECT_RAINBOW_BREATHING;
    RainbowBreathing.flags  = MODE_FLAG_MANUAL_SAVE;

    /*------------------------------------------------------------------------*\
    | This is a pretty cool mode where it flashes random colors.               |
    |                                                                          |
    | However, the flashes are in the frequency range where it probably needs  |
    | a proper warning for it to be compiled in by default.                    |
    |                                                                          |
    | It is disabled in the vendor software, and is only known about as it is  |
    | documented in rivalcfg.                                                  |
    |                                                                          |
    | If this does get re-enabled, worth noting it has an issue where this     |
    | mode is black if you come directly from one of the pulsating modes.      |
    \*------------------------------------------------------------------------*/
    /*
    mode Disco;
    Disco.name              = "Disco";
    Disco.value             = STEELSERIES_MOUSE_EFFECT_DISCO;
    Disco.flags             = MODE_FLAG_MANUAL_SAVE;
    modes.push_back(Disco);
    */

    steelseries_mouse mouse = controller->GetMouse();

    for(const uint8_t i: mouse.modes)
    {
        switch(i)
        {
            case STEELSERIES_MOUSE_EFFECT_SPECTRUM_CYCLE:
                modes.push_back(SpectrumCycle);
                break;
            case STEELSERIES_MOUSE_EFFECT_BREATHING_MIN:
                modes.push_back(Breathing);
                break;
            case STEELSERIES_MOUSE_EFFECT_DIRECT:
                modes.push_back(Direct);
                break;
            case STEELSERIES_MOUSE_EFFECT_RAINBOW_BREATHING:
                modes.push_back(RainbowBreathing);
                break;
        }
    }

    SetupZones();
}

RGBController_SteelSeriesRival5::~RGBController_SteelSeriesRival5()
{
    Shutdown();

    delete controller;
}


void RGBController_SteelSeriesRival5::SetupZones()
{
    steelseries_mouse mouse = controller->GetMouse();

    zone lighting_zone;

    lighting_zone.name       = "Whole Mouse";
    lighting_zone.type       = ZONE_TYPE_LINEAR;
    lighting_zone.leds_min   = static_cast<unsigned int>(mouse.leds.size());
    lighting_zone.leds_max   = static_cast<unsigned int>(mouse.leds.size());
    lighting_zone.leds_count = static_cast<unsigned int>(mouse.leds.size());

    zones.push_back(lighting_zone);

    for(const led_info& info : mouse.leds)
    {
        led mouse_led;

        mouse_led.name  = info.name;
        mouse_led.value = info.value;

        leds.push_back(mouse_led);
    }

    SetupColors();
}

void RGBController_SteelSeriesRival5::DeviceUpdateLEDs()
{
    printf("DeviceUpdateLEDs()\n");

    static_cast<SteelSeriesRival5Controller*>(controller)
        ->UpdateLEDs(colors);
}

void RGBController_SteelSeriesRival5::DeviceUpdateZoneLEDs(int)
{
    printf("DeviceUpdateZoneLEDs()\n");

    DeviceUpdateLEDs();
}

void RGBController_SteelSeriesRival5::DeviceUpdateSingleLED(int)
{
    printf("DeviceUpdateSingleLED()\n");

    DeviceUpdateLEDs();
}
void RGBController_SteelSeriesRival5::DeviceUpdateMode()
{
    DeviceUpdateLEDs();
}

void RGBController_SteelSeriesRival5::DeviceSaveMode()
{
}