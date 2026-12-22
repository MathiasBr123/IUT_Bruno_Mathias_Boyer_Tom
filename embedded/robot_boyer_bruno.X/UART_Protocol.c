#include <xc.h>
#include "UART_Protocol.h"
#include "CB_TX1.h"
#include "Robot.h"
#include "timer.h"

const unsigned char SOF = 0xFE;

unsigned char UartCalculateChecksum(int msgFunction, int msgPayloadLength, unsigned char* msgPayload)
{
    unsigned char cheksum = 0;
    
    cheksum = cheksum ^ SOF;
    
    //XOR avec msgFoncton cast en 8bits avec msgFunction MSB/LSB
    cheksum = cheksum ^ (char)(msgFunction >> 8);
    cheksum = cheksum ^ (char)msgFunction;
    //XOR avec msgFoncton cast en 8bits avec msgPayloadLength MSB/LSB
    cheksum = cheksum ^ (char)(msgPayloadLength >> 8);
    cheksum = cheksum ^ (char)msgPayloadLength;
    
    //XOR octet par octet avec msgPayload
    for(int i = 0; i < msgPayloadLength; i++)
    {
        cheksum = cheksum ^ msgPayload[i];
    }
    
    return cheksum;
}
void UartEncodeAndSendMessage(int msgFunction, int msgPayloadLength, unsigned char* msgPayload)
{
    unsigned char trame[6 + MAX_PAYLOAD_LENGTH];
    
    trame[0] = SOF;
    trame[1] = (char)(msgFunction >> 8);
    trame[2] = (char)msgFunction;
    trame[3] = (char)(msgPayloadLength >> 8);
    trame[4] = (char)msgPayloadLength;
    
    for(int i = 0; i < msgPayloadLength; i++)
    {
    trame[i + 5] = msgPayload[i];     
    }
    
    //Calcule de cheksum de la trame
    trame[msgPayloadLength + 5] = UartCalculateChecksum(msgFunction, msgPayloadLength, msgPayload);
    
    //Envois de la tramme sur le buffer circulère
    SendMessage(trame, 6 + msgPayloadLength);
}

StateReception rcvState = Waiting;

int msgDecodedFunction = 0;
int msgDecodedPayloadLength = 0;
unsigned char msgDecodedPayload[MAX_PAYLOAD_LENGTH];
unsigned char receivedChecksum = 0;
int msgDecodedPayloadIndex = 0;

void UartDecodeMessage(unsigned char c)
{
    switch (rcvState)
    {
        case Waiting:
            if (c == 0xFE)
            {
                rcvState = FunctionMSB;
            }
        break;

        case FunctionMSB:
            msgDecodedFunction = (c << 8);

            rcvState = FunctionLSB;
        break;

        case FunctionLSB:
            msgDecodedFunction = (msgDecodedFunction | c);

            rcvState = PayloadLengthMSB;
        break;

        case PayloadLengthMSB:
            msgDecodedPayloadLength = (c << 8);

            rcvState = PayloadLengthLSB;
        break;

        case PayloadLengthLSB:
            msgDecodedPayloadLength = (msgDecodedPayloadLength | c);

            if (msgDecodedPayloadLength > MAX_PAYLOAD_LENGTH)
            {
                rcvState = Waiting;
            }else if(msgDecodedPayloadLength > 0)
            {
                rcvState = Payload;
                msgDecodedPayloadIndex = 0;
            }else if(msgDecodedPayloadLength == 0)
            {
                rcvState = CheckSum;
            }
            
        break;

        case Payload:

            msgDecodedPayload[msgDecodedPayloadIndex] = c;
            msgDecodedPayloadIndex++;

            if(msgDecodedPayloadIndex == msgDecodedPayloadLength)
            {
                rcvState = CheckSum;
                msgDecodedPayloadIndex = 0;
            }
        break;

        case CheckSum:

            receivedChecksum = c;

        if (UartCalculateChecksum(msgDecodedFunction, msgDecodedPayloadLength, msgDecodedPayload) == receivedChecksum)
        {
                UartProcessDecodedMessage(msgDecodedFunction, msgDecodedPayloadLength, msgDecodedPayload);
        }
            rcvState = Waiting;
        break;

        default:
            rcvState = Waiting;
        break;
    }
}

void UartProcessDecodedMessage(int function, int payloadLength, unsigned char* payload)
{
//Fonction appelee apres le decodage pour executer l?action
//correspondant au message recu
...
}

//*************************************************************************/
//Fonctions correspondant aux messages
//*************************************************************************/

void SendRangeIR (volatile ROBOT_STATE_BITS *robotState)
{
    unsigned char IR_Range[3] = {0};
    
    IR_Range[0] = (unsigned char)robotState->distanceTelemetreGauche;
    IR_Range[1] = (unsigned char)robotState->distanceTelemetreCentre;
    IR_Range[2] = (unsigned char)robotState->distanceTelemetreDroit;
    
    UartEncodeAndSendMessage((int)IR_Process, 3, IR_Range);
}

void SendStateRobot(unsigned char stateRobot)
{
    unsigned char StateRobotByte[5] = {0};
    
    StateRobotByte[0] = stateRobot;
    StateRobotByte[1] = (unsigned char)(timestamp >> 24);  
    StateRobotByte[2] = (unsigned char)(timestamp >> 16);
    StateRobotByte[3] = (unsigned char)(timestamp >> 8);
    StateRobotByte[4] = (unsigned char)timestamp;
    
    UartEncodeAndSendMessage((int)StatRobot_Process, 5, StateRobotByte);
}