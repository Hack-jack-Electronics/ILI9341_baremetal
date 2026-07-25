// setting up the SPI initializations and functions 

// pins for SPI1 
/*
A4 - SPI1-SS
A5 - SPI1-SCK
A6 - SPI1-MISO
A7 - SPI1-MOSI
*/

//pins for SPI2
/*
B12 - SPI1-SS
B13 - SPI1-SCK
B14 - SPI1-MISO
B15 - SPI1-MOSI
*/

void spi_init(unsigned short spi);
void spi_tx(unsigned short spi,char a);
void spi_msg(unsigned short spi,char str[]);

