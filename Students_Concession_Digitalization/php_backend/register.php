<?php
include 'db.php';
if ($_SERVER["REQUEST_METHOD"] == "POST") {
    $name = $_POST['name'];
    $tagId = $_POST['tagId'];
    $balance = $_POST['balance'];

    $sql = "INSERT INTO students (name, tag_id, balance) VALUES ('$name', '$tagId', '$balance')";
    if ($conn->query($sql) === TRUE) {
        header("Location: index.php?success=1");
    } else {
        echo "Error: " . $conn->error;
    }
}
?>
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Register Student</title>
    <link rel="stylesheet" href="https://cdn.jsdelivr.net/npm/bootstrap@5.3.0/dist/css/bootstrap.min.css">
</head>
<body class="bg-light">
    <div class="container mt-4">
        <h2 class="text-center text-success">Register a Student</h2>
        <div class="card">
            <div class="card-body">
                <form method="post">
                    <div class="mb-3">
                        <label class="form-label">Student Name:</label>
                        <input type="text" name="name" class="form-control" required>
                    </div>
                    <div class="mb-3">
                        <label class="form-label">NFC Tag ID:</label>
                        <input type="text" name="tagId" class="form-control" required>
                    </div>
                    <div class="mb-3">
                        <label class="form-label">Initial Balance (₹):</label>
                        <input type="number" name="balance" class="form-control" required>
                    </div>
                    <button type="submit" class="btn btn-primary w-100">Register</button>
                </form>
            </div>
        </div>
    </div>
</body>
</html>
