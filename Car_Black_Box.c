#include "Main.h"

// Global Variables & Array Declarations
unsigned char Clock[3], Idle_Time = MAX_IDLE_TIME, field, Flag, Sec, mkey;
char Time[7], Logs[11];
short Bytes = -1, No_of_Events = -1;
unsigned int Block_Time, wait, once;
char *Menus[] = {SCREEN1, SCREEN2, SCREEN3, SCREEN4, SCREEN5}; 

// Display_Dashboard Function Definition
void Display_Dashboard(char *Events,unsigned char Speed)
{
    // Displaying DASHBOARD_TITLES
    clcd_print(DASHBOARD_TITLES,LINE1(1));
    
    // Calling Capture_Time Function To Capture Time
    Capture_Time();
    
    // Displaying Time 
    clcd_putch(Time[0],LINE2(1));
    clcd_putch(Time[1],LINE2(2));
    clcd_putch(':',LINE2(3));
    clcd_putch(Time[2],LINE2(4));
    clcd_putch(Time[3],LINE2(5));
    clcd_putch(':',LINE2(6));
    clcd_putch(Time[4],LINE2(7));
    clcd_putch(Time[5],LINE2(8));
    
    // Displaying Event 
    clcd_print(Events,LINE2(10));
    
    // Displaying Speed
    clcd_putch(( (Speed / 10) + '0' ),LINE2(14));
    clcd_putch(( (Speed % 10) + '0' ),LINE2(15));
}

// Display_Login_Screen Function Definition
void Display_Login_Screen(void)
{   
    // Calling Clear_Screen Function to Clear the Screen
    Clear_Screen();
    
    // Displaying LOGIN_TITLE
    clcd_print(LOGIN_TITLE,LINE1(0));
    clcd_print("LOGIN : ",LINE2(0));
    
    //  calling clcd_write Function to Blink Cursor
    clcd_write(LINE2(8),INST_MODE);
    clcd_write(DISP_ON_AND_CURSOR_ON,INST_MODE);
}

// Display_Menu_Screens Function Definition
unsigned char Display_Menu_Screens(unsigned char Login,unsigned char Key)
{
    static unsigned char Select_Screen;
    
    // Validating Whether Login is MENU or Not
    if ( Login == MENU ) 
    {
        Idle_Time = MAX_IDLE_TIME;
        Select_Screen = 0;
        Clear_Screen();
    }
    
    // Returning IDLE if Idle_Time Reaches LEAST_IDLE_TIME
    if ( Idle_Time == LEAST_IDLE_TIME )
    return IDLE;

    // Decrementing Select_Screen When Key is Switch 4
    if ( Key == SW4 && Select_Screen > LEAST_SCREENS )
    {
        Select_Screen--;
        Clear_Screen();
        Idle_Time = MAX_IDLE_TIME;
    }
    
    // Incrementing Select_Screen When Key is Switch 5
    else if ( Key == SW5 && Select_Screen < MAX_SCREENS )
    {
        Select_Screen++;
        Clear_Screen();
        Idle_Time = MAX_IDLE_TIME;
    }
    
    // Displaying Arrow on LINE1 of CLCD When Select_Screen is less than MAX_SCREENS
    if ( Select_Screen < MAX_SCREENS )
    {
        clcd_print("->",LINE1(0));
        clcd_print(Menus[Select_Screen],LINE1(3));
        clcd_print(Menus[Select_Screen + 1],LINE2(3));
    }
    
    // Displaying Arrow on LINE2 of CLCD When Select_Screen is Equal to MAX_SCREENS
    if ( Select_Screen == MAX_SCREENS )
    {
        clcd_print("->",LINE2(0));
        clcd_print(Menus[Select_Screen - 1],LINE1(3));
        clcd_print(Menus[Select_Screen],LINE2(3));
    }
    
    return Select_Screen;
}

// Store_Logs Function Definition
void Store_Logs(char *Events,unsigned char Speed)
{
    //Capture_Time();
    
    // Storing Time, Events & Speed Information in Logs
    strncpy(Logs,Time,6);
    strncpy(&Logs[6],Events,2);
    Logs[8] = ( Speed / 10 ) + '0';
    Logs[9] = ( Speed % 10 ) + '0';
    
    Logs[10] = '\0';
    
    // Calling Write_Logs_to_EEPROM Function
    Write_Logs_to_EEPROM();
}

