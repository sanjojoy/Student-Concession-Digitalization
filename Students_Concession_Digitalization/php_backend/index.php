<?php
include 'db.php';
$result = $conn->query("SELECT * FROM transactions ORDER BY timestamp DESC");
?>
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>NFC Transaction System</title>
    <link rel="stylesheet" href="https://cdn.jsdelivr.net/npm/bootstrap@5.3.0/dist/css/bootstrap.min.css">
</head>
<body class="bg-light">
    <div class="container mt-4">
        <h2 class="text-center text-primary">NFC Transaction Dashboard</h2>
        <a href="register.php" class="btn btn-success mb-3">+ Register Student</a>

        <div class="card">
            <div class="card-header bg-primary text-white">Recent Transactions</div>
            <div class="card-body">
                <table class="table table-bordered">
                    <thead class="table-dark">
                        <tr>
                            <th>Student Name</th>
                            <th>Tag ID</th>
                            <th>Amount</th>
                            <th>Balance After</th>
                            <th>Timestamp</th>
                        </tr>
                    </thead>
                    <tbody>
                        <?php while ($row = $result->fetch_assoc()) { ?>
                        <tr>
                            <td><?= $row['student_name'] ?></td>
                            <td><?= $row['tag_id'] ?></td>
                            <td>₹<?= $row['amount'] ?></td>
                            <td>₹<?= $row['balance_after'] ?></td>
                            <td><?= $row['timestamp'] ?></td>
                        </tr>
                        <?php } ?>
                    </tbody>
                </table>
            </div>
        </div>
    </div>
</body>
</html>
