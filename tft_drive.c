#include "tft_drive.h"
#define TFT_CHUNK_HEIGHT 40


/* Pin connections:
   CS     - PA4
   RESET  - PA0
   DC     - PA1
   LED    - PA2 (backlight)
   MOSI   - PA7
   SCK    - PA5
*/

// give them initial values
volatile unsigned short LCD_WIDTH  = 240;
volatile unsigned short LCD_HEIGHT = 320;
unsigned short line_buffer[240 * 10];

void ILI9341_Reset(void)
{
    W_GP(PA, 0, 0);           // RESET LOW
    DelayMs(10);
    W_GP(PA, 4, 0);           // CS LOW
    DelayMs(10);
    W_GP(PA, 0, 1);           // RESET HIGH
    DelayMs(120);
    W_GP(PA, 4, 1);           // CS HIGH
}

void ILI9341_Enable(void)
{
    W_GP(PA, 0, 1);
}

void ILI9341_Init(void)
{
		// THIS FIXES THE SPI MODE (Mode 0 required by ILI9341)
		systick_init();
    spi_init(1);
		SPI1->CR1 &= ~0x01;        	// clear CPHA bit now SPI Mode 0
		// SPI Speed Fix (18MHz)
    SPI1->CR1 &= ~(0x38);
   // SPI1->CR1 |= (1 << 3);
    init_GP(PA,0,OUT50,O_GP_PP);   // RESET
    init_GP(PA,1,OUT50,O_GP_PP);   // DC
    init_GP(PA,2,OUT50,O_GP_PP);   // Backlight

    W_GP(PA,2,1);                  // Backlight ON else nothing visible

    ILI9341_Enable(); // so that no reset
    ILI9341_Reset(); //reset wait and then reset = 1

    // === INIT SEQUENCE ===
    ILI9341_WriteCommand(0x01); DelayMs(10);  //software reset after this we need to give some delay

		//this is the power control A regsier 
    ILI9341_WriteCommand(0xCB); ILI9341_WriteData(0x39); ILI9341_WriteData(0x2C);
    ILI9341_WriteData(0x00); ILI9341_WriteData(0x34); ILI9341_WriteData(0x02);
		
		//power control B
    ILI9341_WriteCommand(0xCF); ILI9341_WriteData(0x00); ILI9341_WriteData(0xC1);
    ILI9341_WriteData(0x30);
		 
		//driver timing control A
    ILI9341_WriteCommand(0xE8); ILI9341_WriteData(0x85); ILI9341_WriteData(0x00);
    ILI9341_WriteData(0x78);
		
		//driver timing control B
    ILI9341_WriteCommand(0xEA); ILI9341_WriteData(0x00); ILI9341_WriteData(0x00);
		
		//power on control sequence
    ILI9341_WriteCommand(0xED); ILI9341_WriteData(0x64); ILI9341_WriteData(0x03);
    ILI9341_WriteData(0x12); ILI9341_WriteData(0x81);
		
		//pump ration control
    ILI9341_WriteCommand(0xF7); ILI9341_WriteData(0x20);
		
		//power control 1
    ILI9341_WriteCommand(0xC0); ILI9341_WriteData(0x23);
    ILI9341_WriteCommand(0xC1); ILI9341_WriteData(0x10);
		
		//VCOM
    ILI9341_WriteCommand(0xC5); ILI9341_WriteData(0x3E); ILI9341_WriteData(0x28);
    ILI9341_WriteCommand(0xC7); ILI9341_WriteData(0x86);
		
		//memory access control
    ILI9341_WriteCommand(0x36); ILI9341_WriteData(0x48);
    ILI9341_WriteCommand(0x3A); ILI9341_WriteData(0x55);
		
		//frame rate control
    ILI9341_WriteCommand(0xB1); ILI9341_WriteData(0x00); ILI9341_WriteData(0x18);
		
		//display function control
    ILI9341_WriteCommand(0xB6); ILI9341_WriteData(0x08); ILI9341_WriteData(0x82);
    ILI9341_WriteData(0x27);
		
		//enable 3 gamma control
    ILI9341_WriteCommand(0xF2); ILI9341_WriteData(0x00);
    ILI9341_WriteCommand(0x26); ILI9341_WriteData(0x01);
		
		//positive gamma correction
    ILI9341_WriteCommand(0xE0);
    ILI9341_WriteData(0x0F); ILI9341_WriteData(0x31); ILI9341_WriteData(0x2B);
    ILI9341_WriteData(0x0C); ILI9341_WriteData(0x0E); ILI9341_WriteData(0x08);
    ILI9341_WriteData(0x4E); ILI9341_WriteData(0xF1); ILI9341_WriteData(0x37);
    ILI9341_WriteData(0x07); ILI9341_WriteData(0x10); ILI9341_WriteData(0x03);
    ILI9341_WriteData(0x0E); ILI9341_WriteData(0x09); ILI9341_WriteData(0x00);
		
		//negative gamma correction
    ILI9341_WriteCommand(0xE1);
    ILI9341_WriteData(0x00); ILI9341_WriteData(0x0E); ILI9341_WriteData(0x14);
    ILI9341_WriteData(0x03); ILI9341_WriteData(0x11); ILI9341_WriteData(0x07);
    ILI9341_WriteData(0x31); ILI9341_WriteData(0xC1); ILI9341_WriteData(0x48);
    ILI9341_WriteData(0x08); ILI9341_WriteData(0x0F); ILI9341_WriteData(0x0C);
    ILI9341_WriteData(0x31); ILI9341_WriteData(0x36); ILI9341_WriteData(0x0F);
		
		//sleep out mode
    ILI9341_WriteCommand(0x11); DelayMs(100); //we need to give delay so that all the regsiter value is properly set
    ILI9341_WriteCommand(0x29); //Display ON

    ILI9341_SetRotation(SCREEN_VERTICAL_1);
}

