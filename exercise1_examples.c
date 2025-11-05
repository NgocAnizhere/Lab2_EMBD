/*
 * Example usage and test code for Exercise 1
 * This demonstrates how the ring buffer works
 */

// Example: Advanced data processing in uart_process_data()
void uart_process_data_advanced(){
    static uint8_t command_buffer[32];
    static uint8_t cmd_index = 0;
    
    if(uart_data_ready_flag){
        uint8_t received_data;
        
        // Process all available data in the buffer
        while(ring_buffer_get(&uart_ring_buffer, &received_data)){
            
            // Example 1: Simple echo
            HAL_UART_Transmit(&huart1, &received_data, 1, 10);
            
            // Example 2: Command parsing (commands end with '\n')
            if(received_data == '\n' || received_data == '\r'){
                command_buffer[cmd_index] = '\0';
                
                // Process command
                if(strcmp((char*)command_buffer, "TIME") == 0){
                    // Send current time
                    uart_Rs232SendNum(ds3231_hours);
                    uart_Rs232SendString(":");
                    uart_Rs232SendNum(ds3231_min);
                    uart_Rs232SendString(":");
                    uart_Rs232SendNum(ds3231_sec);
                    uart_Rs232SendString("\n");
                }
                else if(strcmp((char*)command_buffer, "HELP") == 0){
                    uart_Rs232SendString("Available commands:\n");
                    uart_Rs232SendString("TIME - Show current time\n");
                    uart_Rs232SendString("HELP - Show this help\n");
                }
                
                cmd_index = 0; // Reset buffer
            }
            else if(cmd_index < 31){
                command_buffer[cmd_index++] = received_data;
            }
            
            // Example 3: Count specific characters
            static uint16_t char_count_a = 0;
            if(received_data == 'a' || received_data == 'A'){
                char_count_a++;
                uart_Rs232SendString("\nCount of 'A': ");
                uart_Rs232SendNum(char_count_a);
                uart_Rs232SendString("\n");
            }
        }
        
        // Clear the flag after processing all data
        uart_data_ready_flag = 0;
    }
}

// Example: Checking buffer status
void check_buffer_status(){
    uint16_t available = ring_buffer_available(&uart_ring_buffer);
    
    if(available > 0){
        uart_Rs232SendString("Buffer has ");
        uart_Rs232SendNum(available);
        uart_Rs232SendString(" bytes\n");
    }
    
    if(ring_buffer_is_full(&uart_ring_buffer)){
        uart_Rs232SendString("WARNING: Buffer is full!\n");
    }
}
