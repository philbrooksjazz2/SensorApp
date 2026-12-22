/*
 * Sender.h
 *
 *  Created on: Apr 2, 2019
 *      Author: Phil Brooks
 */

#ifndef SENDER_H_
#define SENDER_H_

#include <thread>
#include <mutex>
#include "../../lib/Header.h"

class SSocket;

class Sender {
public:
    Sender();
    virtual ~Sender();

    /**
     * Start the send and receive processes
     * @param ip address of the sending device
     * @param inPort port to receive on
     * @param outPort port to send to
     */
    void init(std::string ip, int listen_port, int send_port);
    void startRec();
    void stopRec();

protected:
    /**
     * Send process for the Sender
     */
    void depthProcess();

    bool getListenerStatus();

    uint getListenerData(char *pData);

    int sendListenerData(char *pBuf, int nLen);

private:
    std::thread* m_pDepthThread;

    std::mutex m_pListenerMutex;
    SSocket* m_pListener;
    SSocket* m_pSender;
    FILE *m_fpCsvFile;
    bool m_bIsRecording;


};

#endif /* SENDER_H_ */
