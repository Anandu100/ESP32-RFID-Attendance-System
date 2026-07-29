#ifndef WEBPAGE_H
#define WEBPAGE_H
const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>INKER ROBOTICS | RFID Attendance</title>

<link href="https://fonts.googleapis.com/css2?family=Inter:wght@300;400;600;700&family=Poppins:wght@600;700&display=swap" rel="stylesheet">

<style>
*{margin:0;padding:0;box-sizing:border-box}
body{
font-family:Inter,sans-serif;
background:linear-gradient(135deg,#08101d,#111827,#1e293b);
color:#f8fafc;
height:100vh;
overflow:hidden;
}
body::before{
content:"";
position:fixed;
width:700px;height:700px;
background:radial-gradient(circle,rgba(37,99,235,.18),transparent 65%);
top:-220px;left:-220px;
animation:move1 14s infinite alternate;
}
body::after{
content:"";
position:fixed;
width:650px;height:650px;
background:radial-gradient(circle,rgba(249,115,22,.10),transparent 65%);
right:-220px;bottom:-220px;
animation:move2 16s infinite alternate;
}
@keyframes move1{to{transform:translate(120px,80px)}}
@keyframes move2{to{transform:translate(-120px,-80px)}}

.container{display:grid;grid-template-columns:330px 1fr;height:100vh;padding:22px;gap:22px;}
.sidebar,.main{
background:rgba(17,24,39,.72);
backdrop-filter:blur(16px);
border:1px solid rgba(255,255,255,.08);
border-radius:24px;
box-shadow:0 15px 35px rgba(0,0,0,.35);
}
.sidebar{padding:35px;display:flex;flex-direction:column;justify-content:space-between;}
.logo{font-family:Poppins,sans-serif;font-size:30px;font-weight:700;letter-spacing:2px;}
.subtitle{margin-top:8px;color:#94a3b8;}
.clock{margin-top:40px;font-size:54px;font-weight:700;}
.date{font-size:18px;margin-top:8px;color:#94a3b8;}
.status{margin-top:40px;display:flex;flex-direction:column;gap:14px;}
.status div{background:#1f2937;padding:14px 18px;border-radius:14px;}
.footer{color:#94a3b8;font-size:14px;}
.main{display:flex;align-items:center;justify-content:center;padding:40px;position:relative;overflow:hidden;}
#waiting{text-align:center;}

.inkerLogo{
width:500px;
max-width:110%;
height:auto;
margin:0 auto 25px;
display:block;
filter:drop-shadow(0 4px 12px rgba(0,0,0,.35));
transition:.3s;
}
.inkerLogo:hover{transform:scale(1.03);}

.rfid{font-size:90px;animation:pulse 2s infinite;}
@keyframes pulse{0%,100%{transform:scale(1)}50%{transform:scale(1.08)}}
h1{font-family:Poppins,sans-serif;font-size:42px;margin:25px 0 10px;}
p{color:#cbd5e1;font-size:20px;}
.loader{margin:35px auto;width:90px;display:flex;justify-content:space-between;}
.loader span{width:15px;height:15px;background:#2563eb;border-radius:50%;animation:dot 1.2s infinite;}
.loader span:nth-child(2){animation-delay:.2s}
.loader span:nth-child(3){animation-delay:.4s}
@keyframes dot{0%,80%,100%{transform:scale(.3);opacity:.4}40%{transform:scale(1);opacity:1}}

#employee{display:none;text-align:center;animation:fade .6s;}
@keyframes fade{from{opacity:0;transform:translateY(20px)}to{opacity:1;transform:translateY(0)}}
.photo{width:170px;height:170px;border-radius:50%;border:5px solid #2563eb;margin:auto;background:#374151;display:flex;align-items:center;justify-content:center;font-size:70px;}
.name{font-size:36px;font-weight:700;margin-top:25px;}
.message{margin-top:15px;font-size:24px;color:#22c55e;font-weight:600;}
@media(max-width:900px){.container{grid-template-columns:1fr;grid-template-rows:auto 1fr;}.clock{font-size:42px}}
</style>
</head>
<body>
<div class="container">
<div class="sidebar">
<div>
<div class="logo">INKER ROBOTICS</div>
<div class="subtitle">Lets Make The Future</div>
<div class="clock" id="clock">00:00:00</div>
<div class="date" id="date">Loading...</div>
<div class="status">
<div>🟢 System Online</div>
<div>📶 Wi-Fi Connected</div>
<div>📡 Card Reader Ready</div>
</div>
</div>
<div class="footer">© 2026 INKER ROBOTICS</div>
</div>

<div class="main">
<div id="waiting">

<img class="inkerLogo"
src="https://inkerrobotics.com/wp-content/uploads/2021/08/inker-robotic-logo.png"
alt="INKER Robotics Logo">


<h1>Welcome</h1>

<p>Tap your card...</p>

<div class="loader">
<span></span><span></span><span></span>
</div>
</div>

<div id="employee">

<img
id="empPhoto"
class="photo"
src=""
style="object-fit:cover;display:none;">

<div class="name" id="empName">
Employee Name
</div>

<div
id="greeting"
style="margin-top:10px;font-size:22px">
Good Morning 👋
</div>

<div
style="margin-top:20px;font-size:20px">

<div>
<b>Employee ID :</b>
<span id="empID">EMP001</span>
</div>

<br>

<div>
<b>Department :</b>
<span id="empDept">Department</span>
</div>

<br>

<div>
<b>Designation :</b>
<span id="empDesig">Designation</span>
</div>

</div>

<div
class="message"
id="statusMsg">
Attendance Marked Successfully
</div>

<div
id="scanTime"
style="margin-top:18px;color:#94a3b8">
09:00 AM
</div>

</div>

<script>

function updateClock() {
    const now = new Date();

    document.getElementById("clock").innerHTML =
        now.toLocaleTimeString();

    document.getElementById("date").innerHTML =
        now.toLocaleDateString(undefined, {
            weekday: 'long',
            day: 'numeric',
            month: 'long',
            year: 'numeric'
        });
}

updateClock();
setInterval(updateClock, 1000);

// Fetch latest employee every second
// Fetch latest employee every second
async function getEmployee() {

    try {

        const response = await fetch("/employee");
        const emp = await response.json();

        // Show Waiting Screen
        if (emp.name === "") {

            document.getElementById("employee").style.display = "none";
            document.getElementById("waiting").style.display = "block";

            // Clear old employee information
            document.getElementById("empName").innerHTML = "";
            document.getElementById("empID").innerHTML = "";
            document.getElementById("empDept").innerHTML = "";
            document.getElementById("empDesig").innerHTML = "";
            document.getElementById("statusMsg").innerHTML = "";
            document.getElementById("scanTime").innerHTML = "";
            document.getElementById("empPhoto").style.display = "none";

            return;
        }

        // Show Employee Screen
        document.getElementById("waiting").style.display = "none";
        document.getElementById("employee").style.display = "block";

        document.getElementById("empName").innerHTML = emp.name;
        document.getElementById("empID").innerHTML = emp.id;
        document.getElementById("empDept").innerHTML = emp.department;
        document.getElementById("empDesig").innerHTML = emp.designation;
        document.getElementById("statusMsg").innerHTML = emp.status;

        document.getElementById("scanTime").innerHTML =
            new Date().toLocaleTimeString();

        // Greeting
        const hour = new Date().getHours();

        if (hour < 12)
            document.getElementById("greeting").innerHTML = "Good Morning 👋";
        else if (hour < 16)
            document.getElementById("greeting").innerHTML = "Good Afternoon 👋";
        else
            document.getElementById("greeting").innerHTML = "Good Evening 👋";

        // Employee Photo
        if (emp.photo !== "") {
            document.getElementById("empPhoto").src = emp.photo;
            document.getElementById("empPhoto").style.display = "block";
        }
        else {
            document.getElementById("empPhoto").style.display = "none";
        }

    }
    catch (err) {
        console.log(err);
    }

}

setInterval(getEmployee, 1000);
getEmployee();

</script>
</body>
</html>
)rawliteral";
#endif
