
#include "include/adv_battery_meter.h"

std::size_t AdvBatteryMeter::getBatteryState() const {
    double battery = robot->getBattery();
    if (std::fabs(battery - std::round(battery)) < BATTERY_EPSILON)
        battery = std::round(battery);
    return static_cast<size_t>(battery);
}