// Write_Logs_to_EEPROM Function Definition
void Write_Logs_to_EEPROM(void)
{
    static unsigned char Memory_Loc = LOGS_ADDRESS;
    
    // Resetting Bytes to LEAST_LOGS When it Reaches MAX_LOGS
    if ( ++Bytes == MAX_LOGS )
    Bytes = LEAST_LOGS;
    
    // Updating Memory_Loc for Every MAX_LOGS & Bytes Position
    Memory_Loc = (unsigned char) ( (Bytes * MAX_LOGS) + LOGS_ADDRESS );
  
    // Calling eeprom_at24c04_str_write Function To Write Logs to Memory_Loc
    eeprom_at24c04_str_write(Memory_Loc,Logs); 
    
    if ( No_of_Events < (MAX_LOGS - 1) )
    No_of_Events++;
}

// Capture_Speed Function Definition
void Capture_Speed(unsigned char *Speed)
{
    // Calling read_adc Function & Storing ADC Value in Speed
    *Speed = (unsigned char) (read_adc() / 10);
        
    // Resetting Speed to MAX_SPEED When it Goes Out of MAX_SPEED
    if ( *Speed > MAX_SPEED )
    *Speed = MAX_SPEED;        
}

// Capture_Gears Function Definition
void Capture_Gears(char *Events,unsigned char Key,unsigned char *No_of_Gears)
{
    // Gears Array
    char *Gears[] = {GEAR_NEUTRAL, GEAR1, GEAR2, GEAR3, GEAR4, GEAR_REVERSE};
    
    // Changing to Collision When Switch 1 is Pressed
    if ( Key == SW1 )
    strcpy(Events,COLLISION);
    
    // Incrementing Gears & Updating Event When Switch 2 is Pressed
    else if ( Key == SW2 && *No_of_Gears < MAX_GEARS )
    {
        strcpy(Events,Gears[*No_of_Gears]);
        *No_of_Gears += 1;
    }
    
    // Decrementing Gears & Updating Event When Switch 3 is Pressed
    else if ( Key == SW3 && *No_of_Gears > LEAST_GEARS )
    {
        *No_of_Gears -= 1;
        strcpy(Events,Gears[*No_of_Gears]);
    }        
}

// Capture_Time Function Definition
void Capture_Time(void)
{
    // Calling read_ds1307 Function To Read Hours , Minutes & Seconds Information From RTC
    Clock[0] = read_ds1307(HOUR_ADDR);
    Clock[1] = read_ds1307(MIN_ADDR); 
    Clock[2] = read_ds1307(SEC_ADDR);
    
    // Converting The BCD Value of RTC into Character & Storing it in Time Array
    Time[0] = ((Clock[0] >> 4) & 0x03) + '0';
    Time[1] = (Clock[0] & 0x0F) + '0'; 
    Time[2] = ((Clock[1] >> 4) & 0x07) + '0';
    Time[3] = (Clock[1] & 0x0F) + '0';
    Time[4] = ((Clock[2] >> 4) & 0x07) + '0';
    Time[5] = (Clock[2] & 0x0F) + '0';
    Time[6] = '\0';   
}

