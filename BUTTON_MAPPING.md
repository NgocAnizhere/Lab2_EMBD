# Button Mapping - Corrected

## Button Configuration

| Button Number | Button Label | Function | Usage |
|---------------|--------------|----------|-------|
| **Button 0** | 0 | Mode Switch | Switch between VIEW_TIME → SET_TIME → SET_ALARM → VIEW_TIME |
| **Button 3** | ↑ (Up Arrow) | Increment | Increase parameter value (+1 per press, auto-increment when held > 2s) |
| **Button 12** | E | Save & Next | Save current parameter and move to next parameter |

## Detailed Button Functions

### Button 0 (Mode Switch)
- **When in VIEW_TIME mode**: Switch to SET_TIME mode
- **When in SET_TIME mode**: Switch to SET_ALARM mode  
- **When in SET_ALARM mode**: Switch back to VIEW_TIME mode and enable alarm

### Button 3 (Up Arrow - Increment)
- **Single Press**: Increment current parameter by 1
- **Hold > 2 seconds**: Auto-increment every 200ms
- **Wrap-around behavior**:
  - Hours: 23 → 0
  - Minutes/Seconds: 59 → 0
  - Day: 7 → 1 (1=Monday, 7=Sunday)
  - Date: 31 → 1
  - Month: 12 → 1
  - Year: 99 → 0

### Button 12 (E - Save & Next)
- **Immediate save**: Parameter is written to DS3231 (for SET_TIME) or stored in alarm variables (for SET_ALARM)
- **Move to next parameter**: Automatically advance to the next parameter in sequence
- **In SET_TIME mode sequence**: 
  - HOUR → MIN → SEC → DAY → DATE → MONTH → YEAR → (loop back to HOUR)
- **In SET_ALARM mode sequence**: 
  - HOUR → MIN → SEC → (loop back to HOUR)

## Code Implementation

```c
// Button detection functions
uint8_t isButtonMode() {
    return (button_count[0] == 1); // Button 0 for mode switching
}

uint8_t isButtonUp() {
    return (button_count[3] == 1 || (button_count[3] > 40 && button_count[3] % 4 == 0)); 
    // Button 3 (up arrow) - single press or auto-increment
}

uint8_t isButtonE() {
    return (button_count[12] == 1); // Button 12 (E) for save/next
}
```

## Save Behavior - IMPORTANT

When **Button E (12)** is pressed in SET_TIME or SET_ALARM mode:

1. **Current parameter is saved immediately**:
   - In SET_TIME: Written to DS3231 RTC chip via `ds3231_Write()`
   - In SET_ALARM: Stored in alarm variables (alarm_hours, alarm_min, alarm_sec)

2. **Cursor moves to next parameter**:
   - User can continue adjusting the next parameter
   - Process repeats until all parameters are set

This allows incremental saving - you don't need to complete all parameters before any are saved.

## Example Workflow

### Setting Time:
1. Press **Button 0** → Enter SET_TIME mode
2. Current parameter: HOUR (blinking)
3. Press **Button 3** multiple times → Hour increases (e.g., 10 → 11 → 12)
4. Press **Button 12 (E)** → Hour is saved to DS3231, move to MIN
5. Press **Button 3** → Minute increases
6. Press **Button 12 (E)** → Minute is saved, move to SEC
7. Continue for all parameters...

### Setting Alarm:
1. Press **Button 0** twice → Enter SET_ALARM mode
2. Current parameter: HOUR (blinking)
3. Press **Button 3** → Set alarm hour
4. Press **Button 12 (E)** → Save alarm hour, move to MIN
5. Press **Button 3** → Set alarm minute
6. Press **Button 12 (E)** → Save alarm minute, move to SEC
7. Press **Button 3** → Set alarm second
8. Press **Button 12 (E)** → Save alarm second
9. Press **Button 0** → Exit to VIEW_TIME, alarm is now active

## Visual Feedback

- **Blinking at 2Hz**: The parameter currently being edited blinks (250ms on, 250ms off)
- **Color coding**:
  - VIEW_TIME: Green text, "MODE: VIEW TIME"
  - SET_TIME: Cyan text, "MODE: SET TIME"
  - SET_ALARM: Magenta text, "MODE: SET ALARM"
- **Instructions displayed**: "UP:+1  E:Save&Next" shown on screen

## Summary

✓ **Button 0**: Mode switching (VIEW → SET TIME → SET ALARM → VIEW)  
✓ **Button 3 (↑)**: Increment parameter (+1 per press, auto when held)  
✓ **Button 12 (E)**: Save current parameter immediately AND move to next parameter  

The key correction: **E button (Button 12) now saves immediately** when pressed in SET_TIME or SET_ALARM mode, not just at the end of all parameters.
