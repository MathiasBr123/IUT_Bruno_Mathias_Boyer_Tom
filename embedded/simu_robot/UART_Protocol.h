/*
 * UART_Protocol.h (version Arduino)
 * Meme contenu que embedded/robot_boyer_bruno.X/UART_Protocol.h, avec en plus :
 *  - le bloc extern "C" : le .ino est compile en C++ et UART_Protocol.c en C,
 *    il faut le dire au compilateur pour que les deux se trouvent ;
 *  - les prototypes de FloatToByte et SendRangeIR.
 */

#ifndef UART_PROTOCOL_H
#define	UART_PROTOCOL_H

#include "Robot.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_PAYLOAD_LENGTH 128

unsigned char UartCalculateChecksum(int msgFunction, int msgPayloadLength, unsigned char* msgPayload);
void UartEncodeAndSendMessage(int msgFunction, int msgPayloadLength, unsigned char* msgPayload);
void UartDecodeMessage(unsigned char c);
void UartProcessDecodedMessage(int function, int payloadLength, unsigned char* payload);

unsigned char FloatToByte(float valeur);
void SendRangeIR(volatile ROBOT_STATE_BITS *state);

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
    Speed_Process = 0x0040
} FunctionTrame;

#ifdef __cplusplus
}
#endif

#endif	/* UART_PROTOCOL_H */
