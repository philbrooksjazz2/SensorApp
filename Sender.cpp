/*
 * Sender.cpp
 *
 *  Created on: Apr 2, 2019
 *      Author: Phil Brooks
 */

#include "Sender.h"
#include "../../lib/UDPSSocket.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sstream>
#include <chrono>
#include <random>
#include <functional>
#include <BME280.h>


Sender::Sender() : m_pSensorThread(NULL), m_pListener(NULL) {}

Sender::~Sender() {}

void Sender::init(std::string ip, int server_port, int client_port)
{
    m_pSender = new UDPSSocket();
    m_pSender->createMe(client_port, ip, 0, 200, 0, 1);
    m_pDepthThread = new std::thread(&Sender::depthProcess, this );

    m_bIsRecording =  false;
}

void Sender::startRec()
{
    struct tm curTime;
    time_t tm1;

    tm1 = time(NULL);
    curTime = *localtime(&tm1);

    // create csv and raw files
    errMsg("reader got startRec");

    m_bIsRecording = true;
}
void Sender::stopRec()
{

    errMsg("reader got stopRec");
    m_bIsRecording = false;

}

void Sender::sensorProcess()
{
    std::chrono::milliseconds msecTime(200);
    time_t tm1;
    struct tm curTime;
    int16_t nDepth = 0;
    int16_t nWaterDetect = 0;
    int16_t nHullPressure = 0;
    char sData[1024];
    int nRet = 0;

    tm1 = time(NULL);
    curTime = *localtime(&tm1);

    //adc.init(0x48);



    std::stringstream ss;
    while (1)
    {
        std::this_thread::sleep_for(msecTime);
        tm1 = time(NULL);
        curTime = *localtime(&tm1);
        sprintf(sData,"%d:%d:%d ", curTime.tm_hour, curTime.tm_min, curTime.tm_sec);
//        adc.configure(GAIN_4096,1);
        adc.configure(GAIN_6192,1);
        nRet = adc.readSingle(1, &nDepth);
        usleep(100000);
        adc.configure(GAIN_6192,2);
        nRet = adc.readSingle(2, &nWaterDetect);
        usleep(100000);
        adc.configure(GAIN_6192,3);
        nRet = adc.readSingle(3, &nHullPressure);
        if ( nRet != -1 )
        {
            double fDepthVolts = 0.0;
            double fWDVolts = 0.0;
            double fHPress = 0.0;
            int nWater = 0;
            fDepthVolts = adc.convert(nDepth);
            fWDVolts = adc.convert(nWaterDetect);
            fHPress = adc.convert(nHullPressure);
            if ( fWDVolts < 3.0 )
            {
                nWater = 1;
            }
            // convert to psi, depth
            double dfPsi = ((fDepthVolts - 0.5) * 2500);
            double dfDepth = dfPsi * 0.7032;
            //memcpy(&dfTmp,pData + (i*8),8);
            sprintf(sData,"%s %4.4f %4.2f  %4.3f %4.3f %d %4.3f\n",sData, fDepthVolts, dfPsi,
            dfDepth,fWDVolts, nWater, fHPress );
            sendListenerData(sData,128);
            printf("%s", sData);
        }
    } 
} 

bool Sender::getListenerStatus()
{
    std::lock_guard<std::mutex> lock(m_pListenerMutex);
    return m_pListener->status();
}

uint Sender::getListenerData(char *pData)
{
    uint nBytesRead = 0;
    std::lock_guard<std::mutex> lock(m_pListenerMutex);
    nBytesRead = m_pListener->getServerData(pData);
    return nBytesRead;
}

int Sender::sendListenerData(char *pBuf, int nLen)
{
    int nRet = 0;
    //std::lock_guard<std::mutex> lock(m_pListenerMutex);
    nRet = m_pSender->sendClientData(pBuf, nLen);
    return nRet;
}

