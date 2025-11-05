# UART Lab - Complete Exercises 1, 2, and 3

## Overview
This project implements all three UART exercises with mode switching capability. Each exercise can be selected using button presses on the kit.

## Button Mapping

| Button | Function |
|--------|----------|
| **Button 0** | Switch to Exercise 1 mode |
| **Button 1** | Switch to Exercise 2 mode |
| **Button 2** | Switch to Exercise 3 mode |
| **Button 3** | Start time update (Exercise 2 & 3) |
| **Button E (12)** | Send current time to PC |

---

## Exercise 1: Ring Buffer Echo

### Description
Simple UART echo using ring buffer for data storage.

### Features
- Receives data via UART interrupt
- Stores data in 256-byte ring buffer
- Processes data in main loop (non-ISR context)
- Echoes received characters back to computer

### How to Use
1. Press **Button 0** to switch to Exercise 1 mode
2. Open serial terminal (Hercules, Serial Debug Assistant)
3. Configure: Your COM port, 9600 baud, 8-N-1
4. Type characters in the terminal
5. Characters will be echoed back

### LCD Display
```
Mode: Exercise 1
```

---

## Exercise 2: Time Update via RS232

### Description
Allows updating the DS3231 RTC time through RS232 communication with sequential prompts.

### Features
- State machine for time update process
- Sequential input: Hours → Minutes → Seconds
- Input validation (Hours: 0-23, Minutes/Seconds: 0-59)
- Saves to DS3231 after all values entered
- LCD shows update progress

### How to Use
1. Press **Button 1** to switch to Exercise 2 mode
2. Press **Button 3** to start time update
3. Terminal will prompt: `Hours: `
4. Enter hours (0-23) and press Enter
5. Terminal will prompt: `Minutes: `
6. Enter minutes (0-59) and press Enter
7. Terminal will prompt: `Seconds: `
8. Enter seconds (0-59) and press Enter
9. Time will be saved to DS3231

### Example Session
```
=== Exercise 2 Mode ===
Time update via RS232

--- Starting Time Update ---
Hours: 14
Minutes: 30
Seconds: 45

Time updated successfully!
```

### LCD Display
```
Mode: Exercise 2
Updating hours...    (changes to minutes, then seconds)
```

### Error Handling
- Invalid input: Re-prompts for the same value
- Valid ranges:
  - Hours: 0-23
  - Minutes: 0-59
  - Seconds: 0-59

---

## Exercise 3: Time Update with Timeout and Retry

### Description
Enhanced version of Exercise 2 with automatic timeout detection, retry mechanism, and robust error handling.

### Features
- 10-second timeout for each input
- Automatic retry on timeout (up to 3 attempts)
- Validation with retry limit (3 invalid attempts)
- LCD shows retry count
- Returns to normal mode after errors

### How to Use
1. Press **Button 2** to switch to Exercise 3 mode
2. Press **Button 3** to start time update
3. Follow prompts (same as Exercise 2)
4. System waits maximum 10 seconds for each input
5. If no response: Automatically retries (up to 3 times)
6. If invalid data: Re-prompts (up to 3 times)

### Example Session with Timeout
```
=== Exercise 3 Mode ===
Time update with timeout and retry

--- Starting Time Update ---
Hours: 
[10 seconds pass with no input]
Timeout! Retrying...
Hours: 14
Minutes: 30
Seconds: 
[10 seconds pass with no input]
Timeout! Retrying...
Seconds: 45

Time updated successfully!
```

### Example Session with Invalid Input
```
Hours: 25
Invalid hours! Hours: 14
Minutes: 65
Invalid minutes! Minutes: 30
Seconds: 45

Time updated successfully!
```

### Example Session with Maximum Retries
```
Hours: 
[10 seconds - no input]
Timeout! Retrying...
Hours: 
[10 seconds - no input]
Timeout! Retrying...
Hours: 
[10 seconds - no input]
ERROR: No response after 3 retries!
Returning to normal mode...
```

### LCD Display
```
Mode: Exercise 3
Updating hours...
Retry: 1             (shows if retry occurred)
```

### Error Conditions

| Error Type | Action | Max Retries |
|------------|--------|-------------|
| **Timeout (10s)** | Auto-retry same prompt | 3 |
| **Invalid value** | Re-prompt with error message | 3 |
| **Max retries exceeded** | Display error, return to idle | N/A |

### State Machine

```
UPDATE_IDLE
    ↓ (Button 3 pressed)
UPDATE_REQUEST_HOURS
    ↓
UPDATE_WAIT_HOURS
    ↓ (Valid input or 10s timeout)
UPDATE_REQUEST_MINUTES
    ↓
UPDATE_WAIT_MINUTES
    ↓ (Valid input or 10s timeout)
UPDATE_REQUEST_SECONDS
    ↓
UPDATE_WAIT_SECONDS
    ↓ (Valid input)
UPDATE_COMPLETE → Save to DS3231
    ↓
UPDATE_IDLE

(If errors occur)
UPDATE_ERROR → Display error → UPDATE_IDLE
```

---

## Implementation Details

### File Structure

