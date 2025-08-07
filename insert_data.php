<?php
$host = "localhost";
$user = "root";
$pass = "";
$db   = "iot_data";

// Buat koneksi
$conn = new mysqli($host, $user, $pass, $db);

// Periksa koneksi
if ($conn->connect_error) {
    die("Koneksi gagal: " . $conn->connect_error);
}

// Ambil data dari URL
$suhu       = $_GET['suhu'];
$kelembapan = $_GET['kelembapan'];
$gas        = $_GET['gas'];

// Simpan ke database
$sql = "INSERT INTO sensor_data (suhu, kelembapan, gas) VALUES ('$suhu', '$kelembapan', '$gas')";

if ($conn->query($sql) === TRUE) {
    echo "Data berhasil disimpan!";
} else {
    echo "Gagal menyimpan data: " . $conn->error;
}

$conn->close();
?>
