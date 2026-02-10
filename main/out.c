#include <stdbool.h>
#include "hw.h"
#include "pin.h"
#include "out.h"
#include "config.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_timer.h"

static const char *TAG = "DEBUG";

// put #define variables here

// put global variables here
static uint8_t rotations = 0;

// helper functions

// main functions

// add documentation here
void out_init(void)
{
    // implement here
    // i.e. starting state, etc.
} 

// might not use this funciton
void out_deinit(void)
{
    // implement here
    // might be unused depending on init
}

// add documentation here
void out_tick(bool *START_FINISH)
{
    // if start_finish has been tripped, go for it
    if (!(*START_FINISH))
    {
        // start demo (hardcode demo)

        
        // first dispenser
        pin_set_level(HW_DISPENSE_M_A, ON);

        rotations = 0;
        while (rotations < RICE_ROTATIONS)
        {
            ESP_LOGE(TAG, "inside first dispense rotation count");
            // 1. Wait for the switch to be PRESSED (Low)
            while(pin_get_level(HW_DISPENSE_SW_A) == 1) {
                vTaskDelay(pdMS_TO_TICKS(10)); // Yield to CPU
                ESP_LOGE(TAG, "1. Wait for the switch to be PRESSED (Low)");
            }

            // 2. Wait for the switch to be RELEASED (High)
            while(pin_get_level(HW_DISPENSE_SW_A) == 0) {
                vTaskDelay(pdMS_TO_TICKS(10)); // Yield to CPU
                ESP_LOGE(TAG, "2. Wait for the switch to be RELEASED (High)");
            }

            // 3. NOW we have completed one full physical rotation pulse
            rotations++;
        }

        pin_set_level(HW_DISPENSE_M_A, OFF);
        
        // second dispenser
        pin_set_level(HW_DISPENSE_M_B, ON);

        rotations = 0;
        while (rotations < RICE_ROTATIONS)
        {
            ESP_LOGE(TAG, "inside second dispense rotation count");
            // 1. Wait for the switch to be PRESSED (Low)
            while(pin_get_level(HW_DISPENSE_SW_B) == 1) {
                vTaskDelay(pdMS_TO_TICKS(10)); // Yield to CPU
                ESP_LOGE(TAG, "1. Wait for the switch to be PRESSED (Low)");
            }

            // 2. Wait for the switch to be RELEASED (High)
            while(pin_get_level(HW_DISPENSE_SW_B) == 0) {
                vTaskDelay(pdMS_TO_TICKS(10)); // Yield to CPU
                ESP_LOGE(TAG, "2. Wait for the switch to be RELEASED (High)");
            }

            // 3. NOW we have completed one full physical rotation pulse
            rotations++;
        }

        pin_set_level(HW_DISPENSE_M_B, OFF);

        // third dispenser
        pin_set_level(HW_DISPENSE_M_C, ON);

        rotations = 0;
        while (rotations < RICE_ROTATIONS)
        {
            ESP_LOGE(TAG, "inside third dispense rotation count");
            // 1. Wait for the switch to be PRESSED (Low)
            while(pin_get_level(HW_DISPENSE_SW_C) == 1) {
                vTaskDelay(pdMS_TO_TICKS(10)); // Yield to CPU
                ESP_LOGE(TAG, "1. Wait for the switch to be PRESSED (Low)");
            }

            // 2. Wait for the switch to be RELEASED (High)
            while(pin_get_level(HW_DISPENSE_SW_C) == 0) {
                vTaskDelay(pdMS_TO_TICKS(10)); // Yield to CPU
                ESP_LOGE(TAG, "2. Wait for the switch to be RELEASED (High)");
            }

            // 3. NOW we have completed one full physical rotation pulse
            rotations++;
        }

        pin_set_level(HW_DISPENSE_M_C, OFF);


        // turn on the water dispenser
        pin_set_level(HW_WATER_PUMP, ON);
        vTaskDelay(WATER_DISPENSE_TIME / portTICK_PERIOD_MS);
        pin_set_level(HW_WATER_PUMP, OFF);


        // turn on the cooker
        pin_set_level(HW_SOLENOID, ON);
        vTaskDelay(ON_SWITCH_TIME / portTICK_PERIOD_MS);
        pin_set_level(HW_SOLENOID, OFF);

        // check to see if demo is done runnning (using counts from inputs in final product)
        *START_FINISH = true;
    }
}
