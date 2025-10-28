/*
 * NAME : HEMANTH KS
 * DATE : 01-02-2024
 * DESCRIPTION : CAR BLACK BOX PROJECT
 */

#include "Main.h"

#pragma config WDTE = OFF

// init_config Function Definition
static void init_config(void) 
{
    // Calling Initial Configuration Functions for CLCD, Digital Keypad, I2C, ADC, RTC, Timer2 Peripherals
    init_clcd();
    init_digital_keypad();
    init_i2c(100000);
    init_adc();
    init_ds1307();
    init_timer2();
    init_uart(9600);
    
    // Enabling Global & Peripheral Interrupts
    GIE = PEIE = ON;
}

// Main Function
void main(void) 
{
    // Calling init_config Function
    init_config();
    
    // Variables & Array Declaration
    unsigned char Screen = DASHBOARD, No_of_Gears = LEAST_GEARS, Speed = LEAST_SPEED, Key, Long_Key, Login, Login_Return, Menu_Return, Menu_Screen, Pin_Return, Time_Return;
    char Events[3] = INITIAL;
    
    // Calling Store_Logs Function To Store Logs
    Store_Logs(Events,Speed);
    
    // Calling eeprom_at24c04_str_write Function to Write SYSTEM_PASSWORD at PASSWORD_ADDRESS
    eeprom_at24c04_str_write(PASSWORD_ADDRESS,SYSTEM_PASSWORD);
    
    // Super Loop
    while (1) 
    { 
        // Calling Capture_Speed Function To Get Speed
        Capture_Speed(&Speed);
        
        // Calling read_digital_keypad Function
        Key = read_digital_keypad();
        
        // Providing Delay to Avoid Bouncing Effects of Digital Keypad
        __delay_us(100);
        
        // Calling Capture_Gears & Store_Logs Functions If Key is Switch 1 or 2 or 3
        if ( Key == SW1 || Key == SW2 || Key == SW3 )
        {
            // Calling Capture_Gears Function to Capture Gears
            Capture_Gears(Events,Key,&No_of_Gears);
         
            // Calling Store_Logs Function
            Store_Logs(Events,Speed);
        }
        
        // Calling Display_Login_Screen Function If Key is Switch 4 or 5 & Screen is DASHBOARD
        else if ( ( Key == SW4 || Key == SW5 ) && Screen == DASHBOARD  )
        {
            // Updating Screen With LOGIN
            Screen = LOGIN;
            
            Display_Login_Screen();
            
            // Updating Login With NO_ATTEMPTS_LEFT
            Login = DASHBOARD;
        }
        
        // Going Back to DASHBOARD When Switch 5 is Pressed for Long in Menu Screen
        else if ( Key == SW5_LP && Screen == MENU )
        {
            Clear_Screen();
            
            // Updating Login With NO_ATTEMPTS_LEFT
            Screen = DASHBOARD;
        }
        
        // Going Back to DASHBOARD When Switch 5 is Pressed for Long in View Logs Menu
        else if ( Key == SW5_LP && Screen == VIEW_LOGS )
        {
            Clear_Screen();
            
            // Updating Login With NO_ATTEMPTS_LEFT
            Screen = DASHBOARD;
        }
       
        // Calling Manage_Menu_Screens Function to Enter into Selected Menu When Switch 4 is Pressed for Long in Menu Screen
        else if ( Key == SW4_LP && Screen == MENU )    
        Manage_Menu_Screens(&Screen,&Login,Menu_Screen,Speed);
         
        // Using Switch Case For Screen
        switch ( Screen )
        {
            // Case for DASHBOARD
            case DASHBOARD :
            
            // Calling Display_Dashboard Function
            Display_Dashboard(Events,Speed);
                
            break;
            
            // Case for LOGIN
            case LOGIN :
            
            // Calling Verify_Login Function & Collecting Return Value
            Login_Return = Verify_Login(Key,Login);
            
            // Displaying Dashboard Screen When Login_Return is IDLE
            if ( Login_Return == IDLE )
            {
                Screen = DASHBOARD;
      
                Clear_Screen_Turn_off_Cursor();
                Display_Dashboard(Events,Speed);
            }
            
            // Displaying Menu Screen When Login_Return is LOGIN_SUCCESS
            else if ( Login_Return == LOGIN_SUCCESS )
            {
                Screen = Login = MENU;
          
                Clear_Screen_Turn_off_Cursor();  
                continue;
            }
            
            break;
            
            // Case for MENU
            case MENU :
                
            // Calling Display_Menu_Screens Function to Display Menu Screens
            Menu_Return = Display_Menu_Screens(Login,Key);
            
            // Displaying Dashboard Screen if Menu_Return is IDLE
            if ( Menu_Return == IDLE  )
            {
                Screen = DASHBOARD;
      
                Clear_Screen();
                Display_Dashboard(Events,Speed);
            }
            
            // Else Updating Menu_Screen with Menu_Return
            else 
            Menu_Screen = Menu_Return;
             
            break;  
            
            // Case for VIEW_LOGS
            case VIEW_LOGS :
    
            // Calling VIEW_LOGS Function
            View_Logs(Key,Login);
            
            break;
            
            // Case for CLEAR_LOGS
            case CLEAR_LOGS :
                
            Clear_Screen();
            
            // Calling Clear_Logs Function to Clear Logs & Store_Logs Function to update Event 
            Clear_Logs();
            Store_Logs(CLEARED_LOGS,Speed);
              
            Screen = MENU;
                
            break;
            
            // Case for SET_TIME
            case SET_TIME :
                
            // Calling Set_Time Function to Change Time
            Time_Return = Set_Time(Key,Login);
            
            if ( Time_Return == TIME_CHANGE_SUCCESS )
            {
                Clear_Screen();
                Screen = Login = MENU;
            }
     
            break;
                    
            // Case for CHANGE_PIN
            case CHANGE_PIN :
            
            // Calling Change_Pin Function to Change Pin
            Pin_Return = Change_Pin(Key,Login);
            
            // Updating Event When Pin_Return is PIN_CHANGE_SUCCESS
            if ( Pin_Return == PIN_CHANGE_SUCCESS )
            {
                Clear_Screen();
                
                Store_Logs(CHANGED_PIN,Speed);
                
                Screen = MENU;
            }
            
            // Going Back to Dashboard When Pin_Return is IDLE
            else if ( Pin_Return == IDLE )
            {
                Screen = DASHBOARD;
      
                Clear_Screen();
                Display_Dashboard(Events,Speed);
            }
               
            break;
        }
            
        // Updating Login with NO_SCREEN
        Login = NO_SCREEN;
    }
    
    return;
}
