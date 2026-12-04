#pragma once

#define RADIOLIB_STATIC_ONLY 1
#include <RadioLib.h>
#include "DakeBoard.h"
#include "DakeLR1121.h"
#include "UnifiedLR1121Wrapper.h"
#include <helpers/radiolib/RadioLibWrappers.h>
#include <helpers/SensorManager.h>

extern DakeBoard board;
extern WRAPPER_CLASS radio_driver;
extern ESP32RTCClock rtc_clock;
extern SensorManager sensors;

bool radio_init();
mesh::LocalIdentity radio_new_identity();