void ILI9341_WriteCommand(char cmd)
{
    W_GP(PA,1,0);        // DC = LOW
    spi_tx(1,cmd);       // spi_tx already toggles CS
}

void ILI9341_WriteData(char data)
{
    W_GP(PA,1,1);        // DC = HIGH
    spi_tx(1,data);      // spi_tx already toggles CS
}

void ILI9341_SetRotation(char rotation)
{
    ILI9341_WriteCommand(0x36);
    DelayMs(1);

    switch(rotation)
    {
        case SCREEN_VERTICAL_1:
            ILI9341_WriteData(0x40|0x08);
            LCD_WIDTH = 240; LCD_HEIGHT = 320;
            break;
        case SCREEN_HORIZONTAL_1:
            ILI9341_WriteData(0x20|0x08);
            LCD_WIDTH = 320; LCD_HEIGHT = 240;
            break;
        case SCREEN_VERTICAL_2:
            ILI9341_WriteData(0x80|0x08);
            LCD_WIDTH = 240; LCD_HEIGHT = 320;
            break;
        case SCREEN_HORIZONTAL_2:
            ILI9341_WriteData(0x40|0x80|0x20|0x08);
            LCD_WIDTH = 320; LCD_HEIGHT = 240;
            break;
        default: break;
    }
}





//fillscreen with single color without DMA	
void ILI9341_FillScreen(unsigned short color)
{
    //ILI9341_SetAddress(0, 0, LCD_WIDTH-1, LCD_HEIGHT-1);
		set_pos(1,0,0);
		
    unsigned long total_pixels = (unsigned long)LCD_WIDTH * LCD_HEIGHT;

    for(unsigned long i = 0; i < total_pixels; i++)
    {
        ILI9341_DrawColor(color);
    }
}

void set_pos(char spi, unsigned short Xpos, unsigned short Ypos)
{
    W_GP(PA,1,0); //sending command
    spi_tx(spi, 0x2A);
    W_GP(PA,1,1); //sending data
    spi_tx(spi, (Xpos >> 8) & 0xFF); spi_tx(spi, Xpos & 0xFF);
    spi_tx(spi, (239 >> 8) & 0xFF); spi_tx(spi, 239 & 0xFF);

		W_GP(PA,1,0);
    spi_tx(spi, 0x2B);
    W_GP(PA,1,1);
    spi_tx(spi, (Ypos >> 8) & 0xFF); spi_tx(spi, Ypos & 0xFF);
    spi_tx(spi, (319 >> 8) & 0xFF); spi_tx(spi, 319 & 0xFF);
	
		W_GP(PA,1,0);
		spi_tx(spi,0x2C);
}