// Verify_Login Function Definition
unsigned char Verify_Login(unsigned char Key,unsigned char Login)
{
    static char User_Password[MAX_PASS_DIGITS];
    char System_Password[MAX_PASS_DIGITS];
    static unsigned char Attempts = MAX_ATTEMPTS, Index = START_INDEX;
    
    // Validating Whether Login is Equal to DASHBOARD or Not
    if ( Login == DASHBOARD )
    {
        // Resetting Attempts to MAX_ATTEMPTS
        Attempts = MAX_ATTEMPTS;
        
        // Clearing User_Password Array
        User_Password[0] = User_Password[1] = User_Password[2] = User_Password[3] = '\0';
        
        // Resetting Index to START_INDEX
        Index = START_INDEX;
        
        // Updating Key with ALL_RELEASED for First Switch Press
        Key = ALL_RELEASED;
        
        // Updating Idle_Time with MAX_IDLE_TIME
        Idle_Time = MAX_IDLE_TIME;
    }
    
    // Returning IDLE if Idle_Time Reaches LEAST_IDLE_TIME
    if ( Idle_Time == LEAST_IDLE_TIME )
    return IDLE;
    
    __delay_ms(50);
    
    // Storing ONE in User_Password & Incrementing Index When Key is SW4
    if ( Key == SW4 && Index < MAX_INDEX )
    {
        User_Password[Index++] = ONE;
        clcd_putch(HIDE,LINE2(Index + 7));
        Idle_Time = MAX_IDLE_TIME;
    }
    
    // Storing ZERO in User_Password & Incrementing Index When Key is SW5
    else if ( Key == SW5 && Index < MAX_INDEX )
    {
        User_Password[Index++] = ZERO;
        clcd_putch(HIDE,LINE2(Index + 7));
        Idle_Time = MAX_IDLE_TIME;
    }
    
    // Validating Whether Index Reached MAX_INDEX or NOT
    if ( Index == MAX_INDEX )
    {
        // Resetting Index to START_INDEX
        Index = START_INDEX;
        
        // Reading System Password from EEPROM & Storing it in System_Password Array
        System_Password[0] = eeprom_at24c04_random_read(PASS_ADDR1);
        System_Password[1] = eeprom_at24c04_random_read(PASS_ADDR2);
        System_Password[2] = eeprom_at24c04_random_read(PASS_ADDR3);
        System_Password[3] = eeprom_at24c04_random_read(PASS_ADDR4);
    
        // Displaying A Success Message if User & System Passwords are Matching 
        if ( !strncmp(User_Password,System_Password,MAX_INDEX) )
        {
            Clear_Screen_Turn_off_Cursor();
            
            clcd_print("# CORRECT PIN! #",LINE1(0));
            clcd_print("LOGIN SUCCESS!!",LINE2(0));
            
            __delay_ms(3000);
            
            // Returning LOGIN_SUCCESS
            return LOGIN_SUCCESS;
        }
    
        // If User & System Passwords are Not Matching
        else
        {
            Clear_Screen_Turn_off_Cursor();
        
            // Decrementing Attempts & Blocking User When Attempts are Over
            if ( --Attempts == NO_ATTEMPTS_LEFT )
            {
                // Resetting Attempts to MAX_ATTEMPTS & Updating Block Time
                Attempts = MAX_ATTEMPTS;
                Block_Time = BLOCKING_TIME * ONE_MINUTE;
                
                clcd_print("ATTEMPTS OVER!!",LINE1(0));
                __delay_ms(1500);
                
                clcd_print("SCREEN IS LOCKED!",LINE1(0));
                clcd_print("TRY AFTER 15 MIN",LINE2(0));
               
                // Running While Loop Until Block_Time Reaches 0
                while ( Block_Time != 0 )
                {
                    // Displaying Minutes Info
                    clcd_putch( (( (Block_Time / ONE_MINUTE) / 10) + '0'), LINE2(10));
                    clcd_putch( (( (Block_Time / ONE_MINUTE) % 10) + '0'), LINE2(11));
                }  
            }
        
            // Displaying Error Message id User & System Passwords are Not Matching
            else
            {
                clcd_print("## WRONG PIN! ##",LINE1(0));
                clcd_print("ATTEMPTS LEFT: ",LINE2(0));
                clcd_putch(Attempts + '0',LINE2(15));
                
                __delay_ms(3000);
            }
            
            // Calling Display_Login_Screen Function When Index reaches START_INDEX
            if ( Index == START_INDEX )  
            {
                Display_Login_Screen();
                Idle_Time = MAX_IDLE_TIME;
            }
        }
    }
    
    return NO_SCREEN;
}

