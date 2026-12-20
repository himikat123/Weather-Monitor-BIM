class Network {
  private:
    void _connecting(uint8_t num);

  public:
    bool isConnected(void);
    void connect(void);
    void scan(void);
    void runAccessPoint(void);
};

/**
 * Checking for internet access
 */
bool Network::isConnected(void) {
  if(WiFi.status() == WL_CONNECTED and WiFi.localIP().toString() != "0.0.0.0") return true;
  return false;
}

/**
 * Connect to WiFi network
 */
void Network::connect(void) {
    Serial.println(SEPARATOR);
    Serial.println("Connecting to WiFi...");
    Serial.println("Known networks:");
    for(unsigned int i=0; i<NETWORKS; i++) {
        if(String(config.network_ssid(i)) != "") {
            Serial.printf("\tNet%d: %s\r\n", i, config.network_ssid(i));
        }
    }
    bool anySSID = false;
    for(unsigned int i=0; i<NETWORKS; i++) {
        if(String(config.network_ssid(i)) != "") anySSID = true;
    }
    if(anySSID) {
        if(!global.apMode) WiFi.disconnect();
        WiFi.hostname("BIM-" + WiFi.macAddress());
        //if(WiFi.status() != WL_CONNECTED) {
        //    unsigned int numberOfNetworks = WiFi.scanNetworks();
        //    int knownNetwork = -1;
        //    for(int i=0; i<numberOfNetworks; i++) {
        //        for(int k=0; k<NETWORKS; k++) {
        //            if(WiFi.SSID(i) == config.network_ssid(k)) {
        //                knownNetwork = k;
        //                break;
        //            }
        //        }
        //    }
        //    if(knownNetwork >= 0) {
        //        Serial.print("Connecting to "); Serial.println(config.network_ssid(knownNetwork));
        //        _connecting(knownNetwork);
        //    }
        //    else {
        //        Serial.println("No known networks found");
        //        Serial.println("Trying to connect to network 1 in case it's a hidden network");
        //        _connecting(0);
        //        if(!global.networkConnected) {
        //          Serial.println("Connection failed, run Access Point");
        //          runAccessPoint();
        //        } 
        //    }
        //}
/////////////////////////////////////////////////////////////////////////   1
        if(WiFi.status() != WL_CONNECTED) {
          unsigned int numberOfNetworks = WiFi.scanNetworks();
          int bestNetworkIndex = -1;
          int bestRSSI = -999; // очень маленькое начальное значение

          for(int i=0; i<numberOfNetworks; i++) {
            String ssid = WiFi.SSID(i);
            int rssi = WiFi.RSSI(i);

            for(int k=0; k<NETWORKS; k++) {
              if(ssid == config.network_ssid(k)) {
                Serial.printf("Found known network %s (RSSI: %d)\n", ssid.c_str(), rssi);
                if(rssi > bestRSSI) {  // чем больше RSSI, тем сильнее сигнал
                  bestRSSI = rssi;
                  bestNetworkIndex = k;
                }
              }
            }
          }

          if(bestNetworkIndex >= 0) {
            Serial.printf("Connecting to best network: %s (RSSI: %d)\n", config.network_ssid(bestNetworkIndex), bestRSSI);
            _connecting(bestNetworkIndex);
          }
          else {
            Serial.println("No known networks found");
            Serial.println("Trying to connect to network 1 in case it's hidden");
            _connecting(0);

            if(!global.networkConnected) {
              Serial.println("Connection failed, run Access Point");
              runAccessPoint();
            }
          }
        }

/////////////////////////////////////////////////////////////////////////   2
        if(WiFi.status() != WL_CONNECTED) {
          int numberOfNetworks = WiFi.scanNetworks(false, true); // (async=false, show_hidden=true)
          if(numberOfNetworks <= 0) {
            Serial.println("No networks found");
            runAccessPoint();
            return;
          }

          // Создаем массив индексов 0..n-1
          std::vector<int> indexes(numberOfNetworks);
          for(int i=0; i<numberOfNetworks; i++) indexes[i] = i;

          // Сортируем по силе сигнала (RSSI)
          std::sort(indexes.begin(), indexes.end(), [](int a, int b) {
            return WiFi.RSSI(a) > WiFi.RSSI(b);
          });

          // Ищем первую известную сеть из отсортированного списка
          int bestNetworkIndex = -1;
          for(int i:indexes) {
            String ssid = WiFi.SSID(i);
            for(int k=0; k<NETWORKS; k++) {
              if(ssid == config.network_ssid(k)) {
                bestNetworkIndex = k;
                Serial.printf("Best known network: %s (RSSI: %d)\n", ssid.c_str(), WiFi.RSSI(i));
                break;
              }
            }
            if(bestNetworkIndex >= 0) break;
          }

          if(bestNetworkIndex >= 0) {
            _connecting(bestNetworkIndex);
          }
          else {
            Serial.println("No known networks found, trying default (0)");
            _connecting(0);
            if(!global.networkConnected) runAccessPoint();
          }
        }
///////////////////////////////////////////////////////////////////////////////////
        if(WiFi.status() != WL_CONNECTED) {
          int numberOfNetworks = WiFi.scanNetworks(false, true); // сканируем все, включая скрытые
    if (numberOfNetworks <= 0) {
        Serial.println("No networks found");
        runAccessPoint();
        return;
    }

    // --- создаём массив индексов ---
    int indexes[50]; // максимум 50 сетей, можно увеличить при необходимости
    if (numberOfNetworks > 50) numberOfNetworks = 50;
    for (int i = 0; i < numberOfNetworks; i++) indexes[i] = i;

    // --- сортируем по RSSI (пузырьком) ---
    for (int i = 0; i < numberOfNetworks - 1; i++) {
        for (int j = 0; j < numberOfNetworks - i - 1; j++) {
            if (WiFi.RSSI(indexes[j]) < WiFi.RSSI(indexes[j + 1])) {
                int temp = indexes[j];
                indexes[j] = indexes[j + 1];
                indexes[j + 1] = temp;
            }
        }
    }

    // --- ищем первую известную сеть ---
    int bestNetworkIndex = -1;
    for (int n = 0; n < numberOfNetworks; n++) {
        String ssid = WiFi.SSID(indexes[n]);
        int rssi = WiFi.RSSI(indexes[n]);

        for (int k = 0; k < NETWORKS; k++) {
            if (ssid == config.network_ssid(k)) {
                bestNetworkIndex = k;
                Serial.printf("Best known network: %s (RSSI: %d)\n",
                              ssid.c_str(), rssi);
                break;
            }
        }
        if (bestNetworkIndex >= 0) break;
    }

    // --- подключаемся ---
    if (bestNetworkIndex >= 0) {
        _connecting(bestNetworkIndex);
    } else {
        Serial.println("No known networks found, trying default (0)");
        _connecting(0);
        if (!global.networkConnected) runAccessPoint();
    }
}
if (WiFi.status() != WL_CONNECTED) {
    int numberOfNetworks = WiFi.scanNetworks(false, true); // сканируем все, включая скрытые
    if (numberOfNetworks <= 0) {
        Serial.println("No networks found");
        runAccessPoint();
        return;
    }

    // --- создаём массив индексов ---
    int indexes[50]; // максимум 50 сетей, можно увеличить при необходимости
    if (numberOfNetworks > 50) numberOfNetworks = 50;
    for (int i = 0; i < numberOfNetworks; i++) indexes[i] = i;

    // --- сортируем по RSSI (пузырьком) ---
    for (int i = 0; i < numberOfNetworks - 1; i++) {
        for (int j = 0; j < numberOfNetworks - i - 1; j++) {
            if (WiFi.RSSI(indexes[j]) < WiFi.RSSI(indexes[j + 1])) {
                int temp = indexes[j];
                indexes[j] = indexes[j + 1];
                indexes[j + 1] = temp;
            }
        }
    }

    // --- ищем первую известную сеть ---
    int bestNetworkIndex = -1;
    for (int n = 0; n < numberOfNetworks; n++) {
        String ssid = WiFi.SSID(indexes[n]);
        int rssi = WiFi.RSSI(indexes[n]);

        for (int k = 0; k < NETWORKS; k++) {
            if (ssid == config.network_ssid(k)) {
                bestNetworkIndex = k;
                Serial.printf("Best known network: %s (RSSI: %d)\n",
                              ssid.c_str(), rssi);
                break;
            }
        }
        if (bestNetworkIndex >= 0) break;
    }

    // --- подключаемся ---
    if (bestNetworkIndex >= 0) {
        _connecting(bestNetworkIndex);
    } else {
        Serial.println("No known networks found, trying default (0)");
        _connecting(0);
        if (!global.networkConnected) runAccessPoint();
    }
}
//////////////////////////////////////////////////////////////////////////////








        if(WiFi.status() == WL_CONNECTED) {
            WiFi.setAutoConnect(true);
            WiFi.setAutoReconnect(true);
            WiFi.persistent(true); 
            IPAddress ip;
            IPAddress subnet;
            IPAddress gateway;
            IPAddress dns1;
            IPAddress dns2;
            if(config.network_type()) {
                Serial.println("Configure static IP address");
                if(ip.fromString(config.network_ip()) and 
                    gateway.fromString(config.network_gw()) and subnet.fromString(config.network_mask()) and
                    dns1.fromString(config.network_dns1()) and dns2.fromString(config.network_dns2())
                ) 
                    WiFi.config(ip, gateway, subnet, dns1, dns2);
                else Serial.println("Error, switching back to dynamic IP");
            }
            Serial.print("IP address: "); Serial.println(WiFi.localIP().toString());
        }
    }
    else {
        Serial.println("No WiFi networks configured");
        runAccessPoint();
    }
}

