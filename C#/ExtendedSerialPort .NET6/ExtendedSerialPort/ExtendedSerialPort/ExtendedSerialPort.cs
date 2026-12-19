using System.IO.Ports;
using System.Management;
using System.Text.RegularExpressions;

namespace ExtendedSerialPort_NS
{
    public class ExtendedSerialPort : SerialPort
    {
        private Thread connectionThread = new Thread(()=> { });
        private bool IsSerialPortConnected = false;
        ManualResetEvent isThreadActive = new ManualResetEvent(false);

        public ExtendedSerialPort(string portName, int baudRate, Parity parity, int dataBits, StopBits stopBits)
        {
            PortName = portName;
            BaudRate = baudRate;
            DataBits = dataBits;
            Parity = parity;
            StopBits = stopBits;
            Handshake = Handshake.None;
            DtrEnable = true;
            NewLine = Environment.NewLine;
            ReceivedBytesThreshold = 1024;
            InitConnexionThread();
            StartTryingToConnect();

        }

        private void InitConnexionThread()
        {
            //On créée un Thread de connexion
            connectionThread = new Thread(() =>
            {
                //Le Thread est infini mais il sera suspendu quand le port série sera trouvé et ouvert
                while (true)
                {
                    if (isThreadActive.WaitOne())
                    {
                        string PortNameFound = PortName;//SearchPortName(PortType); 
                        if (!string.IsNullOrWhiteSpace(PortNameFound))
                        {
                            //Si on trouve un port série de type voulu
                            base.PortName = PortNameFound;
                            try
                            {
                                //Modif : si le port est resté ouvert après une déconnexion, on le ferme d'abord
                                if (base.IsOpen)
                                {
                                    try { base.Close(); } catch { }
                                }
                                base.Open();
                                IsSerialPortConnected = true;
                                System.Diagnostics.Debug.WriteLine("Connection to serial port " + PortName + " successful.");
                                //On lance les acquisitions
                                ContinuousRead();
                                //On suspend le Thread de connexion
                                StopTryingToConnect();
                            }
                            catch (Exception exception)
                            {
                                IsSerialPortConnected = false;
                                System.Diagnostics.Debug.WriteLine("Connection to serial port " + PortName + " failed : " + exception.Message);
                            }
                        }
                        else
                        {
                            IsSerialPortConnected = false;
                            System.Diagnostics.Debug.WriteLine("Serial port not found.");
                        }
                        Thread.Sleep(2000);
                    }
                }
            });
            connectionThread.IsBackground = true;
            connectionThread.Start();
        }

        private void StartTryingToConnect()
        {
            //Reprise du Thread de Connexion
            isThreadActive.Set();            
        }

        private void StopTryingToConnect()
        {
            //Suspension du Thread de Connexion
            isThreadActive.Reset();    
        }

        new public void Open()
        {
            //On ne fait rien, c'est volontaire !
        }

        private string SearchPortName(string vendorName)
        {
            try
            {
                ManagementObjectSearcher searcher = new ManagementObjectSearcher("root\\CIMV2",
                                                                                 "SELECT * FROM Win32_PnPEntity");
                foreach (ManagementObject queryObj in searcher.Get())
                {
                    // Recherche du fabriquant dans le DeviceID
                    if (queryObj["DeviceID"] != null && queryObj["DeviceID"].ToString().Contains(vendorName))
                        if (queryObj["Caption"] != null)
                        {
                            // Recherche du port COM dans le nom
                            string textToSearch = queryObj["Caption"].ToString();
                            string pattern = @"\((COM[0-9]+?)\)"; // Regex pour la recherche des FTDI 232
                            Regex r = new Regex(pattern, RegexOptions.IgnoreCase | RegexOptions.Singleline);

                            Match m = r.Match(textToSearch);
                            if (m.Success)
                                return m.Groups[1].ToString();
                        }
                }

                return "";
            }
            catch { return ""; }
        }

        private void ContinuousRead()
        {
            byte[] buffer = new byte[4096];
            int erreursConsecutives = 0;

            //On lance une action asynchrone de lecture sur le port série
            Action kickoffRead = null;
            kickoffRead = (Action)(() =>
            {
                try
                {
                    BaseStream.BeginRead(buffer, 0, buffer.Length, delegate (IAsyncResult ar)
                    {
                        byte[] dst;
                        //Modif : try/catch réactivé (il était commenté dans la version d'origine)
                        try
                        {
                            //On récupère le buffer avec les datas dispo
                            int count = BaseStream.EndRead(ar);
                            dst = new byte[count];
                            Buffer.BlockCopy(buffer, 0, dst, 0, count);
                            erreursConsecutives = 0;
                        }
                        catch (Exception exception)
                        {
                            //Lecture annulée par le pilote (erreur de trame au reset de l'Arduino,
                            //câble débranché...). On ne plante plus.
                            System.Diagnostics.Debug.WriteLine("ExtendedSerialPort : lecture interrompue (" + exception.Message + ")");
                            erreursConsecutives++;
                            //Le port n'est perdu que s'il a disparu de la liste des ports de Windows
                            //(câble débranché). Une lecture annulée par le reset de l'Arduino ne compte pas.
                            bool portToujoursPresent = base.IsOpen && SerialPort.GetPortNames().Contains(PortName);
                            if (portToujoursPresent)
                            {
                                //On laisse le temps à l'Arduino de redémarrer si les erreurs s'enchaînent,
                                //puis on relance une lecture
                                if (erreursConsecutives > 3)
                                    Thread.Sleep(200);
                                kickoffRead();
                            }
                            else
                            {
                                //Le port ne répond plus : on se déconnecte et on retente la connexion
                                HandleDisconnection();
                            }
                            return;
                        }

                        //On lance un évènement OnDatReceived (hors du try : une erreur dans
                        //le code de l'interface reste visible et n'est pas prise pour une déconnexion)
                        OnDataReceived(dst);

                        if (IsSerialPortConnected)
                        {
                            //Si on est connecté, on relance l'acquisition en boucle
                            kickoffRead();
                        }
                    }, null);
                }
                catch
                {
                    //Impossible de lancer une lecture : le port n'est plus utilisable
                    HandleDisconnection();
                }
            });

            kickoffRead();
        }

        //Modif : gestion de la déconnexion (ferme le port et relance le thread de connexion)
        private void HandleDisconnection()
        {
            if (!IsSerialPortConnected)
                return;
            IsSerialPortConnected = false;
            System.Diagnostics.Debug.WriteLine("Serial port disconnected.");
            try { base.Close(); } catch { }
            StartTryingToConnect();
        }

        //Input events
        public void SendMessage(object sender, byte[] msg)
        {
            if (IsSerialPortConnected)
            {
                try
                {
                    //Quand on reçoit un message à envoyer, on le fait partir
                    Write(msg, 0, msg.Length);
                    //System.Diagnostics.Debug.WriteLine("Message sent:" + DateTime.Now.Millisecond.ToString());
                }
                catch
                {
                    //Si pb de connexion
                    IsSerialPortConnected = false;
                    //On relance la procédure de connexion
                    StartTryingToConnect();
                }
            }
        }

        ////********************************************** Output events **********************************************************************************//
        public event EventHandler<DataReceivedArgs> DataReceived;
        public new virtual void OnDataReceived(byte[] data)
        {
            var handler = DataReceived;
            if (handler != null)
            {
                handler(this, new DataReceivedArgs { Data = data });
            }
        }
    }

    public class DataReceivedArgs : EventArgs
    {
        public byte[] Data;
    }
}