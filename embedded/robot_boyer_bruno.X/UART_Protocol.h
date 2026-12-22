/* 
 * File:   UART_Protocol.h
 * Author: mathi
 *
 * Created on 19 décembre 2026, 10:54
 */

#ifndef UART_PROTOCOL_H
#define	UART_PROTOCOL_H

#define MAX_PAYLOAD_LENGTH 128

unsigned char UartCalculateChecksum(int msgFunction, int msgPayloadLength, unsigned char* msgPayload);
void UartEncodeAndSendMessage(int msgFunction, int msgPayloadLength, unsigned char* msgPayload);
void UartDecodeMessage(unsigned char c);
void UartProcessDecodedMessage(int function, int payloadLength, unsigned char* payload);
void SendRangeIR (volatile ROBOT_STATE_BITS *robotState);
void SendStateRobot(unsigned char stateRobot);

typedef enum StateReception{
    Waiting,
    FunctionMSB,
    FunctionLSB,
    PayloadLengthMSB,
    PayloadLengthLSB,
    Payload,
    CheckSum
} StateReception;

typedef enum StateProcesdecoded
{
    Text_Process = 0x0080,
    LED_Process = 0x0020,
    IR_Process = 0x0030,
    Speed_Process = 0x0040,
    StatRobot_Process = 0x0050
} FunctionTrame; 

#endif	/* UART_PROTOCOL_H */

