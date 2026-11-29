/*===================================================*/
/* SMART LAB GUARDIAN - MAIN WORKING LOGIC           */
/* LPC2148 + RTC + LCD + KEYPAD + IR + LEDs + BUZZER */
/*===================================================*/

// Display current RTC time and date continuously

LCD DISPLAYS ==>
12:30:00        OPEN
12/12/2026


// Check whether RTC edit button is pressed

if(edit_flag)
{
    // Ask the user whether they want to edit TIME or DATE

    LCD DISPLAYS ==>
    1.TIME  2.DATE


    if(1.TIME)
    {
        // Ask which time parameter the user wants to edit

        LCD DISPLAYS ==>
        1.HR  2.MIN  3.SEC


        if(1.HR)
        {
            // Get new hour value from keypad

            LCD DISPLAYS ==>
            ENTER HOUR:

            // After entering the value, ask whether to edit again or save

            LCD DISPLAYS ==>
            1.EDIT  2.SAVE

            if(1.EDIT)
            {
                // Return to the main TIME/DATE selection menu
                // Previously entered values should be retained
            }

            else if(2.SAVE)
            {
                // Save the updated hour and other modified values
                // into RTC

                LCD DISPLAYS ==>
                RTC UPDATED
            }
        }


        else if(2.MIN)
        {
            // Get new minute value from keypad

            LCD DISPLAYS ==>
            ENTER MINUTE:

            LCD DISPLAYS ==>
            1.EDIT  2.SAVE

            if(1.EDIT)
            {
                // Return to TIME/DATE selection menu
            }

            else if(2.SAVE)
            {
                // Update RTC with modified values

                LCD DISPLAYS ==>
                RTC UPDATED
            }
        }


        else if(3.SEC)
        {
            // Get new second value from keypad

            LCD DISPLAYS ==>
            ENTER SECOND:

            LCD DISPLAYS ==>
            1.EDIT  2.SAVE

            if(1.EDIT)
            {
                // Return to TIME/DATE selection menu
            }

            else if(2.SAVE)
            {
                // Update RTC with modified values

                LCD DISPLAYS ==>
                RTC UPDATED
            }
        }
    }


    else if(2.DATE)
    {
        // Ask which date parameter the user wants to edit

        LCD DISPLAYS ==>
        1.DAY  2.MTH  3.YR


        if(1.DAY)
        {
            // Get new day value from keypad

            LCD DISPLAYS ==>
            ENTER DAY:

            LCD DISPLAYS ==>
            1.EDIT  2.SAVE

            if(1.EDIT)
            {
                // Return to TIME/DATE selection menu
            }

            else if(2.SAVE)
            {
                // Update RTC with modified values

                LCD DISPLAYS ==>
                RTC UPDATED
            }
        }


        else if(2.MTH)
        {
            // Get new month value from keypad

            LCD DISPLAYS ==>
            ENTER MONTH:

            LCD DISPLAYS ==>
            1.EDIT  2.SAVE

            if(1.EDIT)
            {
                // Return to TIME/DATE selection menu
            }

            else if(2.SAVE)
            {
                // Update RTC with modified values

                LCD DISPLAYS ==>
                RTC UPDATED
            }
        }


        else if(3.YR)
        {
            // Get new year value from keypad

            LCD DISPLAYS ==>
            ENTER YEAR:

            LCD DISPLAYS ==>
            1.EDIT  2.SAVE

            if(1.EDIT)
            {
                // Return to TIME/DATE selection menu
            }

            else if(2.SAVE)
            {
                // Update RTC with modified values

                LCD DISPLAYS ==>
                RTC UPDATED
            }
        }
    }

    // After saving, clear edit flag and return to normal operation
}


// ==========================================
// EMERGENCY MODE
// ==========================================

else if(emergency_flag)
{
    // Emergency has higher priority than normal device control
    // Turn OFF all devices and activate buzzer alert

    LED1(DEV1) ==> OFF;
    LED2(DEV2) ==> OFF;

    BUZZER ==> ON;

    LCD DISPLAYS ==>
    EMERGENCY!
    ALL DEVICES OFF

    // Continue emergency mode until reset/clear condition
}


// ==========================================
// IR REMOTE CONTROL MODE
// ==========================================

else if(IR_SIGNAL_RECEIVED)
{
    // Decode the received IR signal
    // Execute the operation according to the remote button

    if(IR_BUTTON == 1)
    {
        // Turn ON Device 1

        LED1(DEV1) ==> ON;
    }

    else if(IR_BUTTON == 2)
    {
        // Turn OFF Device 1

        LED1(DEV1) ==> OFF;
    }

    else if(IR_BUTTON == 3)
    {
        // Turn ON Device 2

        LED2(DEV2) ==> ON;
    }

    else if(IR_BUTTON == 4)
    {
        // Turn OFF Device 2

        LED2(DEV2) ==> OFF;
    }

    else if(IR_BUTTON == 5)
    {
        // Turn ON both devices

        LED1(DEV1) ==> ON;
        LED2(DEV2) ==> ON;
    }

    else if(IR_BUTTON == 6)
    {
        // Turn OFF both devices

        LED1(DEV1) ==> OFF;
        LED2(DEV2) ==> OFF;
    }
}


// ==========================================
// NORMAL OPERATION
// ==========================================

else
{
    // Read RTC continuously
    // Display updated time and date on LCD

    LCD DISPLAYS ==>
    12:30:00        OPEN
    12/12/2026;
}