// Manage_Menu_Screens Function Definition
void Manage_Menu_Screens(unsigned char *Screen,unsigned char *Login,unsigned char Menu,unsigned char Speed)
{
    // Using Switch Case for Menu_Screen
    switch ( Menu )
    {   
        // Case for VIEW_LOGS
        case VIEW_LOGS :
                
        // Updating Screen & Login to VIEW_LOGS
        *Screen = VIEW_LOGS;
        *Login = MAX_LOGS;
                
        Clear_Screen();
                
        // Displaying a Static Message on CLCD
        clcd_print("LN  TIME   E  S",LINE1(0));

        break;
                
        // Case for CLEAR_LOGS
        case CLEAR_LOGS :
                
        // Updating Screen & Login to MENU
        *Screen = CLEAR_LOGS;
        *Login = MENU;
                
        Clear_Screen();
                
        break;
                
        // Case for DOWNLOAD_LOGS
        case DOWNLOAD_LOGS :

        Clear_Screen();
                
        // Displaying a Static Message on CLCD
        clcd_print("PLEASE OPEN YOUR",LINE1(0));
        clcd_print("SERIAL TERMINAL!",LINE2(0));
                
        // Calling Download_Logs Function to Download Logs on Serial Terminal & Updating Event
        Download_Logs();
        Store_Logs(DOWNLOADED_LOGS,Speed);
        __delay_ms(8000);
            
        Clear_Screen();
        clcd_print("UPDATED AS EVENT",LINE1(0));
        clcd_print("GOING BACK......",LINE2(0));
        __delay_ms(8000);
        
        Clear_Screen();
              
        // Updating Screen to DASHBOARD
        *Screen = DASHBOARD;
                           
        break;
                
        // Case for SET_TIME
        case SET_TIME :
                    
        Clear_Screen();
                 
        // Updating Screen & Login With SET_TIME & CHANGE_TIME Respectively
        *Screen = SET_TIME;
        *Login = CHANGE_TIME;
                
        // Printing a Static Message on CLCD
        clcd_print("HH:MM:SS",LINE1(0));
                
        // Calling Store_Logs Function to Update Event
        Store_Logs(SETTED_TIME,Speed);
                
        break;
                
        // Case for CHANGE_PIN
        case CHANGE_PIN :
                
        Clear_Screen();

        // Updating Screen & Login With CHANGE_PIN & PASSWORD_CHANGE Respectively
        *Screen = CHANGE_PIN;
        *Login = PASSWORD_CHANGE;
                              
        break;   
    }
}

// View_Logs Function Definition
void View_Logs(unsigned char Key,unsigned char Login)
{
    char Logs[11];
    static int Index;
    unsigned char Memory_Loc;
    
    // Validating No_of_Events
    if ( No_of_Events != (LEAST_LOGS - 1) )
    {
        // Resetting Index to LEAST_LOGS When Login is MAX_LOGS
        if ( Login == MAX_LOGS )
        Index = LEAST_LOGS;
        
        // Incrementing Index When Switch 4 is Pressed
        if ( Key == SW4 && Index <= No_of_Events )
        Index++;
          
         // Decrementing Index When Switch 5 is Pressed
        else if ( Key == SW5 && Index > LEAST_LOGS )
        Index--;
    
        // Using For Loop to Get Logs From External EEPROM & Storing it in Logs Array
        for ( int Addr = 0; Addr < MAX_LOGS; Addr++ )
        {
            Memory_Loc = (unsigned char) (Index * MAX_LOGS + LOGS_ADDRESS + Addr);
            Logs[Addr] = eeprom_at24c04_random_read(Memory_Loc);
        }
        
        // Resetting Index to LEAST_LOGS When it Reaches MAX_LOGS / No_of_Events
        if ( Index == MAX_LOGS || Index == No_of_Events + 1 )    
        Index = LEAST_LOGS;
        
        // Dispalying Index
        clcd_putch((char)Index + '0',LINE2(0));
        
        // Displaying Time 
        clcd_putch(Logs[0],LINE2(2));
        clcd_putch(Logs[1],LINE2(3));
        clcd_putch(':',LINE2(4));
        clcd_putch(Logs[2],LINE2(5));
        clcd_putch(Logs[3],LINE2(6));
        clcd_putch(':',LINE2(7));
        clcd_putch(Logs[4],LINE2(8));
        clcd_putch(Logs[5],LINE2(9));
        
        // Displaying Event
        clcd_putch(Logs[6],LINE2(11));
        clcd_putch(Logs[7],LINE2(12));
        
        // Displaying Speed
        clcd_putch(Logs[8],LINE2(14));
        clcd_putch(Logs[9],LINE2(15));
      
        Logs[10] = '\0';   
    }
    
    // Displaying Error Message When No Logs are Available
    else if ( No_of_Events == (LEAST_LOGS - 1) )
    {
        Clear_Screen();
        clcd_print("LOGS ARE EMPTY!",LINE1(0));
    }    
}

