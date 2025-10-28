#ifndef CAR_BLACK_BOX_H
#define	CAR_BLACK_BOX_H

// Macros
#define DASHBOARD_TITLES          "TIME     EV  SP" 
#define LOGIN_TITLE               "ENTER THE PIN TO"
#define INITIAL         "ON"   
#define COLLISION       "C "
#define GEAR_NEUTRAL    "GN"
#define GEAR1           "G1"
#define GEAR2           "G2"
#define GEAR3           "G3"
#define GEAR4           "G4"
#define GEAR_REVERSE    "GR"
#define MAX_GEARS       6
#define LEAST_GEARS     0
#define LOGS_ADDRESS    0x05
#define MAX_LOGS        10
#define LEAST_LOGS      0
#define MAX_PASS_DIGITS 4
#define MAX_ATTEMPTS    3
#define START_INDEX     0
#define MAX_INDEX       4
#define ONE             '1'
#define ZERO            '0'
#define HIDE            '*'
#define PASS_ADDR1      0x00
#define PASS_ADDR2      0x01
#define PASS_ADDR3      0x02
#define PASS_ADDR4      0x03
#define MAX_IDLE_TIME   5
#define LEAST_IDLE_TIME 0
#define BLOCKING_TIME   16
#define ONE_MINUTE      60
#define MAX_SCREENS     4
#define LEAST_SCREENS   0
#define SCREEN1         "VIEW LOGS"
#define SCREEN2         "CLEAR LOGS"
#define SCREEN3         "DOWNLOAD LOGS"
#define SCREEN4         "SET TIME"
#define SCREEN5         "CHANGE PIN"

// Function Prototypes
void Store_Logs(char *Events,unsigned char Speed);
void Write_Logs_to_EEPROM(void);
void Display_Dashboard(char *Events,unsigned char Speed);
void Capture_Gears(char *Events,unsigned char Key,unsigned char *No_of_Gears);
void Capture_Speed(unsigned char *Speed);
void Capture_Time(void);
void Display_Login_Screen(void);
void Clear_Screen(void);
void Clear_Screen_Turn_off_Cursor(void);
unsigned char Verify_Login(unsigned char Key,unsigned char Login);
unsigned char Display_Menu_Screens(unsigned char Login,unsigned char Key);
void Manage_Menu_Screens(unsigned char *Screen,unsigned char *Login,unsigned char Menu,unsigned char Speed);
void View_Logs(unsigned char Key,unsigned char Login);
void Clear_Logs(void);
void Download_Logs(void);
unsigned char Change_Pin(unsigned char Key,unsigned char Login);
unsigned char Set_Time(unsigned char Key,unsigned char Login);

#endif