//squeezing this data into 16 bit format 
unsigned short set_color(char R,char G,char B)
{
	R = R/8;
	G = G/4;
	B = B/8;
	unsigned short color = (R << 11)|(G << 5)|B ;
	return color;
}

void tft_clean(char R,char G,char B)
{
	for(int i = 0;i<=(LCD_HEIGHT * LCD_WIDTH) ; i++)
	{
		ILI9341_FillScreen(set_color(R,G,B));
	}
}

//for setting the box
void set_box(char spi, unsigned short Xpos, unsigned short Ypos,unsigned short Xend, unsigned short Yend)
{
    W_GP(PA,1,0); //sending command
    spi_tx(spi, 0x2A);
    W_GP(PA,1,1); //sending data
    spi_tx(spi, (Xpos >> 8) & 0xFF); spi_tx(spi, Xpos & 0xFF);  // we are sending the column starting position
    spi_tx(spi, (Xend >> 8) & 0xFF); spi_tx(spi, Xend & 0xFF); //sending column ending position

		W_GP(PA,1,0);
    spi_tx(spi, 0x2B);
    W_GP(PA,1,1);
    spi_tx(spi, (Ypos >> 8) & 0xFF); spi_tx(spi, Ypos & 0xFF);
    spi_tx(spi, (Yend >> 8) & 0xFF); spi_tx(spi, Yend & 0xFF);
	
		W_GP(PA,1,0);
		spi_tx(spi,0x2C);
}

void ILI9341_WriteChar_Optimized(unsigned short x, unsigned short y, char c, unsigned short color, unsigned short bg_color) {
    uint8_t index = c - 32;

    // 1. Define the 5x8 bounding box
    set_box(1,x, y, x + 4, y + 7); 

    // 2. Stream the color data
    // Important: We loop through rows first, then columns, 
    // because most TFTs increment address horizontally then vertically.
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 5; col++) {
            // We use (1 << row) to check the vertical bits in column-based array and then if 1 is present we write the color
            if (ASCII[index][col] & (1 << row)) {
                ILI9341_DrawColor(color);    // Send 16-bit Foreground
            } else {
                ILI9341_DrawColor(bg_color); // Send 16-bit Background
            }
        }
    }
}



void ILI9341_WriteStr_Optimized(unsigned short x, unsigned short y, char str[], unsigned short color, unsigned short bg_color) {
	
	int i = 0;
	while(str[i])
	{
		uint8_t index = str[i] - 32;
		set_box(1,x, y, x + 4, y + 7); 
		for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 5; col++) {
            // Check the bit in your ASCII array
            // We use (1 << row) to check the vertical bits in your column-based array and then if 1 is present we write the color
            if (ASCII[index][col] & (1 << row)) {
                ILI9341_DrawColor(color);    // Send 16-bit Foreground
            } else {
                ILI9341_DrawColor(bg_color); // Send 16-bit Background
            }
        }
    }
		i++;
		x += 5;
		if(x > 238)
		{
			y += 8;
			x = 0;
			
		}
	}
    
}






void fillscreen_buffer_update(unsigned short screen_buffer[][240])
{
	int i,j;
		for(i=0;i<6;i++)
	{
		for(j=0;j<240;j++)
		{
			screen_buffer[i][j] = set_color(255,0,255);
		}
	}
	
}

void print_buffer_tft(unsigned short screen_buffer[][480])
{

	int i,j;
	W_GP(PA,1,1);
	for(i=0;i<6;i++)
	{
		for(j=0;j<240;j++)
		{
			spi_tx(1,screen_buffer[i][j] >> 8);
			spi_tx(1,screen_buffer[i][j] & 0xFF);
		}
	}
	W_GP(PA,1,0);
}



// here I am getting a problem that the screen have many pixels and it is much difficult for stm32 to store these pixels in the memory that is why I need to use DMA in order to transfer the bytes
void tft_dma_config(unsigned char screen_buffer_tft[35][480])
{
	RCC->AHBENR |= 1;
	SPI1->CR2 |= 2; // for enabling dma transfer for SPI1 register
	DMA1_Channel3->CPAR = (unsigned long)&SPI1->DR; //this is the address to which data should to be taken 
	DMA1_Channel3->CMAR = (unsigned long)screen_buffer_tft; //pointer from where data will be written
	DMA1_Channel3->CCR |= 0x3000; // setting high priority
	DMA1_Channel3->CCR |= 0x3090; //setting MINC PINC CIRC DIR and PSIZE
	
}

