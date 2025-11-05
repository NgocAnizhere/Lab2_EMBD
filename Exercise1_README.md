# Exercise 1 - UART Ring Buffer Implementation

## Objective
Implement a ring buffer to store UART received data in the interrupt handler, then process the data in the main loop.

## Implementation Details

### 1. Ring Buffer Structure (uart.h)
- **Buffer Size**: 256 bytes (configurable via `RING_BUFFER_SIZE`)
- **Structure**: Contains buffer array, head/tail pointers, and count
- **Flag**: `uart_data_ready_flag` to signal data availability

### 2. Ring Buffer Functions (uart.c)

#### `ring_buffer_init()`
Initializes the ring buffer by setting head, tail, and count to 0.

#### `ring_buffer_put()`
- Adds data to the buffer at the head position
- Increments head pointer (circular)
- Returns 1 on success, 0 if buffer is full

#### `ring_buffer_get()`
- Retrieves data from the buffer at the tail position
- Increments tail pointer (circular)
- Returns 1 on success, 0 if buffer is empty

#### `ring_buffer_is_empty()` / `ring_buffer_is_full()`
Check buffer status

#### `ring_buffer_available()`
Returns the number of bytes available in the buffer

### 3. UART Interrupt Handler (uart.c)
The `HAL_UART_RxCpltCallback()` function:
1. Receives one byte of data
2. Stores it in the ring buffer using `ring_buffer_put()`
3. Sets `uart_data_ready_flag = 1` to notify main loop
4. Re-enables UART interrupt for next byte

### 4. Main Loop Processing (main.c)
The `uart_process_data()` function:
1. Checks if `uart_data_ready_flag` is set
2. Retrieves all available data from ring buffer using `ring_buffer_get()`
3. Echoes data back to the computer (can be modified for other processing)
4. Clears the flag after processing

## How It Works

```
UART Interrupt (ISR)           Main Loop (Non-ISR)
─────────────────             ────────────────────
Data arrives                  
    ↓                         
Store in ring buffer          
    ↓                         
Set flag = 1                  
    ↓                         
Continue...                   Check flag
                                  ↓
                              Flag == 1?
                                  ↓
                              Get data from buffer
                                  ↓
                              Process data (echo back)
                                  ↓
                              Clear flag
```

## Advantages of Ring Buffer Approach

1. **Non-blocking ISR**: The interrupt handler is fast and doesn't do complex processing
2. **Data Safety**: No data loss if multiple bytes arrive quickly
3. **Flexible Processing**: Main loop can process data at its own pace
4. **Buffer Overflow Protection**: Checks for full buffer before writing
5. **Separation of Concerns**: ISR only handles storage, main loop handles processing

## Testing

To test the implementation:
1. Connect the STM32 board to your computer via RS232
2. Open a serial terminal (Hercules Terminal, Serial Debug Assistant, etc.)
3. Configure: COM port, 9600 baud, 8 data bits, no parity, 1 stop bit
4. Type characters in the terminal
5. Characters should be echoed back (stored in buffer, then sent back)

## Customization

You can modify `uart_process_data()` in main.c to:
- Parse commands instead of echoing
- Process specific data formats
- Trigger actions based on received data
- Log data to other peripherals (LCD, SD card, etc.)

## Files Modified

1. **Core/Inc/uart.h**: Added ring buffer structure and function prototypes
2. **Core/Src/uart.c**: Implemented ring buffer functions and updated ISR
3. **Core/Src/main.c**: Added `uart_process_data()` function and called it in main loop
