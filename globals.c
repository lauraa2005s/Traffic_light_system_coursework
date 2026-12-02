/*
 * Filename: globals.c
 * Author: Laura Salomon
 * Date: 02/12
 * Revision Number: 1
 * Target Device: PIC18F452
 * Compiler: XC8
 * Summary: Defines every global variable used by the system.
 *          They are declared extern in trafficlightsystem.h so the other files can use them.
*/

//Included Files
#include "trafficlightsystem.h"

//Global Variables

//written by interrupts so must be volatile
volatile unsigned char tick_flag = 0;                 //Timer 2 sets this to 1 every 10ms
volatile unsigned char road_sensors[NUM_SENSORS] = {0}; //Latest reading (ADRESH) from AN0-AN3
volatile unsigned char current_channel = 0;             //Which ADC channel is being converted now
volatile unsigned char ped_request = 0;               //1 = a crossing button has been pressed (latched)

//written by main loop
unsigned char sensor_present[NUM_SENSORS] = {0};      //1 = vehicle detected on that sensor
unsigned char main_traffic = 0;                       //Vehicle on either main road sensor 
unsigned char main_input = 0;                         //Input M: main_traffic and not max_green_reached
unsigned char max_green_reached = 0;                  //1 = main road has had its 2 minute maximum green
unsigned int  max_green_timer = 0;                    //Ticks left before the main green maximum is reached
unsigned char side_request = 0;                       //REQUEST flag: vehicle has been seen on the side road (latched)
unsigned char side_served = 0;                        //SERVED flag: side road has had its green this cycle
unsigned char ped_served = 0;                         //SERVED flag: pedestrians have had their green this cycle
unsigned char side_input = 0;                         //Input S: side_request and not side_served
unsigned char ped_input = 0;                          //Input P: ped_request and not ped_served
unsigned char sm_inputs = 0;                          //Inputs packed as binary M S P 
unsigned char current_state = S3;                     //Present state of the state machine
unsigned int  state_timer = 0;                        //Number of ticks left in the present state                   