// Clear_Logs Function Definition
void Clear_Logs(void)
{
    // Resetting Bytes & No_of_Events
    Bytes = No_of_Events = (LEAST_LOGS - 1);  
    
    // Displaying a Static Message on CLCD
    clcd_print("LOGS ARE CLEARED",LINE1(0));
    __delay_ms(5000);
    
    clcd_print("UPDATED AS EVENT",LINE1(0));
    clcd_print("GOING BACK......",LINE2(0));
     __delay_ms(5000);
    
}

// Download_Logs Function Definition
void Download_Logs(void)
{
    int Index = (LEAST_LOGS - 1);
    unsigned char Memory_Loc;
    char Logs[11];
    
    // Displaying a Table on Serial Terminal
    puts("                LOGS AVAILABLE               ");
    putchar('\n');
    putchar('\n');
    putchar('\r');
    puts("---------------------------------------------------");
    putchar('\n');
    putchar('\r');
    puts("S.NO         TIME        EVENT         SPEED");
    putchar('\n');
    putchar('\r');
    puts("---------------------------------------------------");
    putchar('\n');
    putchar('\r');
    
    
    // Using While Loop Until Index is Not Equal to No_of_Events
    while ( Index != No_of_Events )
    {
        Index += 1;
        
        // Using For Loop to Get Logs From External EEPROM & Storing it in Logs Array
        for ( int Addr = 0; Addr < MAX_LOGS; Addr++ )
        {
            Memory_Loc = (unsigned char) (Index * MAX_LOGS + LOGS_ADDRESS + (unsigned char) Addr);
            Logs[Addr] = eeprom_at24c04_random_read(Memory_Loc);
        }
        
        // Displaying Index
        putchar((char)Index+'0');
        puts("           ");
        
        // Displaying Time
        putchar(Logs[0]);
        putchar(Logs[1]);
        putchar(':');
        putchar(Logs[2]);
        putchar(Logs[3]);
        putchar(':');
        putchar(Logs[4]);
        putchar(Logs[5]);
        puts("      ");
        
        // Displaying Event
        putchar(Logs[6]);
        putchar(Logs[7]);
        puts("            ");
        
        // Displaying Speed
        putchar(Logs[8]);
        putchar(Logs[9]);
        
        putchar('\n');
        putchar('\r');
        puts("---------------------------------------------------");
        putchar('\n');
        putchar('\r');
        
        Logs[10] = '\0';
    }  
}

