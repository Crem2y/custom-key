#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// pico libraries
#include "pico/stdlib.h"
#include "pico/multicore.h"

// common
#include "common.h"
#include "hw_def.h"

// drivers
#include "led_builtin.h"
#include "system_time.h"
#include "temp_builtin.h"
#include "usb_device.h"

// middlewares
#include "led_control.hpp"
#include "temperature.hpp"

// middleware lib 
extern ledControl LedCtrl;
extern temperature Temperature;