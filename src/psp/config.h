/*
  ***************************************************
  PSPdisp (c) 2008 - 2015 Jochen Schleu

  config.h

  This software is licensed under the BSD license.
  See license.txt for details.
  ***************************************************
*/

#ifndef CONFIG_H
#define CONFIG_H

#include <stdio.h>
#include <string.h>
#include "../shared.h"

int configAutoStart;
int configAutoTimeout;
int configUsbSave;
int configUsbSaveScreenBacklight;
int configUsbSaveClearScreen;
int configUsbSaveTimeout;
int configUsbSaveDownClock;
int configUsbClockSpeed;
int configUsbMode;
int configBrightness;
int configAutosetBrightness;
int configXOButtons;
int configMenuButton;
int configTimeFormat;
int configVerboseBattery;
int configTransparentMenu;

PSPdispComSettingsReceived configPCSettings;

void configLoadConfiguration();
void configLoadInteger(FILE* file, char* name, int* value, int defaultValue, int minValue, int maxValue);
void configLoadString(FILE* file, char* name, char* value, char* defaultValue, int minLength, int maxLength);
void configSaveConfiguration();


#endif
