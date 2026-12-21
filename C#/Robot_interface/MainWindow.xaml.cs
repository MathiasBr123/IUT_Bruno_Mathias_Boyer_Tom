using System.Runtime.CompilerServices;
using System.Text;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Navigation;
using System.Windows.Shapes;
using ExtendedSerialPort_NS;
using System.IO.Ports;
using System.Windows.Threading;
using System.Security.Cryptography.X509Certificates;

namespace Robot_interface
{
    /// <summary>
    /// Interaction logic for MainWindow.xaml
    /// </summary>
    public partial class MainWindow : Window
    {
        ExtendedSerialPort serialPort1;
        Protocole protocole;
        String receivedText;
        DispatcherTimer timerAffichage;
        Robot robot = new Robot();

        bool StateAfficheDisplay = false;

        public MainWindow()
        {
            InitializeComponent();
            // A luniv COM8 chez mois COM3
            serialPort1 = new ExtendedSerialPort("COM3", 115200, Parity.None, 8, StopBits.One);
            serialPort1.DataReceived += SerialPort1_DataReceived;
            serialPort1.Open();

            protocole = new Protocole(serialPort1);

            timerAffichage = new DispatcherTimer();
            timerAffichage.Interval = new TimeSpan(0, 0, 0, 0, 100);
            timerAffichage.Tick += TimerAffichage_Tick;
            timerAffichage.Start();

            protocole.OnTelemetreReceived += Protocole_OnTelemetreReceived;
            protocole.OnLedReceived += Protocole_OnLedReceived;
            protocole.OnSpeedReceived += Protocole_OnSpeedReceived;


        }
        private void TimerAffichage_Tick(object? sender, EventArgs e)
        {
            for (int i = 0; i < robot.byteListReceived.Count; i++)
            {
                byte b = robot.byteListReceived.Dequeue();

                if(StateAfficheDisplay == true)
                {
                    TextBoxReception.AppendText("0x" + b.ToString("X2") + " ");
                }

                protocole.DecodeMessage(b);
            }
        }

        private void Protocole_OnTelemetreReceived(object? sender, TelemetreEventArgs e)
        {
            TelemetreGauche.Content = e.Gauche + " cm";
            TelemetreCentre.Content = e.Centre + " cm";
            TelemetreDroit.Content = e.Droite + " cm";
        }

        private void Protocole_OnLedReceived(Object? sender, LedEventArgs e)
        {
            switch (e.LedNumber)
            {
                case 1:
                    if (e.IsOn)
                    {
                        led1.Background = Brushes.Blue;
                    }else if(e.IsOn == false)
                    {
                        led1.Background = Brushes.White;
                    }
                break;

                case 2:
                    if (e.IsOn)
                    {
                        led2.Background = Brushes.Blue;
                    }else if(e.IsOn == false)
                    {
                        led2.Background = Brushes.White;
                    }
                break;

                case 3:
                    if (e.IsOn)
                    {
                        led3.Background = Brushes.Blue;
                    }else if(e.IsOn == false)
                    {
                        led3.Background = Brushes.White;
                    }
                break;

                case 4:
                    if (e.IsOn)
                    {
                        led4.Background = Brushes.Blue;
                    }else if(e.IsOn == false)
                    {
                        led4.Background = Brushes.White;
                    }
                break;

                case 5:
                    if (e.IsOn)
                    {
                        led5.Background = Brushes.Blue;
                    }else if(e.IsOn == false){
                        led5.Background = Brushes.White;
                    }
                break;
            }
        }

        private void Protocole_OnSpeedReceived(object? sender, SpeedEventArgs e)
        {
            SpeedLeft.Content = e.speedLeft + " %";
            SpeedRight.Content = e.speedRight + " %";
        }
        private void TextBox_TextChanged(object sender, TextChangedEventArgs e)
        {

        }

        private void TextBox_TextChanged_1(object sender, TextChangedEventArgs e)
        {

        }

        private void bouttonEnvoyer_Click(object sender, RoutedEventArgs e)
        {
            SendMessage();
        }

        private void TextBoxEmission_KeyUp(object sender, KeyEventArgs e)
        {
            if (e.Key == Key.Enter)
            {
                SendMessage();
            }
        }

        private void SendMessage()
        {
                String message = TextBoxEmission.Text;

                serialPort1.WriteLine(message);

                TextBoxEmission.Clear();
        }
        public void SerialPort1_DataReceived(object sender, DataReceivedArgs e)
        {
            robot.receivedText += Encoding.UTF8.GetString(e.Data, 0, e.Data.Length);

            for(int i = 0; i < e.Data.Length; i++)
            {
                robot.byteListReceived.Enqueue(e.Data[i]);
            }
        }

        private void bouttonClear(object sender, RoutedEventArgs e)
        {
            TextBoxReception.Clear();
        }

        private void bouttonTest_Click(object sender, RoutedEventArgs e)
        {
            //Version 1.0 du bouton de test
            /*
            byte[] byteList = new byte[20];
            for(int i = 0; i < byteList.Length; i++)
            {
                byteList[i] = (byte)(2*i);
                serialPort1.WriteLine("Recu : Byte [" + i + "]" + byteList[i]);
            }
            */

            byte[] array = Encoding.ASCII.GetBytes("bonjour");
            byte[] dataLedTest = new byte[] {0x01, 0x01};
            byte[] dataIRTest = new byte[] { 0x20, 0x0F, 0x1A };
            byte[] dateSpeedTest = new byte[] { 0xB3, 0xA7 };

            //protocole.UartEncode((int)Protocole.StateProcesdecoded.Text_Process, (int)array.Length, array);
            protocole.UartEncode((int)Protocole.StateProcesdecoded.LED_Process, (int)dataLedTest.Length, dataLedTest);
            protocole.UartEncode((int)Protocole.StateProcesdecoded.IR_Process, (int)dataIRTest.Length, dataIRTest);
            protocole.UartEncode((int)Protocole.StateProcesdecoded.Speed_Process, (int)dateSpeedTest.Length, dateSpeedTest);
        }

        private void lookCharButtonClick(object sender, RoutedEventArgs e)
        {
            if (StateAfficheDisplay == true)
            {
                StateAfficheDisplay = false;
                AfficheReceptioBox.Background = Brushes.White;
            }
            else if (StateAfficheDisplay == false)
            {
                StateAfficheDisplay = true;
                AfficheReceptioBox.Background = Brushes.Green;
            }
        }
    } 
}