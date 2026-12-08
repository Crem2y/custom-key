#pragma once

// hardware info
#define HW_NAME         "Custom Key"
#define HW_INFO_VERSION 0x0100 // V1.0.0
#define HW_INFO_SUPPORT 0x00000000 //placeholder

// software info
// #define SW_INFO_VERSION 0x1000 // V1.0.00
#define SW_INFO_VERSION \
    ((SW_VERSION_MAJOR << 12) | \
     (SW_VERSION_MINOR << 8)  | \
     ((SW_VERSION_PATCH / 10) << 4) | \
     (SW_VERSION_PATCH % 10))
#define SW_INFO_SUPPORT 0x00000000 //placeholder

// build date
#define DATE_YY ((__DATE__ [9] - '0') * 10 + (__DATE__ [10] - '0'))
#define DATE_MM (__DATE__ [2] == 'n' ? (__DATE__ [1] == 'a' ? 1 : 6) \
: __DATE__ [2] == 'b' ? 2 \
: __DATE__ [2] == 'r' ? (__DATE__ [0] == 'M' ? 3 : 4) \
: __DATE__ [2] == 'y' ? 5 \
: __DATE__ [2] == 'l' ? 7 \
: __DATE__ [2] == 'g' ? 8 \
: __DATE__ [2] == 'p' ? 9 \
: __DATE__ [2] == 't' ? 10 \
: __DATE__ [2] == 'v' ? 11 : 12)
#define DATE_DD ((__DATE__ [4] == ' ' ? 0 : __DATE__ [4] - '0') * 10 \
+ (__DATE__ [5] - '0'))
#define TIME_HH ((__TIME__ [0] - '0') * 10 + (__TIME__ [1] - '0'))
#define TIME_MM ((__TIME__ [3] - '0') * 10 + (__TIME__ [4] - '0'))
#define TIME_SS ((__TIME__ [6] - '0') * 10 + (__TIME__ [7] - '0'))

// build date (BCD)
#define DATE_YY_BCD ((DATE_YY / 10) << 4 | (DATE_YY % 10))
#define DATE_MM_BCD ((DATE_MM / 10) << 4 | (DATE_MM % 10))
#define DATE_DD_BCD ((DATE_DD / 10) << 4 | (DATE_DD % 10))
#define TIME_HH_BCD ((TIME_HH / 10) << 4 | (TIME_HH % 10))
#define TIME_MM_BCD ((TIME_MM / 10) << 4 | (TIME_MM % 10))
#define TIME_SS_BCD ((TIME_SS / 10) << 4 | (TIME_SS % 10))

// pin definitions
#define PIN_LOG_TX      0
#define PIN_LOG_RX      1
    #define HW_LOG_CH       uart0
    #define HW_LOG_BAUD     115200
#define PIN_BTN_01      2
#define PIN_BTN_02      3
#define PIN_BTN_03      4