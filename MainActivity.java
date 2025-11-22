package com.example.iot_project_app;

import android.Manifest;
import android.bluetooth.BluetoothAdapter;
import android.bluetooth.BluetoothDevice;
import android.bluetooth.BluetoothSocket;
import android.content.pm.PackageManager;
import android.os.Build;
import android.os.Bundle;
import android.util.Log;
import android.widget.Button;
import android.widget.TextView;
import android.widget.Toast;

import androidx.activity.EdgeToEdge;
import androidx.annotation.NonNull;
import androidx.annotation.RequiresPermission;
import androidx.appcompat.app.AppCompatActivity;
import androidx.core.app.ActivityCompat;
import androidx.core.content.ContextCompat;

import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.util.Set;
import java.util.UUID;

public class MainActivity extends AppCompatActivity {

    private static final String DEVICE_NAME = "ESP32_Rover";
    private static final UUID SPP_UUID = UUID.fromString("00001101-0000-1000-8000-00805F9B34FB");
    private static final int BT_PERMISSION_CODE = 1;

    private BluetoothAdapter bluetoothAdapter;
    private BluetoothSocket bluetoothSocket;
    private OutputStream outputStream;
    private InputStream inputStream;
    private volatile boolean isConnected = false;

    private TextView tvStatus, tvTemp, tvHum, tvDist, tvObj;
    private Button btnConnect, btnDisconnect;

    @RequiresPermission(Manifest.permission.BLUETOOTH_CONNECT)
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        EdgeToEdge.enable(this);
        setContentView(R.layout.activity_main);

        bluetoothAdapter = BluetoothAdapter.getDefaultAdapter();
        if (bluetoothAdapter == null) {
            Toast.makeText(this, "Bluetooth not supported!", Toast.LENGTH_LONG).show();
            finish();
            return;
        }

        requestBluetoothPermissions();

        tvStatus = findViewById(R.id.tvStatus);
        tvTemp = findViewById(R.id.tvTemp);
        tvHum = findViewById(R.id.tvHum);
        tvDist = findViewById(R.id.tvDist);
        tvObj = findViewById(R.id.tvObj);

        btnConnect = findViewById(R.id.btnConnect);
        btnDisconnect = findViewById(R.id.btnDisconnect);

        // Connect / Disconnect
        btnConnect.setOnClickListener(v -> connectToESP());
        btnDisconnect.setOnClickListener(v -> disconnectESP());

        // Motor & servo buttons
        findViewById(R.id.btnForward).setOnClickListener(v -> sendCommand("F"));
        findViewById(R.id.btnBackward).setOnClickListener(v -> sendCommand("B"));
        findViewById(R.id.btnLeft).setOnClickListener(v -> sendCommand("L"));
        findViewById(R.id.btnRight).setOnClickListener(v -> sendCommand("R"));
        findViewById(R.id.btnStop).setOnClickListener(v -> sendCommand("S"));