// Set_Time Function Definition
unsigned char Set_Time(unsigned char Key,unsigned char Login)
{
    static unsigned char Blink, Wait, Flag;
    static unsigned int Set_Time[3], Blink_Pos;
    unsigned char Field;
    
    // Validating Whether Login is CHANGE_TIME OR NOT
    if ( Login == CHANGE_TIME )
    {
        // Calling Capture_Time Function to Get Time
        Capture_Time();
        
        // Storing Updated Hour/Minutes/Seconds in Time
        Set_Time[0] = (Time[0] & 0x0F) * 10 + (Time[1] & 0x0F);
        Set_Time[1] = (Time[2] & 0x0F) * 10 + (Time[3] & 0x0F);
        Set_Time[2] = (Time[5] & 0x0F) * 10 + (Time[5] & 0x0F);
        
        Blink_Pos = 2;
        Wait = Blink = Flag = 0;
        Key = ALL_RELEASED;
    }
    
    // Returning TIME_CHANGE_FAILURE if Flag is Set
    if ( Flag )
    return TIME_CHANGE_FAILURE;
    
    // Incrementing Field When Key is Switch 4
    if ( Key == SW4 )
    Set_Time[Blink_Pos]++;
    
    // Blinking Field When Key is Switch 5
    else if ( Key == SW5 )
    Blink_Pos = (Blink_Pos + 1) % 3;
    
    // Validating Whether Key is Switch 4 Long Press or Not
    else if ( Key == SW4_LP )
    {
        // Calling Capture_Time Function
        Capture_Time();
        
        // Updating Hour Field in Original Time
        Field = (unsigned char) ( ((Set_Time[0] / 10) << 4) | Set_Time[0] % 10 );
        Time[0] = (Time[0] & 0xC0) | Field;
        write_ds1307(HOUR_ADDR,Time[0]);
        
        // Updating Minute Field in Original Time
        Field = (unsigned char) ( ((Set_Time[1] / 10) << 4) | Set_Time[1] % 10 );
        Time[1] = (Time[1] & 0x80) | Field;
        write_ds1307(MIN_ADDR,Time[1]);
        
        // Updating Second Field in Original Time
        Field = (unsigned char) ( ((Set_Time[2] / 10) << 4) | Set_Time[2] % 10 );
        Time[2] = (Time[2] & 0x80) | Field;
        write_ds1307(SEC_ADDR,Time[2]);
        
        // Printing a Static Success Message on CLCD
        Clear_Screen();
        clcd_print("# TIME UPDATED #",LINE1(0));
        clcd_print("# SUCCESSFULLY #",LINE2(0));
        __delay_ms(4000);
        
        Clear_Screen();
        clcd_print("UPDATED AS EVENT",LINE1(0));
        clcd_print("GOING BACK......",LINE2(0));
        __delay_ms(4000);
        
        // Updating Flag
        Flag = 1;
        
        // Returning TIME_CHANGE_SUCCESS
        return TIME_CHANGE_SUCCESS; 
    }
    
    // Roll Over Checking for Hour/Minute/Second
    if ( Set_Time[0] > 23 )
    Set_Time[0] = 0;
    
    if ( Set_Time[1] > 59 )
    Set_Time[1] = 0;
    
    if ( Set_Time[2] > 59 )
    Set_Time[2] = 0;
    
    // Validating Wait
    if ( Wait++ )
    {
        Wait = 0;
        Blink = !Blink;
        
        // Validating Blink
        if ( Blink )
        {
            // Blink Field Depending on Blink_Pos
            if ( !Blink_Pos )
            {
                clcd_print("  ",LINE2(0));
                __delay_ms(150);
            }
            
            else if ( Blink_Pos == 1 )
            {
                clcd_print("  ",LINE2(3));
                __delay_ms(150);
            }
            
            else if ( Blink_Pos == 2 )
            {
                clcd_print("  ",LINE2(6));
                __delay_ms(150);
            }
        }
    }
    
    // Displaying Updated Time
    clcd_putch( (unsigned char)( (Set_Time[0] / 10) + '0' ),LINE2(0));
    clcd_putch( ( (Set_Time[0] % 10) + '0' ),LINE2(1));
    clcd_putch(':',LINE2(2));
    clcd_putch( (unsigned char) ( (Set_Time[1] / 10) + '0' ),LINE2(3));
    clcd_putch( ( (Set_Time[1] % 10) + '0' ),LINE2(4));
    clcd_putch(':',LINE2(5));
    clcd_putch( (unsigned char) ( (Set_Time[2] / 10) + '0' ),LINE2(6));
    clcd_putch( ( (Set_Time[2] % 10) + '0' ),LINE2(7));

    return TIME_CHANGE_FAILURE;
}

