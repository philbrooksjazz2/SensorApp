/**
 * @file DepthSenderMain.cpp
 * @brief Main API entry
 * @author Phil Brooks
 * @verbatim
 *
 *     Program: DepthSender
 *     Version: 1.0.0
 *    Language: C++
 *     License: Licensed Material - Property of OceanGate, Inc
 *   Copyright: Copyright OceanGate, Inc (2020)
 *     Company: OceanGate, Inc.
 *     Address: 1205 Craftsman Way
 *              Suite 112
 *              Everett, WA
 *              98201
 *
 *      Author: Phil Brooks
 *       EMail: phil@oceangate.com
 *
 *@endverbatim
 */

#include "../../lib/Header.h"
#include "../../lib/UDPSSocket.h"
#include "Sender.h"
#include <iostream>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>


void ControlProcess();
int main(int argc, char* argv[])
{

    std::thread pControlThread(ControlProcess);

    int x;
    while (1)
    {
        x++;
    }
}
void ControlProcess()
{

    SSocket *pIpcListener;
    pIpcListener = new UDPSSocket();
    pIpcListener->createMe(DEPTH_IPC_LPORT,"127.0.0.1", DEPTH_IPC_LPORT, 200, 0,0);
    char pIpcData[128];
    int nBytesRead;
    std::string ip = "255.255.255.255";
    int sender_port = DEPTH_BCAST_PORT;

    Sender sender;
    sender.init(ip, 0, sender_port);
    sender.startRec();

    while(1)
    {
        nBytesRead = pIpcListener->getServerData(pIpcData);
        if ( nBytesRead > 0 )
        {
            errMsg("pIpcListener->getServerData read " + stringify<int>(nBytesRead));
            printf("pIpcListener read %s\n",  pIpcData);
            if (!strncmp(pIpcData,"Start",5))
            {
            }
            if (!strncmp(pIpcData,"Stop",4))
            {
                sender.stopRec();
            }
        }
        else
        {
            //errMsg("pIpcListener read failed");
        }
        usleep(800000);
    }
}

