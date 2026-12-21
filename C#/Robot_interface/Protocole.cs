using System;
using System.Collections.Generic;
using System.IO.Ports;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Text;
using System.Threading.Tasks;
using Accessibility;
using ExtendedSerialPort_NS;

namespace Robot_interface
{
    public class LedEventArgs : EventArgs
    {
        public int LedNumber;
        public bool IsOn;
    }

    public class TelemetreEventArgs : EventArgs
    {
        public int Gauche;
        public int Centre;
        public int Droite;
    }

    public class SpeedEventArgs : EventArgs
    {
        public int speedLeft;
        public int speedRight;
    }

    public class Protocole
    {
        public const byte startOfFrame = 0xFE;
        public const int MaxLengthOfTrame = 128;

        public event EventHandler<LedEventArgs>? OnLedReceived;
        public event EventHandler<TelemetreEventArgs>? OnTelemetreReceived;

        public event EventHandler<SpeedEventArgs>? OnSpeedReceived;
        public enum StateReception
        {
            Waiting,
            FunctionMSB,
            FunctionLSB,
            PayloadLengthMSB,
            PayloadLengthLSB,
            Payload,
            CheckSum
        }

        public enum StateProcesdecoded
        {
            Text_Process = 0x0080,
            LED_Process = 0x0020,
            IR_Process = 0x0030,
            Speed_Process = 0x0040
        }

        int msgFonctionProcess = 0;

        StateReception rcvState = StateReception.Waiting;
        int msgDecodedFunction = 0;
        int msgDecodedPayloadLength = 0;
        byte[] msgDecodedPayload;
        int msgDecodedPayloadIndex = 0;
        byte receivedChecksum = 0;
        byte calculatedChecksum = 0;

        private ExtendedSerialPort serialPort1;

        public Protocole(ExtendedSerialPort port)
        {
            serialPort1 = port;
        }

        public byte CalculateChecksum(int msgFunction, int msgPayloadLength, byte[] msgPayload)
        {
            byte checksum = startOfFrame;
            
            //Convertion de msgFunction(16bits) vers msgFunction LSB/MSB (8bits)
            checksum ^= (byte)(msgFunction >> 8);
            checksum ^= (byte)msgFunction;

            //Convertion de msgPayloadLenght(16bits) vers msgPayloadLenght LSB/MSB (8bits)
            checksum ^= (byte)(msgPayloadLength >> 8);
            checksum ^= (byte)msgPayloadLength;

            for (int i = 0; i < msgPayloadLength ;i++)
            {
                checksum ^= msgPayload[i];
            }
            
            return checksum; 
        }

        public void UartEncode(int msgFunction, int msgPayloadLength, byte[] msgPayload)
        {
            byte[] trame = new byte[6 + msgPayloadLength];

            trame[0] = startOfFrame;
            trame[1] = (byte)(msgFunction >> 8);
            trame[2] = (byte)msgFunction;
            trame[3] = (byte)(msgPayloadLength >> 8);
            trame[4] = (byte)msgPayloadLength;

            for(int i = 0; i < msgPayloadLength; i++)
            {
                trame[5+i] = msgPayload[i];
            }

            trame[msgPayloadLength + 5] = CalculateChecksum(msgFunction, msgPayloadLength, msgPayload);

            serialPort1.SendMessage(this, trame);
        }

        public void DecodeMessage(byte c)
        {
            switch (rcvState)
            {
                case StateReception.Waiting:
                    if (c == 0xFE)
                    {
                        rcvState = StateReception.FunctionMSB;
                    }
                break;
                
                case StateReception.FunctionMSB:
                    msgDecodedFunction = (c << 8);
                   
                    rcvState = StateReception.FunctionLSB;
                break;
                
                case StateReception.FunctionLSB:
                    msgDecodedFunction = (msgDecodedFunction | c);

                    rcvState = StateReception.PayloadLengthMSB;
                break;
                
                case StateReception.PayloadLengthMSB:
                    msgDecodedPayloadLength = (c << 8);

                    rcvState = StateReception.PayloadLengthLSB;
                break;
                
                case StateReception.PayloadLengthLSB:
                    msgDecodedPayloadLength = (msgDecodedPayloadLength | c);

                    if (msgDecodedPayloadLength > MaxLengthOfTrame)
                    {
                        rcvState = StateReception.Waiting;
                    }else if(msgDecodedPayloadLength > 0)
                    {
                        rcvState = StateReception.Payload;

                        msgDecodedPayload = new byte[msgDecodedPayloadLength];
                        msgDecodedPayloadIndex = 0;
                    }
                    else if(msgDecodedPayloadLength == 0)
                    {
                        rcvState = StateReception.CheckSum;
                    }
                break;
                
                case StateReception.Payload:

                    msgDecodedPayload[msgDecodedPayloadIndex] = c;
                    msgDecodedPayloadIndex++;

                    if(msgDecodedPayloadIndex == msgDecodedPayloadLength)
                    {
                        rcvState = StateReception.CheckSum;
                        msgDecodedPayloadIndex = 0;
                    }
                break;
                
                case StateReception.CheckSum:

                    receivedChecksum = c;

                if (CalculateChecksum(msgDecodedFunction, msgDecodedPayloadLength, msgDecodedPayload) == receivedChecksum)
                {
                        ProcessDecodedMessage(msgDecodedFunction, msgDecodedPayloadLength, msgDecodedPayload);
                }
                    rcvState = StateReception.Waiting;
                break;
                
                default:
                    rcvState = StateReception.Waiting;
                break;
            }
        }
        void ProcessDecodedMessage(int msgFunction, int msgPayloadLength, byte[] msgPayload)
        {
            switch (msgFunction)
            {
                case (int)StateProcesdecoded.Text_Process:

                break;

                case (int)StateProcesdecoded.LED_Process:
                    if(msgPayloadLength == 2)
                    {
                        OnLedReceived?.Invoke(this, new LedEventArgs
                        {
                            LedNumber = msgPayload[0],
                            IsOn = (msgPayload[1] == 1)
                        });
                    }
                break;

                case (int)StateProcesdecoded.IR_Process:
                    if(msgPayloadLength == 3)
                    {
                        OnTelemetreReceived?.Invoke(this, new TelemetreEventArgs
                        {
                            Gauche = msgPayload[0],
                            Centre = msgPayload[1],
                            Droite = msgPayload[2]
                        });
                    }
                break;

                case (int)StateProcesdecoded.Speed_Process:
                    if (msgPayloadLength == 2)
                    {
                        OnSpeedReceived?.Invoke(this, new SpeedEventArgs
                        {
                            speedLeft = msgPayload[0],
                            speedRight = msgPayload[1]
                        });
                    }
                break;
            }
        }
    }
}
