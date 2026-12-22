/*
 * adc1115.h
 *
 *  Created on: Apr 2, 2019
 *      Author: Phil Brooks
 */

#include <stdio.h>
#include <sys/types.h> 
#include <sys/stat.h>  
#include <sys/ioctl.h>  
#include <fcntl.h>     
#include <unistd.h>    
#include <stdlib.h>    
#include <inttypes.h>  
#include <linux/i2c-dev.h> 

#ifndef ADC1115_H_
#define ADC1115_H_

#define GAIN_2048  1
#define GAIN_4096  2
#define GAIN_6192  3

#define SINGLE_SHOT 0x80
#define AN0         0x40
#define AN1         0x50
#define AN2         0x60
#define AN3         0x70

#define GAIN_6144   0x0
#define GAIN_4096   0x1
#define GAIN_2048   0x2
#define GAIN_1024   0x3

class adc1115 {
public:

    int init(int nAddress);

    int configure(int nGain, int nChannel);
    float convert(int16_t nVal);
    int readSingle(int nChannel, int16_t *nAdcVal);
protected:

private:

    int m_fd;
    int m_nGain;
    int m_ads_address;
    

};

#endif /* ADC1115_H_ */
