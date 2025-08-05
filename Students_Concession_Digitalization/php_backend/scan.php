<?php
include 'db.php';
$data = json_decode(file_get_contents("php://input"), true);
$tagId = $data['tagId'];

$result = $conn->query("SELECT * FROM students WHERE tag_id='$tagId'");
if ($result->num_rows > 0) {
    $student = $result->fetch_assoc();
    $amount = 50;
    if ($student['balance'] >= $amount) {
        $newBalance = $student['balance'] - $amount;
        $conn->query("UPDATE students SET balance='$newBalance' WHERE tag_id='$tagId'");
        $conn->query("INSERT INTO transactions (student_name, tag_id, amount, balance_after, timestamp) 
                      VALUES ('{$student['name']}', '$tagId', '$amount', '$newBalance', NOW())");
        echo json_encode(["message" => "Transaction successful", "balance" => $newBalance]);
    } else {
        echo json_encode(["error" => "Insufficient balance"]);
    }
} else {
    echo json_encode(["error" => "Student not found"]);
}
?>