void Network::_connecting(uint8_t num) {
    WiFi.begin(config.network_ssid(num), config.network_pass(num));
    unsigned int attempts = 0;
    while(WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
        if(++attempts > 50) break;
        display.refresh();
    }
    if(WiFi.status() == WL_CONNECTED) {
      Serial.println(" connected");
      global.networkConnected = true;
    }
    else Serial.println(" failed");
}

/**
 * Scan available networks
 */
void Network::scan(void) {
  global.networks_update = millis();
  global.nets = WiFi.scanNetworks();
  
  if(global.nets > 29) global.nets = 29;
  
  for(unsigned int i=0; i<global.nets; i++) {
    WiFi.SSID(i).toCharArray(global.ssids[i], sizeof(global.ssids[i]));
    global.rssis[i] = abs(WiFi.RSSI(i));
  }
}

/**
 * Start Access point
 */
void Network::runAccessPoint(void) {
  if(!global.apMode) {
    global.apMode = true;
    Serial.println();
    Serial.println(SEPARATOR);
    Serial.println("Start Access Point mode");
    Serial.print("Network: "); Serial.println(config.accessPoint_ssid());
    Serial.print("Password: "); Serial.println(config.accessPoint_pass());
    Serial.println("IP address: 192.168.4.1");
    WiFi.disconnect();
    WiFi.mode(WIFI_STA);
    WiFi.softAP(config.accessPoint_ssid(), config.accessPoint_pass());
    Serial.println(SEPARATOR);
    Serial.println();
  }
}