**Modified Files:**
- `Core/Inc/uart.h` - Ring buffer, state machine, function prototypes
- `Core/Src/uart.c` - Ring buffer implementation, exc1(), exc2(), exc3()
- `Core/Src/main.c` - Mode switching, LCD display, button handling

### Key Functions

#### uart.c
```c
void exc1()                    // Exercise 1: Simple echo
void exc2()                    // Exercise 2: Time update
void exc3()                    // Exercise 3: Time update with timeout/retry
uint8_t parse_number()         // Parse string to number
uint8_t validate_time_value()  // Validate time ranges
void reset_update_state()      // Reset state machine
```

#### main.c
```c
void uart_process_data()       // Routes to appropriate exercise
void handle_mode_switch()      // Button-based mode selection
void display_current_mode()    // LCD status display
```

### Global Variables

```c
ExerciseMode_t current_exercise_mode;  // Current exercise (1, 2, or 3)
UpdateState_t update_state;            // Time update state machine
uint8_t temp_hours, temp_min, temp_sec; // Temporary time storage
uint8_t request_retry_count;           // Retry counter (Exercise 3)
uint16_t timeout_counter;              // Timeout counter (Exercise 3)
```

---

## Timing Configuration

- **Main loop period**: 50ms (flag_timer2)
- **Timeout period**: 10 seconds (200 × 50ms)
- **LCD update period**: 2 seconds (40 × 50ms)

---

## Testing Checklist

### Exercise 1
- [ ] Characters echo correctly
- [ ] Multiple rapid characters handled
- [ ] Mode displayed on LCD

### Exercise 2
- [ ] Hours prompt appears
- [ ] Valid hours accepted (0-23)
- [ ] Invalid hours rejected
- [ ] Minutes and seconds work similarly
- [ ] Time saved to DS3231 correctly
- [ ] LCD shows update progress

### Exercise 3
- [ ] 10-second timeout triggers retry
- [ ] Maximum 3 retries enforced
- [ ] Invalid data triggers retry
- [ ] Retry count shown on LCD
- [ ] Error state returns to idle
- [ ] Successfully updates time with valid input

---

## Troubleshooting

### Problem: No echo in Exercise 1
**Solution:** Check COM port, baud rate (9600), and RS232 cable connection

### Problem: Terminal not showing prompts
**Solution:** 
- Verify Button 3 pressed to start update
- Check update_state is not stuck
- Reset board and try again

### Problem: Timeout always triggers
**Solution:**
- Ensure you press Enter after typing number
- Check terminal line ending settings (CR or LF)
- Verify data is being received in ring buffer

### Problem: Invalid input always shown
**Solution:**
- Type only numbers (0-9)
- Check hour range (0-23), minute/second range (0-59)
- Ensure no extra characters

---

## Serial Terminal Settings

### Hercules Terminal
```
Name: COM# (your port)
Baud: 9600
Data bits: 8
Parity: None
Stop bits: 1
Flow control: None
```

### Serial Debug Assistant
```
Port: COM# (your port)
Baud Rate: 9600
Data Bits: 8
Parity: None
Stop Bits: 1
```

---

## Advanced Customization

### Change Timeout Period
In `uart.c`, modify the timeout check in `exc3()`:
```c
// Current: 10 seconds (200 × 50ms)
if(timeout_counter >= 200)

// Change to 5 seconds
if(timeout_counter >= 100)
```

### Change Maximum Retries
In `uart.c`, modify the retry check:
```c
// Current: 3 retries
if(request_retry_count >= 3)

// Change to 5 retries
if(request_retry_count >= 5)
```

### Add More Commands
Extend `exc1()` to parse commands:
```c
void exc1(){
    if(uart_data_ready_flag){
        uint8_t received_data;
        while(ring_buffer_get(&uart_ring_buffer, &received_data)){
            if(received_data == 'T'){
                // Send time
                uart_Rs232SendNum(ds3231_hours);
                uart_Rs232SendString(":");
                uart_Rs232SendNum(ds3231_min);
                uart_Rs232SendString("\n");
            } else {
                HAL_UART_Transmit(&huart1, &received_data, 1, 10);
            }
        }
        uart_data_ready_flag = 0;
    }
}
```

---

## Code Architecture Diagram

```
ISR (UART Interrupt)
    ↓
Ring Buffer (Store byte)
    ↓
Set Flag
    ↓
Main Loop
    ↓
Check Mode (Button 0/1/2)
    ↓
├─ Exercise 1: exc1()
│   └─ Echo data
│
├─ Exercise 2: exc2()
│   ├─ State machine
│   ├─ Parse input
│   ├─ Validate data
│   └─ Save to DS3231
│
└─ Exercise 3: exc3()
    ├─ Timeout monitoring
    ├─ Retry logic
    ├─ State machine
    ├─ Parse input
    ├─ Validate data
    └─ Save to DS3231
```

---

## Conclusion

This complete implementation demonstrates:
✅ Interrupt-driven UART with ring buffer
✅ State machine design for complex workflows
✅ Timeout and retry mechanisms
✅ Input validation and error handling
✅ Multi-mode operation with button control
✅ LCD feedback for user interaction
✅ Robust embedded system design

All three exercises are fully functional and can be switched dynamically at runtime!