void Start_DMA_Transfer(int count) {
    DMA1_Channel3->CCR &= ~1; // Must disable to change CNDTR	
    DMA1_Channel3->CNDTR = count;      // Number of bytes to send
    DMA1_Channel3->CCR |= 1;  // GO!
}

void tft_fillscreen_dma(char R,char G,char B)
{
    // Fill 35 rows ONCE
    unsigned short color = set_color(R,G,B); //setting the color
    unsigned char hi = color >> 8; //higher byte
    unsigned char lo = color & 0xFF; //lower byte

		//updating the buffer 
    for(int r = 0; r < 35; r++) { 
        for(int c = 0; c < 480; c += 2) {
            screen_buffer_tft[r][c] = hi;
            screen_buffer_tft[r][c+1] = lo;
        }
    }

        // Now we only loop 8 times (320 / 35 = 9)
        for (int y = 0; y < 320; y += 35) {
      
            int remaining = 320 - y;
						int h = (remaining < 35) ? remaining : 35;
						
						set_box(1, 0, y, 239, y + h - 1);
						W_GP(PA, 1, 1);
						W_GP(PA, 4, 0);

            // Count is now 35 * 240 * 2 = 16800
            Start_DMA_Transfer(16800); 

            // Wait for DMA to complete the transactiong
            while( !(DMA1->ISR & (1 << 9)) ); //waiting till flag is 0
            DMA1->IFCR |= (1 << 9);  //clearing the TCIF flag
            while(SPI1->SR & (1 << 7));
            W_GP(PA, 4, 1); // CS High
        }

}


void tft_update_buffer_str(unsigned char buffer[35][480], char str[], uint16_t x_start, uint16_t y_start, uint16_t color, uint16_t bg)
{
    int i = 0;
    uint16_t cur_x = x_start;

    while (str[i]) // For every character in the string
    {
        uint8_t index = str[i] - 32;

        // Loop through the Font Matrix (8 rows high, 5 columns wide)
        for (int row = 0; row < 8; row++) 
        {
            // Calculate which row in our 35-row buffer we are hitting
            int target_row = y_start + row;

            // SAFETY: Don't write past the top or bottom of the 35-row buffer
            if (target_row < 0 || target_row >= 35) continue;

            for (int col = 0; col < 5; col++) 
            {
                // Calculate the byte position in the buffer (2 bytes per pixel)
                int target_col_byte = (cur_x + col) * 2;

                // SAFETY: Don't write past the 240-pixel width (480 bytes)
                if (target_col_byte < 0 || target_col_byte >= 479) continue;

                // Check the bit in the ASCII table
                if (ASCII[index][col] & (1 << row)) 
                {
                    buffer[target_row][target_col_byte] = color >> 8;
                    buffer[target_row][target_col_byte + 1] = color & 0xFF;
                } 
                else 
                {
                    buffer[target_row][target_col_byte] = bg >> 8;
                    buffer[target_row][target_col_byte + 1] = bg & 0xFF;
                }
            }
        }
        cur_x += 6; // Move to next character (5 width + 1 space)
        i++;
        
        // Wrap-around logic (optional)
        if (cur_x > 234) break; 
    }
}
void print_buffer_str(unsigned short x , unsigned short y,unsigned short xend, unsigned short yend)
{
	// 3. TELL HARDWARE where we are sending data (Top 35 rows)
        set_box(1, x, y, xend, yend);

        // 4. BLAST IT via DMA
        W_GP(PA, 1, 1); // DC Data mode
        W_GP(PA, 4, 0); // CS Active
        
        Start_DMA_Transfer(16800); // 35 * 240 * 2

        while(!(DMA1->ISR & (1 << 9))); // Wait for DMA to finish
        DMA1->IFCR |= (1 << 9);         // Clear flag
        
        while(SPI1->SR & SPI_SR_BSY);   // Wait for SPI hardware to finish
        W_GP(PA, 4, 1);                 // CS De-active
}



void ILI9341_DrawColor(unsigned short color)
{
    W_GP(PA, 1, 1);                // DC = High (Data mode)
    spi_tx(1, (color >> 8) & 0xFF); // Send High Byte
    spi_tx(1, color & 0xFF);        // Send Low Byte
}
