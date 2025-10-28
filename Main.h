#ifndef MAIN_H
#define	MAIN_H

#include <xc.h>
#include <string.h>
#include "Digital_Keypad.h"
#include "CLCD.h"
#include "ADC.h"
#include "RTC.h"
#include "I2C.h"
#include "Timer.h"
#include "External_EEPROM.h"
#include "UART.h"
#include "Car_Black_Box.h"

#define ON                  1
#define OFF                 0
#define DASHBOARD           5
#define LOGIN               6
#define MENU                7
#define PASSWORD_ADDRESS    0x00
#define SYSTEM_PASSWORD     "0111"
#define MAX_SPEED           99
#define LEAST_SPEED         0
#define NO_ATTEMPTS_LEFT    0
#define ATTEMPTS_ARE_LEFT   1
#define LOGIN_SUCCESS       1
#define IDLE                9
#define ONE_SECOND          1250
#define NO_SCREEN           0
#define VIEW_LOGS           0
#define CLEAR_LOGS          1
#define DOWNLOAD_LOGS       2
#define SET_TIME            3
#define CHANGE_PIN          4
#define DOWNLOADED_LOGS     "DL"
#define CLEARED_LOGS        "CL"
#define LOGS_POS            0x10
#define PASSWORD_CHANGE     0x20
#define CHANGE_TIME         0x30
#define SETTED_TIME         "ST"
#define TIME_CHANGE_SUCCESS 1
#define TIME_CHANGE_FAILURE 0
#define PIN_CHANGE_SUCCESS  1
#define PIN_CHANGE_FAILURE  0
#define CHANGED_PIN        "CP"



#endif

