#ifndef WEBPAGE_H
#define WEBPAGE_H

const char* homePage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <title>ESP32 WiFi Setup</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style>
        body { font-family: Arial; margin: 40px; background: #f0f0f0; }
        .container { max-width: 400px; margin: 0 auto; background: white; padding: 20px; border-radius: 8px; box-shadow: 0 2px 10px rgba(0,0,0,0.1); }
        h1 { color: #333; text-align: center; }
        .form-group { margin: 15px 0; }
        label { display: block; margin-bottom: 5px; font-weight: bold; }
        input[type="text"], input[type="password"], select { width: 100%; padding: 8px; border: 1px solid #ddd; border-radius: 4px; box-sizing: border-box; }
        button { background: #007bff; color: white; padding: 10px 20px; border: none; border-radius: 4px; cursor: pointer; width: 100%; }
        button:hover { background: #0056b3; }
        .status { padding: 10px; margin: 10px 0; border-radius: 4px; }
        .success { background: #d4edda; color: #155724; border: 1px solid #c3e6cb; }
        .error { background: #f8d7da; color: #721c24; border: 1px solid #f5c6cb; }
        .network-list { margin: 10px 0; }
        .network-item { padding: 8px; margin: 5px 0; background: #f8f9fa; border-radius: 4px; cursor: pointer; }
        .network-item:hover { background: #e9ecef; }
    </style>
</head>
<body>
    <div class="container">
        <h1>ESP32 WiFi Setup</h1>
        <div id="status"></div>
        
        <div class="form-group">
            <button onclick="scanNetworks()">Scan for Networks</button>
        </div>
        
        <div id="networks" class="network-list"></div>
        
        <form id="wifiForm">
            <div class="form-group">
                <label for="ssid">WiFi Network:</label>
                <input type="text" id="ssid" name="ssid" required>
            </div>
            
            <div class="form-group">
                <label for="password">Password:</label>
                <input type="password" id="password" name="password">
            </div>
            
            <div class="form-group">
                <button type="submit">Connect to WiFi</button>
            </div>
        </form>
        
        <div class="form-group">
            <button onclick="getStatus()">Check Connection Status</button>
        </div>
    </div>

    <script>
        function scanNetworks() {
            document.getElementById('status').innerHTML = '<div class="status">Scanning for networks...</div>';
            fetch('/scan')
                .then(response => response.json())
                .then(data => {
                    const networksDiv = document.getElementById('networks');
                    networksDiv.innerHTML = '';
                    data.networks.forEach(network => {
                        const networkDiv = document.createElement('div');
                        networkDiv.className = 'network-item';
                        networkDiv.innerHTML = network.ssid + ' (' + network.rssi + ' dBm)';
                        networkDiv.onclick = () => {
                            document.getElementById('ssid').value = network.ssid;
                        };
                        networksDiv.appendChild(networkDiv);
                    });
                    document.getElementById('status').innerHTML = '<div class="status success">Scan complete!</div>';
                })
                .catch(error => {
                    document.getElementById('status').innerHTML = '<div class="status error">Scan failed</div>';
                });
        }

        function getStatus() {
            fetch('/status')
                .then(response => response.json())
                .then(data => {
                    let statusHtml = '<div class="status ';
                    if (data.connected) {
                        statusHtml += 'success">Connected to: ' + data.ssid + '<br>IP: ' + data.ip + '</div>';
                    } else {
                        statusHtml += 'error">Not connected to WiFi</div>';
                    }
                    document.getElementById('status').innerHTML = statusHtml;
                });
        }

        document.getElementById('wifiForm').addEventListener('submit', function(e) {
            e.preventDefault();
            const formData = new FormData(e.target);
            const data = {
                ssid: formData.get('ssid'),
                password: formData.get('password')
            };
            
            document.getElementById('status').innerHTML = '<div class="status">Connecting...</div>';
            
            fetch('/connect', {
                method: 'POST',
                headers: {
                    'Content-Type': 'application/json',
                },
                body: JSON.stringify(data)
            })
            .then(response => response.json())
            .then(data => {
                if (data.success) {
                    document.getElementById('status').innerHTML = '<div class="status success">Connected successfully! IP: ' + data.ip + '</div>';
                } else {
                    document.getElementById('status').innerHTML = '<div class="status error">Connection failed: ' + data.message + '</div>';
                }
            })
            .catch(error => {
                document.getElementById('status').innerHTML = '<div class="status error">Connection failed</div>';
            });
        });

        window.onload = function() {
            scanNetworks();
            getStatus();
        };
    </script>
</body>
</html>
)rawliteral";

#endif