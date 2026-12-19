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

typedef enum StateReception{
    Waiting,
    FunctionMSB,
    FunctionLSB,
    PayloadLengthMSB,
    PayloadLengthLSB,
    Payload,
    CheckSum
} StateReception;

#endif	/* UART_PROTOCOL_H */

