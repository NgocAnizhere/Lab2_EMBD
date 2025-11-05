# Exercise 1 - Complete Testing Guide

## What Exercise 1 Does

**Exercise 1** is a simple echo program that:
- Receives characters from your computer via RS232
- Stores them in a 256-byte ring buffer (using interrupts)
- Processes them in the main loop (non-interrupt context)
- Sends each character back to your computer
- You see each character echoed back in your terminal

**Think of it as:** A digital parrot that repeats everything you type!

---

## Hardware Setup

### 1. Connect the Board
```
STM32 Board ←→ RS232 Cable ←→ Computer USB/Serial
```

### 2. Check COM Port
- **Windows:** Press `Win + X` → Device Manager
- Expand "Ports (COM & LPT)"
- Note your COM port number (e.g., COM7, COM3)

![Device Manager Example]
```
Ports (COM & LPT)
  └─ USB Serial Port (COM7)  ← Your port number
```

---

## Software Setup

### Option 1: Hercules Terminal (Recommended)

1. **Download:** [Hercules Terminal](https://www.hw-group.com/software/hercules-setup-utility)
2. **Open** the program
3. **Go to** "Serial" tab
4. **Configure:**
   ```
   Name:         COM7        (your port)
   Baud:         9600
   Data bits:    8
   Parity:       None
   Stop bits:    1
   Flow control: None
   ```
5. **Click** "Open"
6. **Status should show:** "Port opened"

### Option 2: Serial Debug Assistant (Microsoft Store)

1. **Open** Microsoft Store
2. **Search:** "Serial Debug Assistant"
3. **Install** and open
4. **Configure:**
   ```
   Port:         COM7 (your port)
   Baud Rate:    9600
   Data Bits:    8
   Parity:       None
   Stop Bits:    1
   ```
5. **Click** "Open Port"

### Option 3: PuTTY

1. **Download:** [PuTTY](https://www.putty.org/)
2. **Select:** "Serial"
3. **Configure:**
   ```
   Serial line:  COM7
   Speed:        9600
   ```
4. **Click** "Open"

---

## Testing Procedure

### Step 1: Flash the Firmware
```
1. Build the project in STM32CubeIDE
2. Flash to board (F11 or Debug button)
3. Wait for flashing to complete
```

### Step 2: Switch to Exercise 1 Mode
```
1. On your kit, press Button 0
2. LCD should display: "Mode: Exercise 1"
3. Terminal should show: "=== Exercise 1 Mode ==="
                        "Simple echo with ring buffer"
```

### Step 3: Basic Echo Test
```
Type in terminal:    H
Expected output:     H

Type:                e
Expected:            e

Type:                l
Expected:            l

Type:                l
Expected:            l

Type:                o
Expected:            o

Result: You see "Hello" echoed back character by character
```

---

## Test Cases

### ✅ Test 1: Single Character Echo
**Action:** Type single character 'A'
**Expected:** See 'A' appear immediately
**Pass Criteria:** Character appears within 100ms

**Test in terminal:**
```
> A
A
```

---

### ✅ Test 2: Multiple Characters
**Action:** Type "Hello World"
**Expected:** See "Hello World" echoed back
**Pass Criteria:** All characters appear in correct order

**Test in terminal:**
```
> Hello World
Hello World
```

---

### ✅ Test 3: Numbers
**Action:** Type "123456789"
**Expected:** See "123456789" echoed back
**Pass Criteria:** All digits appear correctly

**Test in terminal:**
```
> 123456789
123456789
```

---

### ✅ Test 4: Special Characters
**Action:** Type "!@#$%^&*()"
**Expected:** See "!@#$%^&*()" echoed back
**Pass Criteria:** All special characters appear

**Test in terminal:**
```
> !@#$%^&*()
!@#$%^&*()
```

---

### ✅ Test 5: Fast Typing (Stress Test)
**Action:** Type very quickly: "The quick brown fox jumps"
**Expected:** All characters received and echoed
**Pass Criteria:** No characters lost, all appear in order

**Test in terminal:**
```
> The quick brown fox jumps
The quick brown fox jumps
```

**Note:** Ring buffer prevents data loss during rapid input!

---

### ✅ Test 6: Enter Key
**Action:** Type "Test" then press Enter
**Expected:** See "Test" + newline
**Pass Criteria:** Cursor moves to next line after Enter

**Test in terminal:**
```
> Test
Test
> (cursor on new line)
```

---

### ✅ Test 7: Long Text
**Action:** Copy/paste a long sentence
**Example:** "The ring buffer implementation allows for efficient UART communication"
**Expected:** All characters echoed back
**Pass Criteria:** Complete sentence appears, no truncation

**Test in terminal:**
```
> The ring buffer implementation allows for efficient UART communication
The ring buffer implementation allows for efficient UART communication
```

---

### ✅ Test 8: Continuous Echo
**Action:** Type continuously for 30 seconds
**Expected:** All characters continuously echoed
**Pass Criteria:** No delays, no freezing, system responsive

---

## Visual Indicators During Testing

### LCD Display
```
┌─────────────────────────┐
│ Mode: Exercise 1        │
│                         │
│                         │
└─────────────────────────┘
```

### LED Behavior
- **Debug LED** blinks every 1 second (shows system is running)

### Terminal Display
```
=== Exercise 1 Mode ===
Simple echo with ring buffer
[Your typed text appears here]
```

---

## Expected Behavior Summary

| You Type | What Happens | You See |
|----------|--------------|---------|
| **A** | Stored in buffer → Processed → Sent back | **A** |
| **Hello** | Each char buffered → All sent back | **Hello** |
| **123** | Numbers buffered → Echoed | **123** |
| **(Fast typing)** | All chars buffered → No loss | **(All chars)** |

---

## Common Issues & Solutions

### Problem 1: Nothing Echoed Back
**Symptoms:** You type but nothing appears
**Solutions:**
- ✓ Check COM port is correct
- ✓ Verify baud rate is 9600
- ✓ Ensure "Open Port" was clicked
- ✓ Check RS232 cable connection
- ✓ Press Button 0 to ensure Exercise 1 mode
- ✓ Reset board and try again

### Problem 2: Garbage Characters
**Symptoms:** Random symbols like: `�▓☺♦`
**Solutions:**
- ✓ Wrong baud rate! Set to exactly 9600
- ✓ Check data bits = 8
- ✓ Check parity = None
- ✓ Check stop bits = 1

### Problem 3: Delayed Echo
**Symptoms:** Characters appear 1-2 seconds late
**Solutions:**
- ✓ Normal! Main loop processes every 50ms
- ✓ Should still be < 100ms delay
- ✓ Check timer2 is running (50ms period)

### Problem 4: Some Characters Missing
**Symptoms:** "Hello" appears as "Helo" or "Hllo"
**Solutions:**
- ✓ Check ring buffer size (should be 256)
- ✓ Verify interrupt is enabled
- ✓ Check `HAL_UART_Receive_IT()` is called
- ✓ Slow down typing speed

### Problem 5: Port Already in Use
**Symptoms:** "Cannot open COM port" error
**Solutions:**
- ✓ Close other programs using serial port
- ✓ Close STM32CubeIDE debug console
- ✓ Restart computer if needed
- ✓ Try different terminal program

---

## Advanced Testing

### Test A: Buffer Capacity
**Action:** Copy/paste 300 characters at once
**Expected:** First 256 characters echoed, rest may be lost
**Purpose:** Tests buffer overflow handling

### Test B: Mode Switching
**Action:** 
1. Type "AAA" in Exercise 1
2. Press Button 1 (switch to Exercise 2)
3. Type "BBB"
4. Press Button 0 (back to Exercise 1)
5. Type "CCC"

**Expected:**
```
AAA
=== Exercise 2 Mode ===
BBB
=== Exercise 1 Mode ===
CCC
```

### Test C: Interrupt Stress Test
**Action:** Paste 100+ characters rapidly, multiple times
**Expected:** System remains stable, no crashes
**Purpose:** Verify interrupt handling is robust

---

## Performance Metrics

**Good Performance:**
- Echo delay: < 100ms
- No character loss: up to 50 chars/sec
- Buffer capacity: 256 bytes
- System responsive: LED still blinks

---

## Screenshot Examples

### Successful Test Session
```
=== Exercise 1 Mode ===
Simple echo with ring buffer
Hello World!
Hello World!
Testing 123
Testing 123
This is working perfectly!
This is working perfectly!
```

### What Success Looks Like
```
✓ Each line typed appears immediately below
✓ Characters match exactly
✓ No strange symbols
✓ System responds quickly
✓ LED blinks steadily
✓ LCD shows "Mode: Exercise 1"
```

---

## Quick Diagnostic Commands

Type these to verify system is working:

```
Command:    A
Expected:   A
Status:     ✓ Basic echo works

Command:    ABC123
Expected:   ABC123
Status:     ✓ Multi-char works

Command:    !@#
Expected:   !@#
Status:     ✓ Special chars work
```

---

## What's Happening Behind the Scenes

### When You Type 'A':

```
Timeline (milliseconds):

0ms    - You press 'A' key
1ms    - Character transmitted over RS232
2ms    - STM32 UART hardware receives byte
2ms    - UART interrupt triggers (ISR)
2.001ms- ISR stores 'A' in ring buffer[0]
2.002ms- ISR sets uart_data_ready_flag = 1
2.003ms- ISR re-enables interrupt
2.004ms- ISR exits

50ms   - Main loop iteration
50ms   - exc1() function called
50ms   - Checks flag = 1? YES
50ms   - Calls ring_buffer_get() → gets 'A'
50ms   - Calls HAL_UART_Transmit('A')
51ms   - 'A' transmitted back over RS232
52ms   - Your terminal receives 'A'
52ms   - You see 'A' on screen!

Total time: ~50ms from keypress to display
```

---

## Code Flow During Echo

```c
// When you type 'H'

1. UART Interrupt fires
   ↓
2. HAL_UART_RxCpltCallback() called
   ↓
3. ring_buffer_put(&uart_ring_buffer, 'H')
   ↓
4. uart_data_ready_flag = 1
   ↓
5. HAL_UART_Receive_IT() (re-enable interrupt)
   ↓
6. [Back to main loop]
   ↓
7. exc1() called (every 50ms)
   ↓
8. if(uart_data_ready_flag) → TRUE
   ↓
9. ring_buffer_get(&uart_ring_buffer, &data) → data = 'H'
   ↓
10. HAL_UART_Transmit(&huart1, 'H', 1, 10)
    ↓
11. You see 'H' in terminal!
```

---

## Comparison with Direct Echo

### Without Ring Buffer (Old Way):
```c
void HAL_UART_RxCpltCallback() {
    HAL_UART_Transmit(&huart1, &data, 1, 10);  // ❌ Slow, blocks ISR
}
```
**Problem:** ISR is blocked during transmit (slow!)

### With Ring Buffer (Exercise 1):
```c
void HAL_UART_RxCpltCallback() {
    ring_buffer_put(&buffer, data);  // ✓ Fast, non-blocking
}
```
**Advantage:** ISR completes in microseconds!

---

## Success Checklist

Before moving to Exercise 2, ensure:

- [ ] Can type single characters and see them echoed
- [ ] Can type words and see them echoed
- [ ] Can type numbers and special characters
- [ ] Fast typing doesn't lose characters
- [ ] LCD shows "Mode: Exercise 1"
- [ ] Debug LED blinks steadily
- [ ] Terminal shows mode switch message
- [ ] No garbage characters appear
- [ ] System responds within 100ms
- [ ] Can switch to other modes and back

---

## Next Steps

Once Exercise 1 works perfectly:

1. **Test Exercise 2:** Press Button 1
2. **Try time update:** Press Button 3
3. **Test Exercise 3:** Press Button 2

---

## Summary

**Exercise 1 is the foundation!** It proves:
- ✓ UART communication works
- ✓ Ring buffer stores data correctly
- ✓ Interrupts are working
- ✓ Main loop processes data
- ✓ System is stable

**If Exercise 1 works → Everything else will work!**

---

**Happy Testing!** 🎉
