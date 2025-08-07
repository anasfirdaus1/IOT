<?php
// TOKEN dan Chat ID
$botToken = "8224398121:AAE4VeSg0Gs4fpGyVPwg7Xuq9IYqIu-LePs";
$chatID   = "6752190783";

// Koneksi Database
$conn = mysqli_connect("localhost", "root", "", "iot_data");
if (!$conn) {
    die("Koneksi gagal: " . mysqli_connect_error());
}

// Ambil data terbaru
$sql = "SELECT suhu, kelembapan, gas, waktu FROM sensor_data ORDER BY id DESC LIMIT 1";
$result = mysqli_query($conn, $sql);
if ($row = mysqli_fetch_assoc($result)) {
    $pesan = "📡 Data Terbaru Sensor:\n";
    $pesan .= "🌡 Suhu: " . $row['suhu'] . "°C\n";
    $pesan .= "💧 Kelembapan: " . $row['kelembapan'] . "%\n";
    $pesan .= "🧪 Gas: " . $row['gas'] . " ppm\n";
    $pesan .= "⏰ Waktu: " . $row['waktu'];

    // Kirim ke Telegram
    file_get_contents("https://api.telegram.org/bot$botToken/sendMessage?chat_id=$chatID&text=" . urlencode($pesan));
    echo "Pesan terkirim!";
} else {
    echo "Tidak ada data di database";
}

mysqli_close($conn);
?>