// Change_Pin Function Definition
unsigned char Change_Pin(unsigned char Key, unsigned char Login)
{
    static char New_Pin[9];
    static int Pin_Pos = 0;
    static unsigned char Cursor = 0, Blink = 0, Flag = 0;
    
    // Blinking Cursor
    if ( Blink++ == 5 )
    {
        Blink = 0;
        Cursor = !Cursor;
    }
    
    // Validating Whether Login is PASSWORD_CHANGE or Not 
    if ( Login == PASSWORD_CHANGE )
    {
        strncpy(New_Pin,"    ", MAX_PASS_DIGITS);
        Pin_Pos = Flag = 0;
        Idle_Time = MAX_IDLE_TIME;
    }
    
    // Returning IDLE if Idle_Time Reaches LEAST_IDLE_TIME
    if ( Idle_Time == LEAST_IDLE_TIME )
    return IDLE;
    
    // Returning PIN_CHANGE_FAILURE if Flag is 1
    if ( Flag )
    return PIN_CHANGE_FAILURE;
    
    // Reading New Pin When Pin_Pos is less than MAX_PASS_DIGITS
    if ( Pin_Pos < MAX_PASS_DIGITS )
    {
        clcd_print("ENTER NEW PIN : ",LINE1(0));
        
        // Blinking Cursor
        if ( !Cursor )
        clcd_putch(BAR,LINE2(Pin_Pos % MAX_PASS_DIGITS));
              
        else 
        clcd_putch(' ',LINE2(Pin_Pos % MAX_PASS_DIGITS));
    }
    
    // Reading New Pin again When Pin_Pos is in between 3 & Double of MAX_PASS_DIGITS
    else if ( Pin_Pos > 3 && Pin_Pos < (MAX_PASS_DIGITS * 2) )
    {
        clcd_print("RE ENTER PIN : ",LINE1(0));
       
        // Blinking Cursor
        if ( !Cursor )
        clcd_putch(BAR,LINE2(Pin_Pos % MAX_PASS_DIGITS));
           
        else 
        clcd_putch(' ',LINE2(Pin_Pos % MAX_PASS_DIGITS));
    }
    
    // Storing ONE in New_Pin When Key is Switch 4
    if ( Key == SW4 )
    {
        New_Pin[Pin_Pos] = ONE;
        Idle_Time = MAX_IDLE_TIME;
        clcd_putch(HIDE, LINE2(Pin_Pos % MAX_PASS_DIGITS));
        Pin_Pos++;
        
        // Clearing CLCD Line2 When Pin_Pos Reaches MAX_PASS_DIGITS
        if ( Pin_Pos == MAX_PASS_DIGITS )
        CLEAR_LINE2;
    }
    
    // Storing ZERO in New_Pin When Key is Switch 5
    else if ( Key == SW5 )
    {
        New_Pin[Pin_Pos] = ZERO;
        Idle_Time = MAX_IDLE_TIME;
        clcd_putch(HIDE, LINE2(Pin_Pos % MAX_PASS_DIGITS));
        Pin_Pos++;
        
         // Clearing CLCD Line2 When Pin_Pos Reaches MAX_PASS_DIGITS
        if ( Pin_Pos == MAX_PASS_DIGITS )
        CLEAR_LINE2;
    }
    
    // Validating Whether Pin_Pos is equal to twice of MAX_PASS_DIGITS or not
    if ( Pin_Pos == (MAX_PASS_DIGITS * 2) )
    {
        // Changing Pin When New Pin & Re-entered Pins are Same
        if ( !strncmp(New_Pin,&New_Pin[MAX_PASS_DIGITS],MAX_PASS_DIGITS) )
        {
            New_Pin[8] = '\0';
            
            // Calling eeprom_at24c04_str_write Function to Change Pin
            eeprom_at24c04_str_write(PASSWORD_ADDRESS,&New_Pin[MAX_PASS_DIGITS]);
            Pin_Pos++;
            Flag = 1;
            
            // Printing a Static Success Message
            Clear_Screen();
            clcd_print("## PIN CHANGED ##",LINE1(0));
            clcd_print("# SUCCESSFULLY!! #",LINE2(0));
            __delay_ms(5000);
            
            Clear_Screen();
            clcd_print("UPDATED AS EVENT",LINE1(0));
            clcd_print("GOING BACK......",LINE2(0));
            __delay_ms(5000);
             
            // Returning PIN_CHANGE_SUCCESS
            return PIN_CHANGE_SUCCESS;
        }
        
        // If Pins are Not Matching
        else
        {
            // Updating Flag
            Flag = 1;
            
            // Printing a Static Failure Message
            Clear_Screen();
            clcd_print("# PIN CHANGE IS #",LINE1(0));
            clcd_print("## FAILURE!!! ##",LINE2(0));
            __delay_ms(5000);
             
            Clear_Screen();
            clcd_print("GOING BACK TO...",LINE1(0));
            clcd_print("## DASHBOARD! ##",LINE2(0));
            __delay_ms(5000);
            
            // Returning PIN_CHANGE_FAILURE
            return PIN_CHANGE_FAILURE;
        }
    }
    
    return PIN_CHANGE_FAILURE;
}

// Clear_Screen Function Definition
void Clear_Screen(void)
{
     // Calling clcd_write Function to Clear CLCD Screen
     clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
     
     // Delay
    __delay_us(500);
}

// Clear_Screen_Turn_off_Cursor Function Definition
void Clear_Screen_Turn_off_Cursor(void)
{
     Clear_Screen();
     clcd_write(DISP_ON_AND_CURSOR_OFF,INST_MODE);
}