        findViewById(R.id.btnStartUltra).setOnClickListener(v -> sendCommand("RS"));
        findViewById(R.id.btnStopUltra).setOnClickListener(v -> sendCommand("SS"));
        findViewById(R.id.btnSolarOn).setOnClickListener(v -> sendCommand("SON"));
        findViewById(R.id.btnSolarOff).setOnClickListener(v -> sendCommand("SOFF"));
        findViewById(R.id.btnUltraSenseOn).setOnClickListener(v -> sendCommand("UU"));
        findViewById(R.id.btnUltraSenseOff).setOnClickListener(v -> sendCommand("US"));
        findViewById(R.id.btnDHTOn).setOnClickListener(v -> sendCommand("TR"));
        findViewById(R.id.btnDHTOff).setOnClickListener(v -> sendCommand("TS"));
    }

    private void requestBluetoothPermissions() {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.S) {
            ActivityCompat.requestPermissions(this, new String[]{
                    Manifest.permission.BLUETOOTH_CONNECT,
                    Manifest.permission.BLUETOOTH_SCAN,
                    Manifest.permission.ACCESS_FINE_LOCATION
            }, BT_PERMISSION_CODE);
        } else {
            ActivityCompat.requestPermissions(this, new String[]{
                    Manifest.permission.ACCESS_FINE_LOCATION
            }, BT_PERMISSION_CODE);
        }
    }

    private boolean hasPermission(String permission) {
        return ContextCompat.checkSelfPermission(this, permission)
                == PackageManager.PERMISSION_GRANTED;
    }

    @RequiresPermission(Manifest.permission.BLUETOOTH_CONNECT)
    private void connectToESP() {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.S &&
                !hasPermission(Manifest.permission.BLUETOOTH_CONNECT)) {
            Toast.makeText(this, "Bluetooth connect permission denied", Toast.LENGTH_SHORT).show();
            requestBluetoothPermissions();
            return;
        }

        tvStatus.setText("Connecting...");
        BluetoothDevice espDevice = findPairedESP32();
        if (espDevice == null) {
            Toast.makeText(this, "ESP32_Rover not paired!", Toast.LENGTH_SHORT).show();
            tvStatus.setText("Bluetooth: Not Found ");
            return;
        }

        new Thread(() -> {
            try {
                bluetoothSocket = espDevice.createRfcommSocketToServiceRecord(SPP_UUID);
                bluetoothSocket.connect();
                outputStream = bluetoothSocket.getOutputStream();
                inputStream = bluetoothSocket.getInputStream();
                isConnected = true;

                runOnUiThread(() -> {
                    tvStatus.setText("Bluetooth: Connected ");
                    Toast.makeText(this, "Connected to ESP32_Rover", Toast.LENGTH_SHORT).show();
                });

                listenIncomingThread();

            } catch (IOException e) {
                e.printStackTrace();
                runOnUiThread(() -> {
                    tvStatus.setText("Connection Failed ");
                    Toast.makeText(this, "Failed to connect", Toast.LENGTH_SHORT).show();
                });
            }
        }).start();
    }

    @RequiresPermission(Manifest.permission.BLUETOOTH_CONNECT)
    private BluetoothDevice findPairedESP32() {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.S &&
                !hasPermission(Manifest.permission.BLUETOOTH_CONNECT)) return null;

        Set<BluetoothDevice> pairedDevices = bluetoothAdapter.getBondedDevices();
        for (BluetoothDevice device : pairedDevices) {
            if (DEVICE_NAME.equals(device.getName())) return device;
        }
        return null;
    }

    private void disconnectESP() {
        isConnected = false;
        new Thread(() -> {
            try {
                if (outputStream != null) outputStream.close();
                if (inputStream != null) inputStream.close();
                if (bluetoothSocket != null) bluetoothSocket.close();
            } catch (IOException e) {
                e.printStackTrace();
            }
            runOnUiThread(() -> tvStatus.setText("Bluetooth: Disconnected "));
        }).start();
    }

    private void sendCommand(String cmd) {
        if (!isConnected || outputStream == null) {
            runOnUiThread(() ->
                    Toast.makeText(this, "Not connected!", Toast.LENGTH_SHORT).show()
            );
            return;
        }

        new Thread(() -> {
            try {
                outputStream.write((cmd + "\n").getBytes());
                outputStream.flush();
            } catch (IOException e) {
                e.printStackTrace();
                isConnected = false;
                runOnUiThread(() -> {
                    tvStatus.setText("Bluetooth: Disconnected ");
                    Toast.makeText(this, "ESP32 disconnected!", Toast.LENGTH_SHORT).show();
                });
            }
        }).start();
    }

    private void listenIncomingThread() {
        new Thread(() -> {
            byte[] buffer = new byte[1024];
            int bytes;
            while (isConnected) {
                try {
                    if (inputStream != null && inputStream.available() > 0) {
                        bytes = inputStream.read(buffer);
                        String received = new String(buffer, 0, bytes).trim();
                        runOnUiThread(() -> parseAndUpdateUI(received));
                    }
                    Thread.sleep(50);
                } catch (IOException | InterruptedException e) {
                    e.printStackTrace();
                    isConnected = false;
                    runOnUiThread(() -> {
                        tvStatus.setText("Bluetooth: Disconnected ");
                        Toast.makeText(this, "ESP32 disconnected!", Toast.LENGTH_SHORT).show();
                    });
                    break;
                }
            }
        }).start();
    }

    private void parseAndUpdateUI(String data) {
        // Expecting Arduino/ESP to send: "Temp:25.0;Hum:60;Dist:30;Obj:Yes"
        try {
            String[] parts = data.split(";");
            for (String part : parts) {
                if (part.startsWith("Temp:")) tvTemp.setText("Temperature: " + part.substring(5) + " °C");
                else if (part.startsWith("Hum:")) tvHum.setText("Humidity: " + part.substring(4) + " %");
                else if (part.startsWith("Dist:")) tvDist.setText("Distance: " + part.substring(5) + " cm");
                else if (part.startsWith("Obj:")) tvObj.setText("Object: " + part.substring(4));
            }
        } catch (Exception e) {
            Log.e("ESP32_PARSE", "Error parsing: " + data, e);
        }
    }

    @Override
    protected void onDestroy() {
        super.onDestroy();
        disconnectESP();
    }

    @Override
    public void onRequestPermissionsResult(int requestCode,
                                           @NonNull String[] permissions,
                                           @NonNull int[] grantResults) {
        super.onRequestPermissionsResult(requestCode, permissions, grantResults);
        if (requestCode == BT_PERMISSION_CODE) {
            boolean allGranted = true;
            for (int result : grantResults) {
                if (result != PackageManager.PERMISSION_GRANTED) allGranted = false;
            }
            if (!allGranted) {
                Toast.makeText(this, "Bluetooth permissions denied!", Toast.LENGTH_SHORT).show();
            }
        }
    }
}
