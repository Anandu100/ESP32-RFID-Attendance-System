#ifndef SCRIPT_H
#define SCRIPT_H

const char script[] PROGMEM = R"rawliteral(

function updateClock(){
    const now = new Date();

    document.getElementById("clock").innerHTML =
        now.toLocaleTimeString();

    document.getElementById("date").innerHTML =
        now.toLocaleDateString(undefined,{
            weekday:'long',
            day:'numeric',
            month:'long',
            year:'numeric'
        });
}

updateClock();
setInterval(updateClock,1000);

async function getEmployee()
{
    try
    {
        const response = await fetch("/employee");
        const emp = await response.json();

        // Show Waiting Screen
        if(emp.name == "")
        {
            document.getElementById("employee").style.display = "none";
            document.getElementById("waiting").style.display = "block";
            return;
        }

        // Show Employee Screen
        document.getElementById("waiting").style.display="none";
        document.getElementById("employee").style.display="block";

        document.getElementById("empName").innerHTML = emp.name;
        document.getElementById("empID").innerHTML = emp.id;
        document.getElementById("empDept").innerHTML = emp.department;
        document.getElementById("empDesig").innerHTML = emp.designation;
        document.getElementById("statusMsg").innerHTML = emp.status;

        document.getElementById("scanTime").innerHTML =
            new Date().toLocaleTimeString();

        if(emp.photo != "")
        {
            document.getElementById("empPhoto").src = emp.photo;
            document.getElementById("empPhoto").style.display = "block";
        }
        else
        {
            document.getElementById("empPhoto").style.display = "none";
        }

        const hour = new Date().getHours();

        if(hour < 12)
            document.getElementById("greeting").innerHTML = "Good Morning ☀️";
        else if(hour < 16)
            document.getElementById("greeting").innerHTML = "Good Afternoon 🌞";
        else
            document.getElementById("greeting").innerHTML = "Good Evening 🌙";
    }
    catch(e)
    {
        console.log(e);
    }
}
setInterval(getEmployee,1000);

)rawliteral";

#endif