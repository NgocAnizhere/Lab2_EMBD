# Quick Start Guide - UART Lab Exercises

## Hardware Setup
1. Connect STM32 board to PC via RS232 cable
2. Power on the board
3. Open Device Manager to find COM port number
4. Open serial terminal (Hercules Terminal or Serial Debug Assistant)

## Terminal Configuration
```
COM Port: [Your COM#]
Baud Rate: 9600
Data Bits: 8
Parity: None
Stop Bits: 1
```

## Quick Commands

### Switch Modes
- **Button 0** → Exercise 1 (Echo mode)
- **Button 1** → Exercise 2 (Time update)
- **Button 2** → Exercise 3 (Time update with timeout)
- **Button 3** → Start time update (Exercise 2 & 3)
- **Button E** → Send current time

### Exercise 1 - Simple Test
1. Press Button 0
2. Type: `Hello`
3. Expect: `Hello` (echoed back)

### Exercise 2 - Update Time
1. Press Button 1
2. Press Button 3
3. When prompted:
   - `Hours: ` → Type `14` → Press Enter
   - `Minutes: ` → Type `30` → Press Enter
   - `Seconds: ` → Type `45` → Press Enter
4. See: `Time updated successfully!`

### Exercise 3 - Update Time with Safety
1. Press Button 2
2. Press Button 3
3. Follow same steps as Exercise 2
4. System will:
   - Wait 10 seconds for input
   - Retry 3 times if no response
   - Validate your input
   - Show retry count on LCD

## Common Issues

| Issue | Solution |
|-------|----------|
| No echo | Check COM port and cable |
| Wrong echo | Verify baud rate = 9600 |
| No prompts | Press Button 3 to start |
| Timeout too fast | Normal - 10 seconds |
| Invalid input | Use numbers only, check range |

## Valid Input Ranges
- **Hours**: 0-23
- **Minutes**: 0-59
- **Seconds**: 0-59

## Status Messages

### Success
```
Time updated successfully!
```

### Errors
```
Invalid hours!           (Wrong range)
Invalid minutes!         (Wrong range)
Invalid seconds!         (Wrong range)
Timeout! Retrying...     (No input for 10s)
ERROR: No response after 3 retries!
Too many invalid attempts!
```

## LED Indicators
- **DEBUG LED** - Toggles every second (1Hz)
- Confirms system is running

## LCD Display Examples

### Exercise 1
```
┌─────────────────────┐
│ Mode: Exercise 1    │
└─────────────────────┘
```

### Exercise 2
```
┌─────────────────────┐
│ Mode: Exercise 2    │
│ Updating hours...   │
└─────────────────────┘
```

### Exercise 3 with Retry
```
┌─────────────────────┐
│ Mode: Exercise 3    │
│ Updating minutes... │
│ Retry: 1            │
└─────────────────────┘
```

## Typical Test Sequence

### Full Workflow Test
```
1. Power on → LED blinks
2. Press Button 0 → See "Exercise 1" on LCD
3. Type "Test" → See "Test" echo
4. Press Button 2 → See "Exercise 3" on LCD
5. Press Button 3 → See "Hours: " in terminal
6. Type "14" + Enter → See "Minutes: "
7. Type "30" + Enter → See "Seconds: "
8. Type "45" + Enter → See "Time updated successfully!"
9. Press Button E → See "14:30:45" in terminal
10. ✓ All working!
```

## Build and Flash

### Using STM32CubeIDE
1. Build Project (Ctrl+B)
2. Run (F11) or Debug (F11)

### Using Command Line
```powershell
cd c:\Users\admin\Desktop\Lab_EMD\Bai3_Lcd_button
make clean
make all
st-flash write Debug\Bai5_UART.bin 0x8000000
```

## Tips
- Always press Enter after typing numbers
- Watch LCD for visual feedback
- Terminal shows all communication
- Test timeout by waiting 10+ seconds
- Test retry by entering invalid values
- Use Button E to verify time saved correctly

## Need Help?
1. Check serial terminal settings
2. Verify COM port in Device Manager
3. Check RS232 cable connection
4. Reset board (press RESET button)
5. Re-flash firmware if needed

---
**Happy Testing!** 🚀
